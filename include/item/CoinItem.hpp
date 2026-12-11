#pragma once

#include "include/item/Item.hpp"

class CoinItem final : public Item
{
public:
    CoinItem();

    void use() override;
};
