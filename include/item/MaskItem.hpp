#pragma once

#include "include/item/DefensiveEquipmentItem.hpp"

class MaskItem final : public DefensiveEquipmentItem
{
public:
    explicit MaskItem(
        const std::string& imagePath = GameConfig::Level2::TapabocasImagePath,
        float maximumDurability = 100.f,
        EquipmentEra eraAffinity = EquipmentEra::Present,
        int preferredLevel = 1);
};
