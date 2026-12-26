#include <switch.h>
#include <cstdio>
#include <vector>
#include "weapon_gen.hpp"

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    consoleInit(nullptr);

    padConfigureInput(1, HidNpadIdType_NoPads);
    PadState pad;
    padInitializeDefault(&pad);

    std::vector<WeaponBase> bases = {
        {1, "Revolver", FireMode::SemiAuto, 24.f, 0.28f, 1.1f, 6, 1, 1.5f, 1.1f, 1.0f, 1, true},
        {2, "Shotgun",  FireMode::Scatter,  14.f, 0.55f, 1.3f, 2, 7, 14.f, 2.4f, 2.2f, 1, false},
    };
    std::vector<AmmoType> ammos = {
        {1, "Lead",   Element::Lead,   1.00f, 1.0f, 0, 0xC8C8D0FFu},
        {2, "Silver", Element::Silver, 1.15f, 1.1f, 2, 0x9AD8FFFFu},
    };
    std::vector<Mutator> mutators = {
        {1, "Ricochet", MutatorFlag::Ricochet, 0.95f, 1.0f, 1.0f, 1.0f, 0, 0.0f, 0.0f, 1.2f},
        {2, "Cursed",   MutatorFlag::CursedMag, 1.35f, 1.2f, 0.8f, 1.3f, 6, 0.0f, 0.0f, 0.5f},
    };

    WeaponGenerator gen(bases, ammos, mutators);
    GeneratedWeapon w = gen.generate(0xA5H07ULL, 1, 0.2f);

    std::printf("Sanctum of Ash - NRO test\n");
    std::printf("Weapon: %s\n", w.title.c_str());
    std::printf("DMG: %.1f | MAG: %d | PELLETS: %d\n", w.damage, w.magSize, w.pellets);
    std::printf("Press + to exit.\n");

    while (appletMainLoop()) {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);
        if (kDown & HidNpadButton_Plus) break;

        consoleUpdate(nullptr);
    }

    consoleExit(nullptr);
    return 0;
}

