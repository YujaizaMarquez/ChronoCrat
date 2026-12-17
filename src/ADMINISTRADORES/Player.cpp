#include "include/Player.hpp"
#include "include/item/DefensiveEquipmentItem.hpp"
#include "include/item/MaskItem.hpp"
#include "include/item/MeleeWeaponItem.hpp"
#include "include/item/Weapon.hpp"
#include "include/item/Medkit.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

Player::Player() 
    :Entity(), 
    playerLevel(GameConfig::Player::InitialLevel),
    exp(GameConfig::Player::InitialExperience),
    attackDamage(GameConfig::Player::AttackDamage),
    attackRange(GameConfig::Player::AttackRange),
    attackCooldown(GameConfig::Player::AttackCooldown),
    attackTimer(0.f),
    attackingThisFrame(false)
{
    if (!loadFromJson(GameConfig::Player::DataPath)) {
        std::cerr << "[ERROR] No se pudo cargar " << GameConfig::Player::DataPath
                  << " en Player\n";
    }

    configureSpriteAnimations(
        GameConfig::Level2::PlayerWalkSpritePath,
        GameConfig::Level2::PlayerMaskedWalkSpritePath,
        GameConfig::Level2::PlayerAttackSpritePath,
        GameConfig::Level2::PlayerDeathSpritePath);
}

void Player::handleInput(float deltaTime)
{
    if (isDead()) {
        move({0.f, 0.f}, deltaTime);
        return;
    }
    sf::Vector2f dir(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) dir.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) dir.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) dir.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) dir.x += 1.f;

    if (dir.x != 0.f && dir.y != 0.f) {
        float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        dir /= length;
    }

    move(dir * (movementSpeedMultiplier * shopMovementSpeedMultiplier), deltaTime);

}

void Player::configureSpriteAnimations(
    const std::string& walkPath,
    const std::string& maskedWalkPath,
    const std::string& attackPath,
    const std::string& deathPath)
{
    clearAnimationSources();
    walkSpriteSheet = walkPath;
    maskedWalkSpriteSheet = maskedWalkPath;
    attackSpriteSheet = attackPath;
    deathSpriteSheet = deathPath;

    const std::string& initialWalkSprite = wearingMask
        ? maskedWalkSpriteSheet
        : walkSpriteSheet;
    if (!loadSpriteSheet(initialWalkSprite)) {
        throw std::runtime_error(
            "No se pudo cargar el sprite de caminar del jugador");
    }

    addAnimationClip("idle", 0, 1, 0.12f, true);
    addAnimationClip("walk", 0, 5, 0.12f, true);
    addAnimationClip("attack", 0, AttackFrameCount, 0.07f, false);
    addAnimationClip("die", 0, 5, 0.12f, false);
    spriteAnimationsConfigured = true;
    playAnimation("walk", true);
}

void Player::setWearingMask(bool wearing)
{
    if (wearingMask == wearing) {
        return;
    }

    wearingMask = wearing;
    if (!spriteAnimationsConfigured ||
        attackAnimationActive ||
        isDead()) {
        return;
    }

    const std::string& path = wearingMask
        ? maskedWalkSpriteSheet
        : walkSpriteSheet;

    if (!loadSpriteSheet(path)) {
        throw std::runtime_error(
            "No se pudo cargar el sprite de caminar con el estado actual");
    }
}

bool Player::isWearingMask() const
{
    return wearingMask;
}

void Player::configureFirePotionAnimation(
    const std::string& path,
    float visualScale)
{
    if (!fireAnimationTexture.loadFromFile(path))
    {
        throw std::runtime_error(
            "No se pudo cargar la animacion de fuego: " + path);
    }

    fireAnimationTexture.setSmooth(false);
    fireAnimationSprite.emplace(fireAnimationTexture);
    fireAnimationSprite->setOrigin({
        GameConfig::Level2::FireAnimationFrameWidth / 2.f,
        static_cast<float>(GameConfig::Level2::FireAnimationFrameHeight)
    });
    fireAnimationScale = visualScale;
    fireAnimationSprite->setTextureRect(sf::IntRect(
        {0, 0},
        {
            GameConfig::Level2::FireAnimationFrameWidth,
            GameConfig::Level2::FireAnimationFrameHeight
        }));
}

void Player::setFirePotionSelected(bool selected)
{
    if (firePotionSelected == selected)
    {
        return;
    }

    if (selected && !fireAnimationSprite.has_value())
    {
        throw std::logic_error(
            "La animacion de fuego del jugador no esta configurada");
    }

    firePotionSelected = selected;
    fireReadyAnimationTimer = 0.f;
    fireReadyFrame = 0;
    if (firePotionSelected)
    {
        setFireAnimationFrame(0);
    }
}

bool Player::isFirePotionSelected() const
{
    return firePotionSelected;
}

bool Player::beginFirePotionShot()
{
    if (!firePotionSelected ||
        !fireAnimationSprite.has_value() ||
        fireShotAnimating ||
        isDead())
    {
        return false;
    }

    fireShotAnimating = true;
    fireShotRemaining = GameConfig::Level2::FireShotAnimationDuration;
    setFireAnimationFrame(GameConfig::Level2::FireAnimationShotFrame);
    return true;
}

void Player::applyGrayPotionEffect(float duration, float speedMultiplier)
{
    grayPotionRemaining = std::max(0.f, duration * specialDurationMultiplier);
    movementSpeedMultiplier = grayPotionRemaining > 0.f
        ? std::clamp(speedMultiplier, 0.f, 1.f)
        : 1.f;
}

void Player::clearGrayPotionEffect()
{
    grayPotionRemaining = 0.f;
    movementSpeedMultiplier = 1.f;
}

void Player::applyBleedEffect()
{
    statusEffectSystem.applyBleed();
}

bool Player::hasBleedEffect() const
{
    return statusEffectSystem.isBleeding();
}

float Player::getBleedEffectRemainingFraction() const
{
    return statusEffectSystem.getBleedRemainingFraction();
}

bool Player::didBleedDamageThisUpdate() const
{
    return statusEffectSystem.didBleedDamageThisUpdate();
}

void Player::addCoins(std::uint64_t amount)
{
    accumulatedCoins += amount;
}

void Player::setAccumulatedCoins(std::uint64_t amount)
{
    accumulatedCoins = amount;
}

std::uint64_t Player::getAccumulatedCoins() const
{
    return accumulatedCoins;
}

void Player::setFireAnimationFrame(int frame)
{
    if (!fireAnimationSprite.has_value())
    {
        return;
    }

    fireAnimationSprite->setTextureRect(sf::IntRect(
        {
            frame * GameConfig::Level2::FireAnimationFrameWidth,
            0
        },
        {
            GameConfig::Level2::FireAnimationFrameWidth,
            GameConfig::Level2::FireAnimationFrameHeight
        }));
}

void Player::updateFirePotionAnimation(float deltaTime)
{
    if (!fireAnimationSprite.has_value())
    {
        return;
    }

    if (fireShotAnimating)
    {
        fireShotRemaining =
            std::max(0.f, fireShotRemaining - deltaTime);
        if (fireShotRemaining <= 0.f)
        {
            fireShotAnimating = false;
        }
    }
    else if (firePotionSelected)
    {
        fireReadyAnimationTimer += deltaTime;
        while (fireReadyAnimationTimer >=
               GameConfig::Level2::FireAnimationFrameDuration)
        {
            fireReadyAnimationTimer -=
                GameConfig::Level2::FireAnimationFrameDuration;
            fireReadyFrame =
                (fireReadyFrame + 1) %
                GameConfig::Level2::FireAnimationReadyFrameCount;
            setFireAnimationFrame(fireReadyFrame);
        }
    }

    const float horizontalScale =
        isFacingRight() ? fireAnimationScale : -fireAnimationScale;
    fireAnimationSprite->setScale({
        horizontalScale,
        fireAnimationScale
    });
    fireAnimationSprite->setPosition(getPosition());
}

void Player::update(float deltaTime)
{
    update(deltaTime, true);
}

void Player::update(float deltaTime, bool inputEnabled)
{
    statusEffectSystem.update(*this, deltaTime);
    attackingThisFrame = false;
    healNoticeRemaining = std::max(
        0.f,
        healNoticeRemaining - std::max(0.f, deltaTime));
    if (grayPotionRemaining > 0.f)
    {
        grayPotionRemaining = std::max(0.f, grayPotionRemaining - deltaTime);
        if (grayPotionRemaining <= 0.f)
        {
            movementSpeedMultiplier = 1.f;
        }
    }

    if (attackTimer > 0.f) {
        attackTimer -= deltaTime;
    }

    const bool attackKeyPressed =
        inputEnabled &&
        !isDead() &&
        (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Y) ||
         (isMeleeWeaponSelected() &&
          sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)));
    const bool attackPressedThisFrame =
        attackKeyPressed && !attackKeyWasPressed;
    attackKeyWasPressed = attackKeyPressed;

    if (attackPressedThisFrame) {
        attackFrameIndex = (attackFrameIndex + 1) % AttackFrameCount;
        if (attackTimer <= 0.f) {
            attackingThisFrame = true;
            attackTimer = attackCooldown;
            std::cout << "[Player] Ataque cuerpo a cuerpo lanzado (Tecla Y)\n";
        }
    }

    if (inputEnabled) {
        handleInput(deltaTime);
    } else {
        move({0.f, 0.f}, deltaTime);
    }

    if (spriteAnimationsConfigured) {
        if (isDead()) {
            if (!deathAnimationStarted) {
                if (!loadSpriteSheet(deathSpriteSheet)) {
                    throw std::runtime_error(
                        "No se pudo cargar el sprite de muerte del jugador");
                }
                playAnimation("die", true);
                deathAnimationStarted = true;
            } else {
                playAnimation("die");
            }
        } else if (attackKeyPressed) {
            if (!attackAnimationActive) {
                if (!loadSpriteSheet(attackSpriteSheet)) {
                    throw std::runtime_error(
                        "No se pudo cargar el sprite de ataque del jugador");
                }
                attackAnimationActive = true;
                playAnimation("attack", true);
            }
            playAnimation("attack");
            setAnimationFrame(attackFrameIndex);
        } else if (attackAnimationActive) {
            attackAnimationActive = false;
            const std::string& path = wearingMask
                ? maskedWalkSpriteSheet
                : walkSpriteSheet;
            if (!loadSpriteSheet(path)) {
                throw std::runtime_error(
                    "No se pudo restaurar el sprite de caminar del jugador");
            }
            playAnimation("walk", true);
        }
    }

    Entity::update(deltaTime);

    if (spriteAnimationsConfigured && attackKeyPressed) {
        setAnimationFrame(attackFrameIndex);
    }

    updateFirePotionAnimation(deltaTime);
}

void Player::draw(sf::RenderWindow& window)
{
    if (!isDead() &&
        fireAnimationSprite.has_value() &&
        (firePotionSelected || fireShotAnimating))
    {
        fireAnimationSprite->setPosition(getPosition());
        window.draw(*fireAnimationSprite);
    }
    else
    {
        Entity::draw(window);
    }

    if (!isDead())
    {
        if (auto* meleeWeapon = dynamic_cast<MeleeWeaponItem*>(
                inventory.get(selectedInventorySlot)))
        {
            const sf::Vector2f playerPosition = getPosition();
            const float facing = isFacingRight() ? 1.f : -1.f;
            meleeWeapon->setPosition({
                playerPosition.x + facing * GameConfig::Item::HeldMeleeOffsetX,
                playerPosition.y + GameConfig::Item::HeldMeleeOffsetY
            });
            meleeWeapon->getAnimation().setFacingRight(isFacingRight());
            meleeWeapon->drawHeld(window);
        }
    }
}

bool Player::isDead() const
{
    return getHp() <= 0;
}

bool Player::isAttacking() const
{
    return attackingThisFrame;
}

int Player::getAttackDamage() const
{
    return attackDamage;
}

float Player::getAttackRange() const
{
    return attackRange;
}

void Player::setCombatStats(int damage, float range, float cooldown)
{
    attackDamage = damage;
    attackRange = range;
    attackCooldown = cooldown;
}

void Player::applyShopUpgrades(
    const ShopUpgradeLevels& levels,
    const WeaponUpgradeLevels& weaponLevels)
{
    appliedWeaponUpgradeLevels = weaponLevels;
    const auto getLevel = [&levels](
                              const char* category,
                              const char* upgradeId)
    {
        const auto categoryEntry = levels.find(category);
        if (categoryEntry == levels.end())
        {
            return 0;
        }
        const auto upgradeEntry = categoryEntry->second.find(upgradeId);
        return upgradeEntry == categoryEntry->second.end()
            ? 0
            : upgradeEntry->second;
    };

    if (!shopBaseStatsInitialized)
    {
        shopBaseStatsInitialized = true;
        shopBaseMaximumHealth = getMaxHp();
        shopBaseAttackDamage = attackDamage;
        shopBaseAttackCooldown = attackCooldown;
    }

    const int maximumHealthLevel =
        getLevel(ShopUpgradeIds::Health, ShopUpgradeIds::MaximumHealth);
    const int damageResistanceLevel =
        getLevel(ShopUpgradeIds::Health, ShopUpgradeIds::DamageResistance);
    const int shieldLevel =
        getLevel(ShopUpgradeIds::Health, ShopUpgradeIds::TemporaryShield);
    const int movementLevel =
        getLevel(ShopUpgradeIds::Skills, ShopUpgradeIds::MovementSpeed);
    const int cooldownLevel =
        getLevel(ShopUpgradeIds::Skills, ShopUpgradeIds::AttackCooldown);
    const int durationLevel =
        getLevel(ShopUpgradeIds::Skills, ShopUpgradeIds::SpecialDuration);
    const int hazardResistanceLevel =
        getLevel(ShopUpgradeIds::Skills, ShopUpgradeIds::HazardResistance);

    const int newMaximumHealth = shopBaseMaximumHealth + maximumHealthLevel * 25;
    const int oldMaximumHealth = getMaxHp();
    setMaxHp(newMaximumHealth);
    if (newMaximumHealth > oldMaximumHealth)
    {
        Entity::setHp(getHp() + newMaximumHealth - oldMaximumHealth);
    }

    attackDamage = shopBaseAttackDamage;
    attackCooldown = std::max(
        0.1f,
        shopBaseAttackCooldown *
            static_cast<float>(std::pow(0.9f, cooldownLevel)));
    shopMovementSpeedMultiplier = 1.f + 0.1f * movementLevel;
    damageResistance = std::min(0.5f, 0.05f * damageResistanceLevel);
    hazardResistance = std::min(0.6f, 0.08f * hazardResistanceLevel);
    specialDurationMultiplier = 1.f + 0.15f * durationLevel;
    const int newShieldPoints = shieldLevel * 20;
    temporaryShieldPoints = std::max(
        0,
        temporaryShieldPoints + newShieldPoints - appliedTemporaryShieldPoints);
    appliedTemporaryShieldPoints = newShieldPoints;

    for (const std::unique_ptr<Item>& item : inventory.getItems())
    {
        if (Weapon* weapon = dynamic_cast<Weapon*>(item.get()))
        {
            applyWeaponUpgrades(*weapon);
        }
    }
    inventory.refreshPriorities();
    updateEquippedInventoryItem();
    updateEquippedEquipmentAppearance();
}

void Player::applyWeaponUpgrades(Weapon& weapon)
{
    const auto weaponEntry =
        appliedWeaponUpgradeLevels.find(weapon.getWeaponId());
    if (weaponEntry == appliedWeaponUpgradeLevels.end())
    {
        weapon.applyUpgrades(0, 1.f, 0, 1.f);
        return;
    }

    const auto getLevel = [&weaponEntry](const char* upgradeId)
    {
        const auto upgrade = weaponEntry->second.find(upgradeId);
        return upgrade == weaponEntry->second.end() ? 0 : upgrade->second;
    };

    const int damageLevel = getLevel(ShopUpgradeIds::WeaponDamage);
    const int fireRateLevel = getLevel(ShopUpgradeIds::FireRate);
    const int magazineLevel = getLevel(ShopUpgradeIds::MagazineCapacity);
    const int rangeLevel = getLevel(ShopUpgradeIds::WeaponRange);
    weapon.applyUpgrades(
        damageLevel * 5,
        static_cast<float>(std::pow(0.9f, fireRateLevel)),
        magazineLevel * 5,
        1.f + 0.15f * rangeLevel);
}

void Player::setHp(int newHp)
{
    const int currentHp = getHp();
    if (newHp >= currentHp)
    {
        Entity::setHp(newHp);
        return;
    }

    int incomingDamage = currentHp - newHp;
    incomingDamage = applyEquipmentProtection(incomingDamage);
    const int absorbedDamage = std::min(temporaryShieldPoints, incomingDamage);
    temporaryShieldPoints -= absorbedDamage;
    incomingDamage -= absorbedDamage;
    const int mitigatedDamage = static_cast<int>(
        std::ceil(static_cast<float>(incomingDamage) * (1.f - damageResistance)));
    Entity::setHp(currentHp - mitigatedDamage);
}

int Player::applyEquipmentProtection(int incomingDamage)
{
    auto* equipment = dynamic_cast<DefensiveEquipmentItem*>(inventory.get(3));
    if (equipment == nullptr)
    {
        return incomingDamage;
    }

    const int remainingDamage = equipment->applyProtection(incomingDamage);
    const bool broken = equipment->getDurability() <= 0.f;
    if (broken)
    {
        inventory.removeItem(equipment);
        updateEquipmentSelection();
    }
    inventory.refreshPriorities();
    updateEquippedEquipmentAppearance();
    return remainingDamage;
}

void Player::takeHazardDamage(int damage)
{
    if (damage <= 0)
    {
        return;
    }

    const int mitigatedDamage = static_cast<int>(
        std::ceil(static_cast<float>(damage) * (1.f - hazardResistance)));
    setHp(getHp() - mitigatedDamage);
}

void Player::applyEquipmentLevel(EquipmentEra era, int level)
{
    equipmentEra = era;
    equipmentLevel = level;
    for (const std::unique_ptr<Item>& item : inventory.getItems())
    {
        if (auto* equipment =
                dynamic_cast<DefensiveEquipmentItem*>(item.get()))
        {
            equipment->updateForLevel(era, level);
        }
    }

    inventory.refreshPriorities();
    updateEquipmentSelection();
    updateEquippedEquipmentAppearance();
    updateEquippedInventoryItem();
}

bool Player::blockVirusHazard()
{
    auto* mask = dynamic_cast<MaskItem*>(inventory.get(3));
    if (mask == nullptr ||
        !mask->isEffectiveInCurrentLevel() ||
        mask->getDurability() <= 0.f)
    {
        return false;
    }

    mask->wear(10.f);
    if (mask->getDurability() <= 0.f)
    {
        inventory.removeItem(mask);
        updateEquipmentSelection();
    }
    inventory.refreshPriorities();
    updateEquippedEquipmentAppearance();
    updateEquippedInventoryItem();
    return true;
}

bool Player::attackTarget(Entity& target)
{
    if (!attackingThisFrame || target.getHp() <= 0) return false;

    sf::Vector2f diff = target.getPosition() - getPosition();
    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    int damage = attackDamage;
    float range = attackRange;
    if (const auto* meleeWeapon = dynamic_cast<const MeleeWeaponItem*>(
            inventory.get(selectedInventorySlot)))
    {
        damage = meleeWeapon->getMeleeDamage();
        range = meleeWeapon->getMeleeRange();
    }

    if (dist <= range) {
        target.setHp(target.getHp() - damage);
        return true;
    }
    return false;
}

void Player::addExp(int amount)
{
    if (amount <= 0) return;
    exp += amount;

    while (exp >= GameConfig::Player::ExperiencePerLevel) {
        exp -= GameConfig::Player::ExperiencePerLevel;
        ++playerLevel;
    }
}

int Player::getPlayerLevel() const
{
    return playerLevel;
}

int Player::getExp() const
{
    return exp;
}

bool Player::addItem(std::unique_ptr<Item>&& item)
{
    if (!item)
    {
        return false;
    }

    Weapon* weapon = dynamic_cast<Weapon*>(item.get());
    if (!inventory.addItem(std::move(item)))
    {
        return false;
    }

    if (weapon != nullptr && shopBaseStatsInitialized)
    {
        applyWeaponUpgrades(*weapon);
    }

    if (auto* equipment =
            dynamic_cast<DefensiveEquipmentItem*>(inventory.getItems().back().get()))
    {
        equipment->updateForLevel(equipmentEra, equipmentLevel);
        inventory.refreshPriorities();
        updateEquipmentSelection();
    }
    updateEquippedInventoryItem();
    updateEquippedEquipmentAppearance();
    return true;
}

bool Player::selectInventorySlotFromKey(sf::Keyboard::Key key)
{
    switch (key)
    {
    case sf::Keyboard::Key::Num1:
    case sf::Keyboard::Key::Numpad1:
        selectInventorySlot(0);
        return true;
    case sf::Keyboard::Key::Num2:
    case sf::Keyboard::Key::Numpad2:
        selectInventorySlot(1);
        return true;
    case sf::Keyboard::Key::Num3:
    case sf::Keyboard::Key::Numpad3:
        selectInventorySlot(2);
        return true;
    case sf::Keyboard::Key::Num4:
    case sf::Keyboard::Key::Numpad4:
        selectInventorySlot(3);
        return true;
    default:
        return false;
    }
}

void Player::selectInventorySlot(std::size_t index)
{
    if (index >= inventory.capacity())
    {
        return;
    }

    selectedInventorySlot = index;
    updateEquippedInventoryItem();
    Item* selectedItem = inventory.get(selectedInventorySlot);
    if (selectedItem != nullptr &&
        selectedItem->getType() == ItemType::GrayPotion)
    {
        applyGrayPotionEffect(
            GameConfig::Player::GrayPotionDuration,
            GameConfig::Player::GrayPotionSpeedMultiplier);
        inventory.removeAt(selectedInventorySlot);
        updateEquippedInventoryItem();
        selectedItem = nullptr;
    }
    updateEquippedEquipmentAppearance();
    setFirePotionSelected(
        selectedItem != nullptr &&
        selectedItem->getType() == ItemType::OrangePotion);
}

std::size_t Player::getSelectedInventorySlot() const
{
    return selectedInventorySlot;
}

void Player::updateEquippedEquipmentAppearance()
{
    const auto* equipment =
        dynamic_cast<const DefensiveEquipmentItem*>(inventory.get(3));
    setWearingMask(
        equipment != nullptr &&
        equipment->getType() == ItemType::Mask &&
        equipment->isEffectiveInCurrentLevel() &&
        equipment->getDurability() > 0.f);
}

void Player::updateEquipmentSelection()
{
    const auto* equipment =
        dynamic_cast<const DefensiveEquipmentItem*>(inventory.get(3));
    if (equipment != nullptr &&
        equipment->isEffectiveInCurrentLevel() &&
        equipment->getDurability() > 0.f)
    {
        selectedInventorySlot = 3;
    }
    else if (selectedInventorySlot == 3)
    {
        selectedInventorySlot = 0;
    }
}

void Player::updateEquippedInventoryItem()
{
    for (const std::unique_ptr<Item>& item : inventory.getItems())
    {
        Weapon* weapon = dynamic_cast<Weapon*>(item.get());
        if (weapon != nullptr)
        {
            weapon->setEquipped(false);
        }

    }

    if (selectedInventorySlot == 0)
    {
        Weapon* selectedWeapon =
            dynamic_cast<Weapon*>(inventory.get(selectedInventorySlot));
        if (selectedWeapon != nullptr)
        {
            selectedWeapon->setEquipped(true);
        }
    }
}

bool Player::isMeleeWeaponSelected() const
{
    return dynamic_cast<const MeleeWeaponItem*>(
               inventory.get(selectedInventorySlot)) != nullptr;
}

void Player::addItem(const std::string& item)
{
    if (!hasItem(item)) {
        savedInventoryIds.append(item);
    }
}

bool Player::hasItem(ItemType type) const
{
    return inventory.contains(type);
}

bool Player::hasItem(const std::string& item) const
{
    for (size_t i = 0; i < savedInventoryIds.size(); ++i) {
        if (savedInventoryIds[i] == item) {
            return true;
        }
    }
    return false;
}

bool Player::hasWeapon(const std::string& weaponId) const
{
    return inventory.containsWeaponId(weaponId);
}

bool Player::hasMeleeWeapon(const std::string& weaponId) const
{
    for (const std::unique_ptr<Item>& item : inventory.getItems())
    {
        const auto* meleeWeapon =
            dynamic_cast<const MeleeWeaponItem*>(item.get());
        if (meleeWeapon != nullptr &&
            meleeWeapon->getMeleeWeaponId() == weaponId)
        {
            return true;
        }
    }

    return false;
}

bool Player::hasGrantedEquipment(const std::string& equipmentId) const
{
    return grantedEquipmentIds.find(equipmentId) !=
        grantedEquipmentIds.end();
}

void Player::markEquipmentGranted(const std::string& equipmentId)
{
    grantedEquipmentIds.insert(equipmentId);
}

void Player::clearInventory()
{
    inventory.clear();
    selectedInventorySlot = 0;
    healNoticeAmount = 0;
    healNoticeRemaining = 0.f;
    grantedEquipmentIds.clear();
    savedInventoryIds.clear();
    setWearingMask(false);
    setFirePotionSelected(false);
    clearGrayPotionEffect();
}

Inventory& Player::getInventory()
{
    return inventory;
}

const Inventory& Player::getInventory() const
{
    return inventory;
}

Weapon* Player::getEquippedWeapon()
{
    Weapon* weapon =
        dynamic_cast<Weapon*>(inventory.get(selectedInventorySlot));
    return weapon != nullptr && weapon->isEquipped() ? weapon : nullptr;
}

const Weapon* Player::getEquippedWeapon() const
{
    const Weapon* weapon =
        dynamic_cast<const Weapon*>(inventory.get(selectedInventorySlot));
    return weapon != nullptr && weapon->isEquipped() ? weapon : nullptr;
}

bool Player::useMedkit()
{
    if (isDead() || getHp() >= getMaxHp())
    {
        return false;
    }

    std::size_t targetSlot = inventory.capacity();
    if (Item* selected = inventory.get(selectedInventorySlot);
        selected != nullptr && selected->getType() == ItemType::HealthPotion)
    {
        targetSlot = selectedInventorySlot;
    }
    else
    {
        for (std::size_t index = 0; index < inventory.capacity(); ++index)
        {
            Item* item = inventory.get(index);
            if (item != nullptr && item->getType() == ItemType::HealthPotion)
            {
                targetSlot = index;
                break;
            }
        }
    }

    if (targetSlot >= inventory.capacity())
    {
        return false;
    }

    Item* item = inventory.get(targetSlot);
    Medkit* medkit = dynamic_cast<Medkit*>(item);
    const int healAmount = medkit != nullptr
        ? medkit->getHealAmount()
        : static_cast<int>(std::lround(item->getDurability()));

    const int hpBefore = getHp();
    item->use();
    setHp(std::min(getMaxHp(), hpBefore + healAmount));
    healNoticeAmount = std::max(0, getHp() - hpBefore);
    healNoticeRemaining = healNoticeAmount > 0
        ? GameConfig::Medkit::HealNoticeDuration
        : 0.f;
    healNoticePosition = getPosition();
    inventory.removeAt(targetSlot);
    updateEquippedInventoryItem();
    statusEffectSystem.clearBleed();
    return true;
}

int Player::getHealNoticeAmount() const
{
    return healNoticeAmount;
}

float Player::getHealNoticeRemaining() const
{
    return healNoticeRemaining;
}

const sf::Vector2f& Player::getHealNoticePosition() const
{
    return healNoticePosition;
}

const Designar::DynArray<std::string>& Player::getSavedInventoryIds() const
{
    return savedInventoryIds;
}

void Player::addDefeatedBoss(const std::string& bossId)
{
    if (!hasDefeatedBoss(bossId)) {
        defeatedBosses.append(bossId);
    }
}

bool Player::hasDefeatedBoss(const std::string& bossId) const
{
    for (size_t i = 0; i < defeatedBosses.size(); ++i) {
        if (defeatedBosses[i] == bossId) {
            return true;
        }
    }
    return false;
}

const Designar::DynArray<std::string>& Player::getDefeatedBosses() const
{
    return defeatedBosses;
}

SaveData Player::exportSaveData(const std::string& currentEra, int levelId) const
{
    SaveData data = Entity::exportSaveData(currentEra, levelId);
    data.playerLevel = playerLevel;
    data.exp = exp;

    data.inventory.clear();
    for (size_t i = 0; i < savedInventoryIds.size(); ++i) {
        data.inventory.append(savedInventoryIds[i]);
    }

    data.defeatedBosses.clear();
    for (size_t i = 0; i < defeatedBosses.size(); ++i) {
        data.defeatedBosses.append(defeatedBosses[i]);
    }

    return data;
}

void Player::importSaveData(const SaveData& data)
{
    Entity::importSaveData(data);
    playerLevel = data.playerLevel;
    exp = data.exp;

    inventory.clear();
    selectedInventorySlot = 0;
    healNoticeAmount = 0;
    healNoticeRemaining = 0.f;
    grantedEquipmentIds.clear();
    savedInventoryIds.clear();
    setWearingMask(false);
    setFirePotionSelected(false);
    clearGrayPotionEffect();
    for (size_t i = 0; i < data.inventory.size(); ++i) {
        savedInventoryIds.append(data.inventory[i]);
    }

    defeatedBosses.clear();
    for (size_t i = 0; i < data.defeatedBosses.size(); ++i) {
        defeatedBosses.append(data.defeatedBosses[i]);
    }
}