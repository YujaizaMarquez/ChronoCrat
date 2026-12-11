#include "include/item/KnifeItem.hpp"
#include <stdexcept>

namespace
{
sf::Image createKnifeImage()
{
    sf::Image image({32, 16}, sf::Color::Transparent);
    const sf::Color bladeColor(205, 218, 226);
    const sf::Color edgeColor(245, 248, 250);
    const sf::Color handleColor(112, 67, 39);

    for (unsigned int x = 5; x < 13; ++x)
    {
        for (unsigned int y = 6; y < 10; ++y)
        {
            image.setPixel({x, y}, handleColor);
        }
    }
    for (unsigned int y = 4; y < 12; ++y)
    {
        image.setPixel({14, y}, sf::Color(145, 110, 67));
    }
    for (unsigned int x = 15; x < 27; ++x)
    {
        const unsigned int top = x < 24 ? 5 : 5 + (x - 23);
        const unsigned int bottom = x < 24 ? 10 : 10 - (x - 23);
        for (unsigned int y = top; y <= bottom; ++y)
        {
            image.setPixel(
                {x, y},
                y == top ? edgeColor : bladeColor);
        }
    }
    image.setPixel({27, 6}, edgeColor);
    image.setPixel({28, 5}, edgeColor);
    return image;
}
}

KnifeItem::KnifeItem()
    : MeleeWeaponItem(
          ShopUpgradeIds::Knife,
          42,
          90.f,
          MeleeEraAffinity::Present,
          50,
          32,
          16)
{
    const sf::Image image = createKnifeImage();
    if (!loadFromImage(image))
    {
        throw std::runtime_error("No se pudo crear el icono del cuchillo");
    }
    setVisualScale(2.f);
}
