#include "item/BoneItem.hpp"
#include <stdexcept>

namespace
{
sf::Image createBoneImage()
{
    sf::Image image({32, 16}, sf::Color::Transparent);
    const auto drawCircle = [&image](
                                int centerX,
                                int centerY,
                                int radius,
                                const sf::Color& color)
    {
        for (int y = -radius; y <= radius; ++y)
        {
            for (int x = -radius; x <= radius; ++x)
            {
                if (x * x + y * y <= radius * radius)
                {
                    image.setPixel({
                        static_cast<unsigned int>(centerX + x),
                        static_cast<unsigned int>(centerY + y)
                    }, color);
                }
            }
        }
    };

    const sf::Color boneColor(235, 220, 174);
    for (unsigned int x = 7; x < 25; ++x)
    {
        for (unsigned int y = 6; y < 10; ++y)
        {
            image.setPixel({x, y}, boneColor);
        }
    }

    drawCircle(6, 5, 4, boneColor);
    drawCircle(6, 11, 4, boneColor);
    drawCircle(25, 5, 4, boneColor);
    drawCircle(25, 11, 4, boneColor);
    return image;
}
}

BoneItem::BoneItem()
    : Item(ItemType::MeleeWeapon, 0.f, 55.f, 32, 16),
      meleeDamage(55),
      meleeRange(105.f)
{
    const sf::Image image = createBoneImage();
    if (!loadFromImage(image))
    {
        throw std::runtime_error("No se pudo crear el icono del arma de hueso");
    }
    setVisualScale(2.f);
}

void BoneItem::use()
{
}

int BoneItem::getMeleeDamage() const
{
    return meleeDamage;
}

float BoneItem::getMeleeRange() const
{
    return meleeRange;
}
