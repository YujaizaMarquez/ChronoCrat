#pragma once

#include "include/item/Item.hpp"

class PotionItem final : public Item
{
public:
    PotionItem(ItemType type, const std::string& imagePath);

    void use() override;
};
