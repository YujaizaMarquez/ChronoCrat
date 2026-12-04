#pragma once

#include "item/Item.hpp"

class BoneItem final : public Item
{
public:
    BoneItem();

    void use() override;
    int getMeleeDamage() const;
    float getMeleeRange() const;

private:
    int meleeDamage;
    float meleeRange;
};
