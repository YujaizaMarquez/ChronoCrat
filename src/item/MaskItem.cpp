#include "include/item/MaskItem.hpp"
#include <stdexcept>

MaskItem::MaskItem(
    const std::string& imagePath,
    float maximumDurability,
    EquipmentEra eraAffinity,
    int preferredLevel)
    : DefensiveEquipmentItem(
          ShopUpgradeIds::Mask,
          ShopEquipmentKind::Mask,
          maximumDurability,
          0.f,
          1.f,
          eraAffinity,
          preferredLevel)
{
    if (!loadSpriteSheet(imagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar el icono del tapabocas: " + imagePath);
    }

    setVisualScale(GameConfig::Level2::TapabocasVisualScale);
}
