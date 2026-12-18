#pragma once
#include "include/Entity.hpp"
#include "include/GameConfig.hpp"
#include "include/ShopUpgrade.hpp"
#include "include/item/Inventory.hpp"
#include "include/managers/PlayerStatusEffectSystem.hpp"
#include <array.hpp>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>

class Weapon;

class Player : public Entity
{
private:
    int playerLevel;
    int exp;

    //Para los coñazos
    int attackDamage;
    float attackRange;
    float attackCooldown;
    float attackTimer;
    bool attackingThisFrame;
    bool attackKeyWasPressed = false;
    int attackFrameIndex = -1;
    bool attackAnimationActive = false;
    bool deathAnimationStarted = false;
    bool spriteAnimationsConfigured = false;
    bool wearingMask = false;
    bool firePotionSelected = false;
    bool fireShotAnimating = false;
    float fireShotRemaining = 0.f;
    float fireReadyAnimationTimer = 0.f;
    int fireReadyFrame = 0;
    float fireAnimationScale = 1.f;
    bool shopBaseStatsInitialized = false;
    int shopBaseMaximumHealth = 0;
    int shopBaseAttackDamage = 0;
    float shopBaseAttackCooldown = 0.f;
    float shopMovementSpeedMultiplier = 1.f;
    float damageResistance = 0.f;
    float hazardResistance = 0.f;
    EquipmentEra equipmentEra = EquipmentEra::None;
    int equipmentLevel = 0;
    float specialDurationMultiplier = 1.f;
    int temporaryShieldPoints = 0;
    int appliedTemporaryShieldPoints = 0;
    WeaponUpgradeLevels appliedWeaponUpgradeLevels;
    sf::Texture fireAnimationTexture;
    std::optional<sf::Sprite> fireAnimationSprite;
    float movementSpeedMultiplier = 1.f;
    float grayPotionRemaining = 0.f;
    int healNoticeAmount = 0;
    float healNoticeRemaining = 0.f;
    sf::Vector2f healNoticePosition{0.f, 0.f};
    std::function<void()> entityHitCallback;
    std::uint64_t accumulatedCoins = 0;
    std::string walkSpriteSheet;
    std::string maskedWalkSpriteSheet;
    std::string attackSpriteSheet;
    std::string deathSpriteSheet;

    static constexpr int AttackFrameCount = 5;

    Inventory inventory;
    PlayerStatusEffectSystem statusEffectSystem;
    std::size_t selectedInventorySlot = 0;
    std::unordered_set<const Entity*> attackedTargetsThisFrame;
    std::unordered_set<std::string> grantedEquipmentIds;
    Designar::DynArray<std::string> savedInventoryIds;
    Designar::DynArray<std::string> defeatedBosses;

    void updateEquippedInventoryItem();
    bool isMeleeWeaponSelected() const;
    void updateEquippedEquipmentAppearance();
    void updateEquipmentSelection();
    int applyEquipmentProtection(int incomingDamage);

public:
    Player();
    ~Player() override = default;
    
    void handleInput(float deltaTime);
    void configureSpriteAnimations(
        const std::string& walkPath,
        const std::string& maskedWalkPath,
        const std::string& attackPath,
        const std::string& deathPath);
    void setWearingMask(bool wearing);
    bool isWearingMask() const;
    void configureFirePotionAnimation(
        const std::string& path,
        float visualScale);
    void setFirePotionSelected(bool selected);
    bool isFirePotionSelected() const;
    bool beginFirePotionShot();
    void applyGrayPotionEffect(float duration, float speedMultiplier);
    void clearGrayPotionEffect();
    void applyBleedEffect();
    bool hasBleedEffect() const;
    float getBleedEffectRemainingFraction() const;
    bool didBleedDamageThisUpdate() const;
    void addCoins(std::uint64_t amount);
    void setAccumulatedCoins(std::uint64_t amount);
    std::uint64_t getAccumulatedCoins() const;
    void update(float deltaTime) override;
    void update(float deltaTime, bool inputEnabled);
    void draw(sf::RenderWindow& window) override;

    bool isDead() const;
    bool isAttacking() const;
    int getAttackDamage() const;
    float getAttackRange() const;
    void setCombatStats(int damage, float range, float cooldown);
    void applyShopUpgrades(
        const ShopUpgradeLevels& levels,
        const WeaponUpgradeLevels& weaponLevels);
    void takeHazardDamage(int damage);
    void applyEquipmentLevel(EquipmentEra era, int level);
    bool blockVirusHazard();
    void setHp(int newHp) override;
    void setEntityHitCallback(std::function<void()> callback);
    bool attackTarget(Entity& target);

    void addExp(int amount);
    int getPlayerLevel() const;
    int getExp() const;

    bool addItem(std::unique_ptr<Item>&& item);
    bool selectInventorySlotFromKey(sf::Keyboard::Key key);
    void selectInventorySlot(std::size_t index);
    std::size_t getSelectedInventorySlot() const;
    void addItem(const std::string& item);
    bool hasItem(ItemType type) const;
    bool hasItem(const std::string& item) const;
    bool hasWeapon(const std::string& weaponId) const;
    bool hasMeleeWeapon(const std::string& weaponId) const;
    bool hasGrantedEquipment(const std::string& equipmentId) const;
    void markEquipmentGranted(const std::string& equipmentId);
    void clearInventory();
    Inventory& getInventory();
    const Inventory& getInventory() const;
    Weapon* getEquippedWeapon();
    const Weapon* getEquippedWeapon() const;
    bool useMedkit();
    int getHealNoticeAmount() const;
    float getHealNoticeRemaining() const;
    const sf::Vector2f& getHealNoticePosition() const;
    const Designar::DynArray<std::string>& getSavedInventoryIds() const;

    void addDefeatedBoss(const std::string& bossId);
    bool hasDefeatedBoss(const std::string& bossId) const;
    const Designar::DynArray<std::string>& getDefeatedBosses() const;

private:
    void setFireAnimationFrame(int frame);
    void updateFirePotionAnimation(float deltaTime);
    void applyWeaponUpgrades(Weapon& weapon);
};