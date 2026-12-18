#pragma once

#include "include/GameConfig.hpp"
#include "include/item/Item.hpp"
#include <string>

class Medkit final : public Item
{
public:
    explicit Medkit(
        const std::string& imagePath = GameConfig::Medkit::ImagePath);
    Medkit(const std::string& imagePath, int healAmount);

    void use() override;
    int getHealAmount() const;
    bool isConsumed() const;
    static int rollHealAmount();

private:
    int healAmount;
    bool consumed = false;
};