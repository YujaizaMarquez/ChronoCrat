#include "include/item/AxeItem.hpp"
#include <stdexcept>

namespace
{
sf::Image createAxeImage()
{
    sf::Image image({32, 16}, sf::Color::Transparent);
    const sf::Color handle(112, 67, 39);
    const sf::Color blade(175, 187, 194);
    const sf::Color edge(235, 241, 244);

    for (unsigned int x = 7; x < 10; ++x)
    {
        for (unsigned int y = 4; y < 14; ++y)
        {
            image.setPixel({x, y}, handle);
        }
    }
    for (unsigned int y = 2; y < 10; ++y)
    {
        for (unsigned int x = 10; x < 24; ++x)
        {
            const bool inside =
                y <= 3 ||
                x < 20 ||
                (x < 23 && y < 8);
            if (inside)
            {
                image.setPixel(
                    {x, y},
                    y == 2 || x == 23 ? edge : blade);
            }
        }
    }
    return image;
}
}

AxeItem::AxeItem()
    : MeleeWeaponItem(
          ShopUpgradeIds::Axe,
          85,
          92.f,
          MeleeEraAffinity::Future,
          50,
          32,
          16)
{
    const sf::Image image = createAxeImage();
    if (!loadFromImage(image))
    {
        throw std::runtime_error("No se pudo crear el icono del hacha");
    }
    setVisualScale(2.f);
}
