#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/item/Weapon.hpp"

void PlayerWeaponSystem::updateWeapon(
    Player& player,
    float deltaTime,
    const Config& config,
    bool firingEnabled,
    const SpecialProjectileHandler& specialProjectileHandler,
    const ShotCallback& onNormalShot)
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    weapon->updateFireCooldown(deltaTime);
    if (!firingEnabled ||
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        !weapon->tryFire())
    {
        return;
    }

    const float direction = player.isFacingRight() ? 1.f : -1.f;
    const sf::Vector2f playerPosition = player.getPosition();
    const sf::Vector2f projectilePosition{
        playerPosition.x + direction * config.projectileSpawnOffsetX,
        playerPosition.y + config.projectileSpawnOffsetY
    };
    const bool handledBySpecialProjectile =
        specialProjectileHandler &&
        specialProjectileHandler(*weapon, projectilePosition, direction);
    if (!handledBySpecialProjectile)
    {
        projectiles.append(Bullet(
            projectilePosition,
            direction,
            config.projectileSpeed,
            static_cast<int>(weapon->getDamage()),
            config.projectileColor,
            config.projectileRadius,
            weapon->getRangeMultiplier()));
        if (onNormalShot)
        {
            onNormalShot();
        }
    }

    if (weapon->getAmmo() == 0)
    {
        Inventory& inventory = player.getInventory();
        inventory.removeItem(weapon);
        inventory.refreshPriorities();
        player.selectInventorySlot(0);
    }
}

void PlayerWeaponSystem::updateProjectiles(
    float deltaTime,
    const Designar::DynArray<Entity*>& targets,
    const Designar::DynArray<sf::FloatRect>& collisionAreas,
    const sf::FloatRect& worldBounds,
    const ProjectileCollisionHandler& collisionHandler,
    const EntityHitCallback& onEntityHit)
{
    for (std::size_t index = 0; index < projectiles.size();)
    {
        if (collisionHandler && collisionHandler(projectiles[index], deltaTime))
        {
            projectiles.remove_pos(index);
            continue;
        }

        if (!projectiles[index].update(
                deltaTime,
                targets,
                collisionAreas,
                worldBounds,
                onEntityHit))
        {
            projectiles.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void PlayerWeaponSystem::clearProjectiles()
{
    projectiles.clear();
}

void PlayerWeaponSystem::drawEquippedWeapon(
    Player& player,
    sf::RenderWindow& window,
    const Config& config) const
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    const sf::Vector2f playerPosition = player.getPosition();
    const float facingOffset = player.isFacingRight()
        ? GameConfig::Item::HeldWeaponOffsetX
        : -GameConfig::Item::HeldWeaponOffsetX;
    weapon->setPosition({
        playerPosition.x + facingOffset,
        playerPosition.y + GameConfig::Item::HeldWeaponOffsetY
    });
    weapon->getAnimation().setFacingRight(player.isFacingRight());
    weapon->drawHeld(window);
}

void PlayerWeaponSystem::drawProjectiles(sf::RenderWindow& window) const
{
    for (const Bullet& projectile : projectiles)
    {
        projectile.draw(window);
    }
}
