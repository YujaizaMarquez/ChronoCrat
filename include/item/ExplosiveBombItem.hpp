#pragma once

#include "item/Item.hpp"

class ExplosiveBombItem final : public Item
{
public:
    ExplosiveBombItem();
    void use() override;
};
