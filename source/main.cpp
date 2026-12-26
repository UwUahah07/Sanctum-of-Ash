#include <switch.h>

#include <cstdio>
#include <cstdint>
#include <vector>

#include "weapon_gen.hpp"

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    consoleInit(nullptr);

    padConfigureInput(1, HidNpadIdType_No8);
    PadState pad;
    padInitializeDefault(&pad);

    std::vector<WeaponBase> bases = {
        {1, "Ash Flintlock", FireMode::SemiAuto, 28.0f, 0.35f, 1.4f, 6, 1, 2.0f, 0.18f, 6.0f, 1, false}
    };

    std::vector<AmmoType> ammos = {
        {1, "Iron Slug", Element::Lead, 1.0f, 1.0f, 1, 0xD0D0D0FFu}
    };

    std::vector<Mutator> mutators;
    {
        Mutator ricochet{};
        ricochet.id = 1;
        ricochet.name = "Ricochet";
        ricochet.flags = static_cast<uint32_t>(MutatorFlag::Ricochet);
        ricochet.damageMult = 0.95f;
        ricochet.fireRateMult = 1.0f;
        ricochet.reloadMult = 1.0f;
        ricochet.recoilMult = 1.0f;
        ricochet.magDelta = 0;
        ricochet.lifesteal = 0.0f;
        ricochet.blastRadius = 0.0f;
        ricochet.weight = 1.2f;
        mutators.push_back(ricochet);

        Mutator cursed{};
        cursed.id = 2;
        cursed.name = "Cursed";
        cursed.flags = static_cast<uint32_t>(MutatorFlag::CursedMag);
        cursed.damageMult = 1.35f;
        cursed.fireRateMult = 1.2f;
        cursed.reloadMult = 0.8f;
        cursed.recoilMult = 1.3f;
        cursed.magDelta = 6;
        cursed.lifesteal = 0.0f;
        cursed.blastRadius = 0.0f;
        cursed.weight = 0.5f;
        mutators.push_back(cursed);
    }

    WeaponGenerator gen(bases, ammos, mutators);
    GeneratedWeapon w = gen.generate(0xA507ULL, 1, 0.2f);

    std::printf("Sanctum of Ash - NRO test\n");
    std::printf("Weapon: %s\n", w.title.c_str());
    std::printf("Damage: %.1f | Mag: %d\n", w.damage, w.magSize);
    std::printf("Press + to exit.\n");
    consoleUpdate(nullptr);

    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);
        if (kDown & HidNpadButton_Plus) {
            break;
        }
        consoleUpdate(nullptr);
    }

    consoleExit(nullptr);
    return 0;
}
