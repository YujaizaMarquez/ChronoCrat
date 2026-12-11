#include "include/item/CoinItem.hpp"
#include "include/GameConfig.hpp"
#include <stdexcept>

CoinItem::CoinItem()
    : Item(
          ItemType::Coin,
          0.f,
          0.f,
          GameConfig::Coin::FrameWidth,
          GameConfig::Coin::FrameHeight)
{
    if (!loadSpriteSheet(GameConfig::Coin::ImagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la moneda: " +
            std::string(GameConfig::Coin::ImagePath));
    }

    setVisualScale(GameConfig::Coin::VisualScale);
    getAnimation().addClip(
        "spin",
        0,
        GameConfig::Coin::FrameCount,
        GameConfig::Coin::FrameDuration,
        true);
    getAnimation().play("spin", true);
}

void CoinItem::use()
{
}
