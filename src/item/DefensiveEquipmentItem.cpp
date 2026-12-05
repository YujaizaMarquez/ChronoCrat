#include "item/DefensiveEquipmentItem.hpp"
#include "GameConfig.hpp"
#include "item/MaskItem.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace
{
ItemType getItemType(ShopEquipmentKind kind)
{
    switch (kind)
    {
    case ShopEquipmentKind::WoodShield:
    case ShopEquipmentKind::MetalShield:
        return ItemType::Shield;
    case ShopEquipmentKind::Armor:
        return ItemType::Armor;
    case ShopEquipmentKind::Mask:
    case ShopEquipmentKind::None:
        return ItemType::Mask;
    }

    return ItemType::None;
}

sf::Image createEquipmentImage(ShopEquipmentKind kind)
{
    sf::Image image({16, 16}, sf::Color::Transparent);
    const sf::Color dark(54, 43, 35);
    const sf::Color wood(151, 94, 49);
    const sf::Color woodLight(194, 139, 76);
    const sf::Color metal(116, 145, 164);
    const sf::Color metalLight(203, 218, 223);
    const sf::Color armor(118, 92, 65);
    const sf::Color armorLight(185, 157, 111);

    for (unsigned int y = 1; y < 14; ++y)
    {
        const unsigned int halfWidth = y < 7 ? y / 2 + 3 : (14 - y) / 2 + 3;
        const unsigned int left = 8 - halfWidth;
        const unsigned int right = 8 + halfWidth;
        for (unsigned int x = left; x <= right; ++x)
        {
            const sf::Color color = kind == ShopEquipmentKind::WoodShield
                ? (x == left || x == right ? dark : wood)
                : (x == left || x == right ? dark : metal);
            image.setPixel({x, y}, color);
        }
    }

    if (kind == ShopEquipmentKind::WoodShield)
    {
        for (unsigned int y = 3; y < 10; ++y)
        {
            image.setPixel({7, y}, woodLight);
            image.setPixel({8, y}, woodLight);
        }
    }
    else if (kind == ShopEquipmentKind::MetalShield)
    {
        image.setPixel({5, 4}, metalLight);
        image.setPixel({10, 4}, metalLight);
        image.setPixel({7, 7}, metalLight);
        image.setPixel({5, 10}, metalLight);
        image.setPixel({10, 10}, metalLight);
    }
    else
    {
        image = sf::Image({16, 16}, sf::Color::Transparent);
        for (unsigned int y = 3; y < 8; ++y)
        {
            for (unsigned int x = 4; x < 12; ++x)
            {
                image.setPixel({x, y}, x == 4 || x == 11 ? dark : armor);
            }
        }
        for (unsigned int y = 8; y < 14; ++y)
        {
            for (unsigned int x = 3; x < 13; ++x)
            {
                image.setPixel({x, y}, x == 3 || x == 12 ? dark : armor);
            }
        }
        image.setPixel({7, 5}, armorLight);
        image.setPixel({8, 5}, armorLight);
    }
    return image;
}
}

DefensiveEquipmentItem::DefensiveEquipmentItem(
    std::string equipmentId,
    ShopEquipmentKind kind,
    float maximumDurability,
    float damageReduction,
    float wearMultiplier,
    EquipmentEra eraAffinity,
    int preferredLevel)
    : Item(
          getItemType(kind),
          maximumDurability,
          0.f,
          16,
          16),
      equipmentId(std::move(equipmentId)),
      maximumDurability(std::max(1.f, maximumDurability)),
      baseDamageReduction(std::clamp(damageReduction, 0.f, 0.75f)),
      currentDamageReduction(baseDamageReduction),
      wearMultiplier(std::max(0.1f, wearMultiplier)),
      eraAffinity(eraAffinity),
      preferredLevel(preferredLevel)
{
    const sf::Image image = createEquipmentImage(kind);
    if (!loadFromImage(image))
    {
        throw std::runtime_error(
            "No se pudo crear el icono del equipo: " + this->equipmentId);
    }
    setVisualScale(2.f);
    updateForLevel(EquipmentEra::None, 0);
}

const std::string& DefensiveEquipmentItem::getEquipmentId() const
{
    return equipmentId;
}

float DefensiveEquipmentItem::getMaximumDurability() const
{
    return maximumDurability;
}

float DefensiveEquipmentItem::getDurabilityFraction() const
{
    return std::clamp(durability / maximumDurability, 0.f, 1.f);
}

float DefensiveEquipmentItem::getDamageReduction() const
{
    return currentDamageReduction;
}

int DefensiveEquipmentItem::getPriorityScore() const
{
    return priorityScore;
}

bool DefensiveEquipmentItem::isEffectiveInCurrentLevel() const
{
    return effectiveInCurrentLevel;
}

void DefensiveEquipmentItem::updateForLevel(EquipmentEra era, int level)
{
    const bool matchingLevel =
        eraAffinity == era && preferredLevel > 0 && level == preferredLevel;
    effectiveInCurrentLevel =
        getType() != ItemType::Mask ||
        (era == EquipmentEra::Present && level == 1);
    currentDamageReduction = baseDamageReduction;

    if (equipmentId == ShopUpgradeIds::WoodShield)
    {
        if (era == EquipmentEra::Present)
        {
            currentDamageReduction *= 0.5f;
        }
        else if (era == EquipmentEra::Past && level == 2)
        {
            currentDamageReduction *= 1.2f;
        }
    }
    else if (
        (equipmentId == ShopUpgradeIds::MetalShield ||
         equipmentId == ShopUpgradeIds::Armor) &&
        matchingLevel)
    {
        currentDamageReduction = std::min(
            0.75f,
            currentDamageReduction + 0.1f);
    }

    priorityScore = effectiveInCurrentLevel
        ? (matchingLevel ? 1000000 : 0) +
              static_cast<int>(std::lround(currentDamageReduction * 1000.f)) +
              static_cast<int>(std::lround(durability * 10.f))
        : 0;
}

int DefensiveEquipmentItem::applyProtection(int incomingDamage)
{
    if (incomingDamage <= 0 ||
        !effectiveInCurrentLevel ||
        currentDamageReduction <= 0.f ||
        durability <= 0.f)
    {
        return incomingDamage;
    }

    const float requestedWear = std::max(
        1.f,
        std::ceil(static_cast<float>(incomingDamage) * wearMultiplier));
    const float integrity = std::clamp(durability / requestedWear, 0.f, 1.f);
    const int preventedDamage = std::min(
        incomingDamage,
        static_cast<int>(std::ceil(
            static_cast<float>(incomingDamage) *
            currentDamageReduction *
            integrity)));
    wear(requestedWear);
    return incomingDamage - preventedDamage;
}

void DefensiveEquipmentItem::wear(float amount)
{
    durability = std::max(0.f, durability - std::max(0.f, amount));
    priorityScore = effectiveInCurrentLevel
        ? std::max(
              0,
              priorityScore -
                  static_cast<int>(std::lround(amount * 10.f)))
        : 0;
}

void DefensiveEquipmentItem::use()
{
}

std::unique_ptr<Item> createDefensiveEquipmentItem(
    const std::string& equipmentId,
    const ShopUpgradeDefinition& definition)
{
    switch (definition.equipmentKind)
    {
    case ShopEquipmentKind::WoodShield:
    case ShopEquipmentKind::MetalShield:
    case ShopEquipmentKind::Armor:
        return std::make_unique<DefensiveEquipmentItem>(
            equipmentId,
            definition.equipmentKind,
            definition.equipmentDurability,
            definition.equipmentDamageReduction,
            definition.equipmentWearMultiplier,
            definition.equipmentEraAffinity,
            definition.equipmentPreferredLevel);
    case ShopEquipmentKind::Mask:
        return std::make_unique<MaskItem>(
            definition.imagePath.empty()
                ? GameConfig::Level2::TapabocasImagePath
                : definition.imagePath,
            definition.equipmentDurability,
            definition.equipmentEraAffinity,
            definition.equipmentPreferredLevel);
    case ShopEquipmentKind::None:
        break;
    }

    return nullptr;
}
