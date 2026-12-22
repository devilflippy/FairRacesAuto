// Optional companion to Fair Races 0.4.1. Uses the loaded ViceHook menu registry.
#include "nativecaller.h"

#include <algorithm>
#include <array>
#include <string_view>

namespace {

constexpr uint64_t kPlayerPed = 0x6471F11FF69D8A77ull;
constexpr uint64_t kVehicleInUse = 0xE5D157829F6B52FEull;
constexpr uint64_t kSeatOccupant = 0x8F49AC9944BF22DDull;
constexpr uint64_t kDecorExists = 0xCB9B2320262E3240ull;
constexpr uint64_t kDecorBool = 0x8E544E68210C0E4Full;
// Observed in Persistent Cars on GTA VI 1.0.2.1, then verified with two cars in this installation.
constexpr int kGarageRegistration = 97028177;
constexpr int kPollMs = 2000;

HMODULE module = nullptr;
bool autoEnabled = true;

void setAutoEnabled(int, int, int value, void*)
{
    autoEnabled = value == 1;
    logLine(autoEnabled ? "Fair Races Auto: enabled" : "Fair Races Auto: disabled");
}

int optionIndex(std::string_view options, std::string_view name)
{
    for (int index = 0; !options.empty(); ++index) {
        const auto newline = options.find('\n');
        if (options.substr(0, newline) == name)
            return index;
        if (newline == std::string_view::npos)
            break;
        options.remove_prefix(newline + 1);
    }
    return -1;
}

void applyCapMode(bool registeredCar)
{
    std::array<int, 64> pages{};
    const int pageCount = std::min(menuPageList(pages.data(), static_cast<int>(pages.size())),
                                   static_cast<int>(pages.size()));
    for (int i = 0; i < pageCount; ++i) {
        const int page = pages[i];
        char title[128]{};
        const int itemCount = menuPageInfo(page, title, sizeof(title));
        if (std::string_view(title) != "Fair Races")
            continue;

        for (int item = 0; item < itemCount; ++item) {
            VhMenuItem info{};
            info.size = sizeof(info);
            char label[128]{}, options[256]{};
            if (menuItemInfo(page, item, &info, label, sizeof(label), options, sizeof(options)) < 0 ||
                info.kind != VH_ITEM_CHOICE || std::string_view(label) != "Speed cap")
                continue;

            const int off = optionIndex(options, "Off");
            const int own = optionIndex(options, "Own top speed");
            const int player = optionIndex(options, "Player-relative");
            // Leave Off and any future or unrecognized settings in the user's control.
            if (off < 0 || own < 0 || player < 0 || (info.value != own && info.value != player))
                return;
            const int desired = registeredCar ? own : player;
            if (info.value == desired)
                return;
            if (menuItemUse(page, item, desired)) {
                logLine(registeredCar ? "Fair Races Auto: registered car -> own"
                                      : "Fair Races Auto: other car -> player");
            }
            return;
        }
    }
}

void run()
{
    const int page = menuPageAdd(module, "Fair Races Auto");
    VhMenuItem enabled{};
    enabled.size = sizeof(enabled);
    enabled.kind = VH_ITEM_TOGGLE;
    enabled.label = "Vehicle-based speed cap";
    enabled.value = 1;
    enabled.callback = setAutoEnabled;
    if (page > 0)
        menuItemAdd(page, &enabled);
    logLine("Fair Races Auto: ready");

    while (!nativeExists(kPlayerPed) || !nativeExists(kVehicleInUse) || !nativeExists(kSeatOccupant) ||
           !nativeExists(kDecorExists) || !nativeExists(kDecorBool))
        scriptWait(kPollMs);

    bool haveSelection = false;
    bool lastRegistered = false;
    uint32_t lastMenuVersion = 0;
    for (;;) {
        scriptWait(kPollMs);
        if (!autoEnabled) {
            haveSelection = false;
            continue;
        }
        const auto ped = vh::invoke<Entity>(kPlayerPed);
        if (!ped.valid())
            continue;
        const auto vehicle = vh::invoke<Entity>(kVehicleInUse, ped, false);
        if (!vehicle.valid() || vh::invoke<Entity>(kSeatOccupant, vehicle, -1) != ped)
            continue;
        const bool registeredCar = vh::invoke<bool>(kDecorExists, vehicle, kGarageRegistration) &&
                                   vh::invoke<bool>(kDecorBool, vehicle, kGarageRegistration);
        // A new or edited menu also invalidates the previous selection.
        const uint32_t menuVersion = menuRegistryVersion();
        if (haveSelection && lastRegistered == registeredCar && lastMenuVersion == menuVersion)
            continue;
        applyCapMode(registeredCar);
        haveSelection = true;
        lastRegistered = registeredCar;
        lastMenuVersion = menuVersion;
    }
}

}  // namespace

BOOL WINAPI DllMain(HMODULE instance, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        module = instance;
        scriptRegister(module, run);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(instance);
    }
    return TRUE;
}
