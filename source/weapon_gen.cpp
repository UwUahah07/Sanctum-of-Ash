#include "weapon_gen.hpp"

#include <algorithm>
#include <cmath>

WeaponGenerator::WeaponGenerator(
    std::vector<WeaponBase> bases,
    std::vector<AmmoType> ammos,
    std::vector<Mutator> mutators
)
    : bases_(std::move(bases))
    , ammos_(std::move(ammos))
    , mutators_(std::move(mutators)) {}

Rarity WeaponGenerator::rollRarity(XorShift64& rng, int floorLevel, float luck) const {
    const float bonus = std::clamp(floorLevel * 0.03f + luck * 0.15f, 0.0f, 0.45f);
    const float r = rng.rangeFloat(0.0f, 1.0f);

    if (r < 0.04f + bonus * 0.15f) return Rarity::Relic;
    if (r < 0.16f + bonus * 0.35f) return Rarity::Cursed;
    if (r < 0.46f + bonus * 0.50f) return Rarity::Consecrated;
    return Rarity::Common;
}

int WeaponGenerator::pickWeightedMutator(XorShift64& rng, uint16_t excludeId) const {
    float total = 0.0f;
    for (const auto& m : mutators_) {
        if (m.id != excludeId && m.weight > 0.0f) {
            total += m.weight;
        }
    }
    if (total <= 0.0f) return -1;

    float pick = rng.rangeFloat(0.0f, total);
    for (size_t i = 0; i < mutators_.size(); ++i) {
        const auto& m = mutators_[i];
        if (m.id == excludeId || m.weight <= 0.0f) continue;
        pick -= m.weight;
        if (pick <= 0.0f) return static_cast<int>(i);
    }
    return static_cast<int>(mutators_.size() - 1);
}

GeneratedWeapon WeaponGenerator::generate(uint64_t seed, int floorLevel, float luck) const {
    XorShift64 rng(seed);
    GeneratedWeapon out{};
    out.seed = seed;
    out.flags = static_cast<uint32_t>(MutatorFlag::None);

    if (bases_.empty() || ammos_.empty()) {
        out.title = "Empty Arsenal";
        return out;
    }

    const auto& base = bases_[static_cast<size_t>(rng.rangeInt(0, static_cast<int>(bases_.size()) - 1))];
    const auto& ammo = ammos_[static_cast<size_t>(rng.rangeInt(0, static_cast<int>(ammos_.size()) - 1))];
    out.rarity = rollRarity(rng, floorLevel, luck);

    out.baseId = base.id;
    out.ammoId = ammo.id;
    out.mode = base.mode;
    out.element = ammo.element;
    out.tintRgba = ammo.tintRgba;
    out.bayonet = base.bayonet;

    const float floorScale = 1.0f + std::max(0, floorLevel - 1) * 0.14f;
    const float rarityScale =
        (out.rarity == Rarity::Common)      ? 1.00f :
        (out.rarity == Rarity::Consecrated) ? 1.18f :
        (out.rarity == Rarity::Cursed)      ? 1.32f : 1.50f;

    const float rollVariance = rng.rangeFloat(0.92f, 1.10f);

    out.damage = base.baseDamage * ammo.damageMult * floorScale * rarityScale * rollVariance;
    out.fireInterval = base.fireInterval;
    out.reloadTime = base.reloadTime;
    out.magSize = std::max(1, base.magSize);
    out.pellets = base.pellets;
    out.spreadDeg = base.spreadDeg;
    out.recoil = base.recoil;
    out.knockback = base.knockback;
    out.burstCount = base.burstCount;
    out.armorPierce = ammo.armorPierce;

    const int desiredMutators =
        (out.rarity == Rarity::Common)      ? rng.rangeInt(0, 1) :
        (out.rarity == Rarity::Consecrated) ? 1 : 2;

    uint16_t lastId = 0;
    for (int i = 0; i < desiredMutators && out.mutatorCount < 2; ++i) {
        const int idx = pickWeightedMutator(rng, lastId);
        if (idx < 0) break;

        const auto& m = mutators_[static_cast<size_t>(idx)];
        out.mutatorIds[out.mutatorCount++] = m.id;
        lastId = m.id;

        out.flags |= m.flags;
        out.damage *= m.damageMult;
        out.fireInterval = std::max(0.04f, out.fireInterval / std::max(0.2f, m.fireRateMult));
        out.reloadTime = std::max(0.25f, out.reloadTime * m.reloadMult);
        out.recoil *= m.recoilMult;
        out.magSize = std::max(1, out.magSize + m.magDelta);
        out.lifesteal = std::max(out.lifesteal, m.lifesteal);
        out.blastRadius = std::max(out.blastRadius, m.blastRadius);
    }

    out.title.clear();
    if (out.mutatorCount > 0) {
        for (const auto& m : mutators_) {
            if (m.id == out.mutatorIds[0]) {
                out.title += m.name;
                out.title += " ";
                break;
            }
        }
    }
    out.title += base.name;
    out.title += " (";
    out.title += ammo.name;
    out.title += ")";

    return out;
}
