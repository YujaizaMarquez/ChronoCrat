#pragma once

#include "include/ShopUpgrade.hpp"
#include "include/item/Item.hpp"
#include <memory>
#include <string>

class DefensiveEquipmentItem : public Item
{
private:
    std::string equipmentId;
    float maximumDurability;
    float baseDamageReduction;
    float currentDamageReduction;
    float wearMultiplier;
    EquipmentEra eraAffinity;
    int preferredLevel;
    int priorityScore = 0;
    bool effectiveInCurrentLevel = true;

public:
    DefensiveEquipmentItem(
        std::string equipmentId,
        ShopEquipmentKind kind,
        float maximumDurability,
        float damageReduction,
        float wearMultiplier,
        EquipmentEra eraAffinity,
        int preferredLevel);

    const std::string& getEquipmentId() const;
    float getMaximumDurability() const;
    float getDurabilityFraction() const;
    float getDamageReduction() const;
    int getPriorityScore() const;
    bool isEffectiveInCurrentLevel() const;
    void updateForLevel(EquipmentEra era, int level);
    int applyProtection(int incomingDamage);
    void wear(float amount);
    void use() override;
};

std::unique_ptr<Item> createDefensiveEquipmentItem(
    const std::string& equipmentId,
    const ShopUpgradeDefinition& definition);
