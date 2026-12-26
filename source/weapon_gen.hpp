#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

enum class FireMode : uint8_t {
    SemiAuto,
    Burst,
    FullAuto,
    Scatter,
    Beam
};

enum class Element : uint8_t {
    Lead,
    Silver,
    Ash,
    Blood,
    Static
};

enum class Rarity : uint8_t {
    Common,
    Consecrated,
    Cursed,
    Relic
};

enum class MutatorFlag : uint32_t {
    None             = 0,
    Ricochet         = 1u << 0,
    JumpRecoilBoost  = 1u << 1,
    ReloadBlast      = 1u << 2,
    VampiricCrit     = 1u << 3,
    CursedMag        = 1u << 4,
    PierceArmor      = 1u << 5
};

struct WeaponBase {
    uint16_t id;
    std::string name;
    FireMode mode;
    float baseDamage;
    float fireInterval;     // сек между выстрелами
    float reloadTime;       // сек на перезарядку
    int magSize;
    int pellets;
    float spreadDeg;
    float recoil;
    float knockback;
    int burstCount;
    bool bayonet;           // ближний добивающий удар в упор
};

struct AmmoType {
    uint16_t id;
    std::string name;
    Element element;
    float damageMult;
    float speedMult;
    int armorPierce;
    uint32_t tintRgba;
};

struct Mutator {
    uint16_t id;
    std::string name;
    uint32_t flags;
    float damageMult;
    float fireRateMult;
    float reloadMult;
    float recoilMult;
    int magDelta;
    float lifesteal;        // доля урона при крите
    float blastRadius;      // радиус взрыва при перезарядке
    float weight;           // вес для взвешенного дропа
};

struct GeneratedWeapon {
    uint64_t seed;
    Rarity rarity;
    uint16_t baseId;
    uint16_t ammoId;
    std::array<uint16_t, 2> mutatorIds{0, 0};
    uint8_t mutatorCount = 0;

    std::string title;
    FireMode mode;
    Element element;
    uint32_t flags = static_cast<uint32_t>(MutatorFlag::None);
    uint32_t tintRgba = 0xFFFFFFFFu;

    float damage = 10.0f;
    float fireInterval = 0.25f;
    float reloadTime = 1.0f;
    int magSize = 6;
    int pellets = 1;
    float spreadDeg = 0.0f;
    float recoil = 1.0f;
    float knockback = 1.0f;
    int burstCount = 1;
    bool bayonet = false;

    float lifesteal = 0.0f;
    float blastRadius = 0.0f;
    int armorPierce = 0;
};

class XorShift64 {
public:
    explicit XorShift64(uint64_t state) : state_(state ? state : 0x9E3779B97F4A7C15ULL) {}

    uint64_t next() {
        uint64_t x = state_;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        return state_ = x;
    }

    float rangeFloat(float minVal, float maxVal) {
        const double norm = static_cast<double>(next() >> 11) / static_cast<double>(1ULL << 53);
        return minVal + static_cast<float>(norm) * (maxVal - minVal);
    }

    int rangeInt(int minVal, int maxVal) {
        if (maxVal <= minVal) return minVal;
        return minVal + static_cast<int>(next() % static_cast<uint64_t>(maxVal - minVal + 1));
    }

private:
    uint64_t state_;
};

class WeaponGenerator {
public:
    WeaponGenerator(
        std::vector<WeaponBase> bases,
        std::vector<AmmoType> ammos,
        std::vector<Mutator> mutators
    );

    GeneratedWeapon generate(uint64_t seed, int floorLevel, float luck = 0.0f) const;

private:
    std::vector<WeaponBase> bases_;
    std::vector<AmmoType> ammos_;
    std::vector<Mutator> mutators_;

    Rarity rollRarity(XorShift64& rng, int floorLevel, float luck) const;
    int pickWeightedMutator(XorShift64& rng, uint16_t excludeId) const;
};

