#include "include/item/MaskItem.hpp"
#include <stdexcept>

MaskItem::MaskItem(
    const std::string& imagePath,
    float maximumDurability)
    : DefensiveEquipmentItem(
          ShopUpgradeIds::Mask,
          ShopEquipmentKind::Mask,
          maximumDurability,
          0.f,
          1.f)
{
    if (!loadSpriteSheet(imagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar el icono del tapabocas: " + imagePath);
    }

    setVisualScale(GameConfig::Level2::TapabocasVisualScale);
}
