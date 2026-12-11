#include "include/item/SwordItem.hpp"
#include <stdexcept>

namespace
{
sf::Image createSwordImage()
{
    sf::Image image({32, 16}, sf::Color::Transparent);
    const sf::Color blade(205, 218, 226);
    const sf::Color edge(248, 250, 252);
    const sf::Color handle(112, 67, 39);

    for (unsigned int y = 6; y < 10; ++y)
    {
        for (unsigned int x = 5; x < 13; ++x)
        {
            image.setPixel({x, y}, handle);
        }
    }
    for (unsigned int y = 4; y < 12; ++y)
    {
        image.setPixel({13, y}, sf::Color(145, 110, 67));
    }
    for (unsigned int x = 14; x < 28; ++x)
    {
        const unsigned int top = x < 25 ? 5 : 5 + (x - 24);
        const unsigned int bottom = x < 25 ? 10 : 10 - (x - 24);
        for (unsigned int y = top; y <= bottom; ++y)
        {
            image.setPixel(
                {x, y},
                y == top ? edge : blade);
        }
    }
    image.setPixel({28, 6}, edge);
    image.setPixel({29, 5}, edge);
    return image;
}
}

SwordItem::SwordItem()
    : MeleeWeaponItem(
          ShopUpgradeIds::Sword,
          72,
          110.f,
          MeleeEraAffinity::Present,
          50,
          32,
          16,
          true)
{
    const sf::Image image = createSwordImage();
    if (!loadFromImage(image))
    {
        throw std::runtime_error("No se pudo crear el icono de la espada");
    }
    setVisualScale(2.f);
}
