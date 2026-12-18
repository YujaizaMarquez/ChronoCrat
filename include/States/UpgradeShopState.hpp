#pragma once

#include "include/ShopUpgrade.hpp"
#include "include/State.hpp"
#include "include/item/Item.hpp"
#include "include/shop/ShopSystem.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class LevelState;

class UpgradeShopState final : public State
{
public:
    UpgradeShopState(
        sf::RenderWindow* window,
        Game* game,
        LevelState& backgroundLevel,
        shop::ShopSystem& shopSystem);
    UpgradeShopState(
        sf::RenderWindow* window,
        Game* game,
        State& backgroundState,
        shop::ShopSystem& shopSystem,
        LevelState* activeLevel = nullptr);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    State& backgroundState;
    shop::ShopSystem& shopSystem;
    LevelState* activeLevel = nullptr;
    std::array<std::string, 5> categories{
        ShopUpgradeIds::Weapons,
        ShopUpgradeIds::MeleeWeapons,
        ShopUpgradeIds::Equipment,
        ShopUpgradeIds::Health,
        ShopUpgradeIds::Skills
    };
    std::array<std::vector<std::string>, 5> categoryUpgradeIds{
        std::vector<std::string>{
            ShopUpgradeIds::Pistol,
            ShopUpgradeIds::Rifle,
            ShopUpgradeIds::Shotgun,
            ShopUpgradeIds::MachineGun
        },
        std::vector<std::string>{
            ShopUpgradeIds::Bone,
            ShopUpgradeIds::Knife,
            ShopUpgradeIds::Sword,
            ShopUpgradeIds::Axe
        },
        std::vector<std::string>{
            ShopUpgradeIds::WoodShield,
            ShopUpgradeIds::MetalShield,
            ShopUpgradeIds::Mask,
            ShopUpgradeIds::Armor
        },
        std::vector<std::string>{
            ShopUpgradeIds::MaximumHealth,
            ShopUpgradeIds::Medkit,
            ShopUpgradeIds::DamageResistance,
            ShopUpgradeIds::TemporaryShield
        },
        std::vector<std::string>{
            ShopUpgradeIds::MovementSpeed,
            ShopUpgradeIds::AttackCooldown,
            ShopUpgradeIds::SpecialDuration,
            ShopUpgradeIds::HazardResistance
        }
    };
    std::vector<std::string> weaponUpgradeIds{
        ShopUpgradeIds::WeaponDamage,
        ShopUpgradeIds::FireRate,
        ShopUpgradeIds::MagazineCapacity,
        ShopUpgradeIds::WeaponRange
    };
    std::array<sf::RectangleShape, 6> categoryButtons;
    sf::RectangleShape panel;
    sf::RectangleShape weaponBackButton;
    sf::RectangleShape buyButton;
    sf::RectangleShape continueButton;
    std::vector<sf::RectangleShape> itemRows;
    std::unordered_map<std::string, std::unique_ptr<sf::Texture>> iconTextures;
    std::unordered_map<std::string, std::unique_ptr<Item>> itemIcons;
    sf::FloatRect detailsBounds;
    int selectedCategory = 0;
    int selectedItem = 0;
    float interfaceScale = 1.f;
    bool viewingInventory = false;
    bool viewingWeaponUpgrades = false;
    std::string selectedWeaponId;
    std::string statusMessage;
    bool statusIsError = false;

    void updateLayout();
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
    int getHoveredCategory(const sf::Vector2f& position) const;
    int getHoveredItem(const sf::Vector2f& position) const;
    bool isHovered(const sf::RectangleShape& button, const sf::Vector2f& position) const;
    void selectCategory(int index);
    const std::vector<std::string>& getVisibleUpgradeIds() const;
    void openSelectedWeaponUpgrades();
    void returnToWeaponList();
    void purchaseSelectedUpgrade();
    void toggleWeaponOrder();
    void continueToNextLevel();
};
