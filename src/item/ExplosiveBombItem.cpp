#include "item/ExplosiveBombItem.hpp"

#include <stdexcept>

ExplosiveBombItem::ExplosiveBombItem()
    : Item(
          ItemType::ExplosiveBomb,
          0.f,
          0.f,
          GameConfig::PresentLevel2::TearGasBombFrameSize,
          GameConfig::PresentLevel2::TearGasBombFrameSize)
{
    const std::string imagePath =
        GameConfig::PresentLevel2::TearGasBombSpritePath;
    if (!loadSpriteSheet(imagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar el icono de la bomba explosiva: " +
            imagePath);
    }

    setVisualScale(1.f);
}

void ExplosiveBombItem::use()
{
}
