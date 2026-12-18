#include "include/item/PotionItem.hpp"
#include "include/GameConfig.hpp"
#include <stdexcept>

PotionItem::PotionItem(ItemType type, const std::string& imagePath)
    : Item(type, 0.f, 0.f, 20, 20)
{
    if (type != ItemType::GrayPotion && type != ItemType::OrangePotion)
    {
        throw std::invalid_argument("Tipo de pocion no valido");
    }

    if (!loadSpriteSheet(imagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la pocion: " + imagePath);
    }

    setVisualScale(GameConfig::Level2::PotionVisualScale);
    getAnimation().addClip(
        "spin",
        0,
        5,
        GameConfig::Level2::PotionFrameDuration,
        true);
    getAnimation().play("spin", true);
}

void PotionItem::use()
{
}
