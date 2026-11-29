#pragma once

#include "item/Item.hpp"

class MaskItem final : public Item
{
public:
    explicit MaskItem(
        const std::string& imagePath = GameConfig::Level2::TapabocasImagePath);

    void use() override;
};
