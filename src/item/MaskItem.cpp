#include "item/MaskItem.hpp"
#include <stdexcept>

MaskItem::MaskItem(const std::string& imagePath)
    : Item(ItemType::Mask, 0.f, 0.f, 20, 20)
{
    if (!loadSpriteSheet(imagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar el icono del tapabocas: " + imagePath);
    }

    setVisualScale(GameConfig::Level2::TapabocasVisualScale);
}

void MaskItem::use()
{
}
