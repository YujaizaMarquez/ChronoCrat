#include "Game.hpp"
#include "Player.hpp"
#include "item/Weapon.hpp"
#include "States/LevelSelectionMenu.hpp"
#include "levels/Level1.hpp"
#include "levels/Level_present/level2.hpp"
#include "levels/FutureLevel1.hpp"
#include "States/UpgradeShopState.hpp"
#include "State.hpp"
#include "States/Menu.hpp"
#include <utility>

namespace
{
bool isWeaponUpgrade(const std::string& upgradeId)
{
    return upgradeId == ShopUpgradeIds::WeaponDamage ||
           upgradeId == ShopUpgradeIds::FireRate ||
           upgradeId == ShopUpgradeIds::MagazineCapacity ||
           upgradeId == ShopUpgradeIds::WeaponRange;
}
}

Game::Game() 
{
    initializeShopUpgradeCatalog();
    window = std::make_unique<sf::RenderWindow>(
        sf::VideoMode::getDesktopMode(),
        GameConfig::Window::Title,
        sf::State::Fullscreen);
    window->setFramerateLimit(GameConfig::Window::FrameRateLimit);
    states.push(std::make_unique<Menu>(window.get(), this));
}

Game::~Game() {}

void Game::pushState(std::unique_ptr<State> state) {
    states.push(std::move(state));
}

void Game::popState() {
    if (!states.is_empty()) {
        states.pop();
    }
}

void Game::returnToMainMenu()
{
    pendingTransition = [this]()
    {
        states.clear();
        hasActiveEra = false;
        pushState(std::make_unique<Menu>(window.get(), this));
    };
}

void Game::retryCurrentLevel()
{
    pendingTransition = [this]()
    {
        // Quitar LevelResultState y el nivel actual
        popState();
        popState();
        hasActiveEra = false;
        startLevel(lastPlayedEra, lastPlayedLevelNumber);
    };
}

void Game::startNextLevel()
{
    pendingTransition = [this]()
    {
        // Quitar LevelResultState y el nivel completado (queda LevelSelectionMenu debajo)
        popState();
        popState();
        hasActiveEra = false;

        const auto* nextLevel = levelTree.get_next_level(lastPlayedEra);
        if (nextLevel != nullptr)
        {
            startLevel(lastPlayedEra, nextLevel->get_key().number);
        }
        // Si el siguiente nivel aún no existe en startLevel() o ya toca minijefe,
        // se queda en LevelSelectionMenu mostrando el nuevo nodo desbloqueado.
    };
}

bool Game::startNewGame()
{
    if (hasActiveEra)
    {
        return false;
    }

    accumulatedCoins = 0;
    shopUpgradeLevels.clear();
    weaponUpgradeLevels.clear();
    pushState(
        std::make_unique<LevelSelectionMenu>(
            window.get(),
            this
        )
    );

    return true;
}



bool Game::startLevel(LevelEra era, int number)
{
    // Comprobar que el nivel solicitado esté desbloqueado.
    const auto* nextLevel = levelTree.get_next_level(era);

    if (nextLevel == nullptr ||
        nextLevel->get_key().number != number)
    {
        return false;
    }

    // Seleccionar la era.
    if (!selectEra(era))
        return false;

    // Los niveles disponibles se conectan explícitamente aquí.
    if (era == LevelEra::Past && number == 1)
    {
        lastPlayedEra = era;
        lastPlayedLevelNumber = number;
        pushState(std::make_unique<Level1>(window.get(), this));
        return true;
    }

    if (era == LevelEra::Present && number == 1)
    {
        lastPlayedEra = era;
        lastPlayedLevelNumber = number;
        pushState(std::make_unique<Level2>(window.get(), this));
        return true;
    }

    if (era == LevelEra::Future && number == 1)
    {
        lastPlayedEra = era;
        lastPlayedLevelNumber = number;
        pushState(std::make_unique<FutureLevel1>(window.get(), this));
        return true;
    }

    // Los otros escenarios se conectarán cuando existan sus clases.
    // No marcamos como iniciado un escenario que todavía no está implementado.
    hasActiveEra = false;

    return false;
}

bool Game::startMiniBoss(LevelEra era)
{
    if (!levelTree.can_fight_mini_boss(era))
        return false;

    // Todavía falta conectar las clases de los tres jefes.
    return false;
}

bool Game::startFinalBoss()
{
    if (!canFightFinalBoss())
        return false;

    // Todavía falta conectar la clase del jefe final.
    return false;
}


bool Game::selectEra(LevelEra era)
{
    if (hasActiveEra || levelTree.get_mini_boss(era) == nullptr ||
        levelTree.is_era_completed(era) ||
        levelTree.get_root()->get_key().completed)
    {
        return false;
    }

    activeEra = era;
    hasActiveEra = true;
    return true;
}

const Designar::MTreeNode<LevelInfo>* Game::getCurrentLevel() const
{
    return hasActiveEra ? levelTree.get_next_level(activeEra) : nullptr;
}

bool Game::completeCurrentLevel()
{
    if (!hasActiveEra)
        return false;

    if (!levelTree.complete_next_level(activeEra))
        return false;

    hasActiveEra = false;

    return true;
}

bool Game::canFightCurrentMiniBoss() const
{
    return hasActiveEra && levelTree.can_fight_mini_boss(activeEra);
}

bool Game::completeCurrentMiniBoss()
{
    if (!canFightCurrentMiniBoss() || !levelTree.complete_mini_boss(activeEra))
    {
        return false;
    }

    hasActiveEra = false;
    return true;
}

bool Game::canFightFinalBoss() const
{
    return !hasActiveEra && !levelTree.get_root()->get_key().completed &&
           levelTree.can_fight_final_boss();
}

bool Game::completeFinalBoss()
{
    return canFightFinalBoss() && levelTree.complete_final_boss();
}

void Game::addAccumulatedCoins(std::uint64_t amount)
{
    accumulatedCoins += amount;
}

std::uint64_t Game::getAccumulatedCoins() const
{
    return accumulatedCoins;
}

void Game::initializeShopUpgradeCatalog()
{
    const std::string machineGunImage = "assets/arma_ametralladora.png";
    shopUpgradeCatalog = {
        {
            ShopUpgradeIds::Weapons,
            {
                {
                    ShopUpgradeIds::Pistol,
                    {
                        "PISTOLA",
                        "ARMA LIGERA DE CORTO ALCANCE",
                        "assets/arma_pistola.png",
                        20, 0, 1, true, 15.f, 12, 0.35f, 0.9f, 256, 160, 0.3f
                    }
                },
                {
                    ShopUpgradeIds::Rifle,
                    {
                        "RIFLE",
                        "ARMA PRECISA DE LARGO ALCANCE",
                        "assets/arma_rifle.png",
                        35, 0, 1, true, 32.f, 30, 0.3f, 1.4f, 480, 144, 0.18f
                    }
                },
                {
                    ShopUpgradeIds::Shotgun,
                    {
                        "ESCOPETA",
                        "ALTO DANO A CORTA DISTANCIA",
                        "assets/arma_escopeta.png",
                        40, 0, 1, true, 50.f, 8, 0.75f, 0.7f, 496, 128, 0.2f
                    }
                },
                {
                    ShopUpgradeIds::MachineGun,
                    {
                        "AMETRALLADORA",
                        "ALTA CADENCIA Y GRAN CARGADOR",
                        machineGunImage,
                        50, 0, 1, true, 18.f, 45, 0.12f, 1.f, 480, 208, 0.18f
                    }
                },
                {
                    ShopUpgradeIds::WeaponDamage,
                    {
                        "DANO DEL ARMA",
                        "AUMENTA EL DANO EN 5",
                        machineGunImage,
                        12, 8, 5
                    }
                },
                {
                    ShopUpgradeIds::FireRate,
                    {
                        "VELOCIDAD DE DISPARO",
                        "DISPARA UN 10 POR CIENTO MAS RAPIDO",
                        machineGunImage,
                        15, 10, 5
                    }
                },
                {
                    ShopUpgradeIds::MagazineCapacity,
                    {
                        "CAPACIDAD DE MUNICION",
                        "ANADIR 5 BALAS AL CARGADOR",
                        machineGunImage,
                        10, 7, 5
                    }
                },
                {
                    ShopUpgradeIds::WeaponRange,
                    {
                        "ALCANCE Y DURACION",
                        "AUMENTA 15 POR CIENTO EL ALCANCE Y TIEMPO DEL PROYECTIL",
                        machineGunImage,
                        10, 7, 5
                    }
                }
            }
        },
        {
            ShopUpgradeIds::Health,
            {
                {
                    ShopUpgradeIds::MaximumHealth,
                    {
                        "VIDA MAXIMA",
                        "ANADIR 25 PUNTOS DE VIDA",
                        "assets/mejora_vida_maxima.png",
                        15, 10, 5
                    }
                },
                {
                    ShopUpgradeIds::RestoreHealth,
                    {
                        "RECUPERAR SALUD",
                        "RESTAURA HASTA 45 PUNTOS DE VIDA",
                        "assets/mejora_recuperar_salud.png",
                        8, 5, 5
                    }
                },
                {
                    ShopUpgradeIds::DamageResistance,
                    {
                        "RESISTENCIA AL DANO",
                        "REDUCE EL DANO RECIBIDO EN 5 POR CIENTO",
                        "assets/mejora_resistencia_dano.png",
                        15, 10, 5
                    }
                },
                {
                    ShopUpgradeIds::TemporaryShield,
                    {
                        "PROTECCION TEMPORAL",
                        "ANADIR 20 PUNTOS DE ESCUDO",
                        "assets/mejora_proteccion_temporal.png",
                        12, 8, 5
                    }
                }
            }
        },
        {
            ShopUpgradeIds::Skills,
            {
                {
                    ShopUpgradeIds::MovementSpeed,
                    {
                        "VELOCIDAD DE MOVIMIENTO",
                        "AUMENTA LA VELOCIDAD EN 10 POR CIENTO",
                        "assets/mejora_velocidad_movimiento.png",
                        12, 8, 5
                    }
                },
                {
                    ShopUpgradeIds::AttackCooldown,
                    {
                        "RECUPERACION DE ATAQUE",
                        "REDUCE EL TIEMPO ENTRE ATAQUES",
                        "assets/mejora_reducir_recarga_ataques.png",
                        15, 10, 5
                    }
                },
                {
                    ShopUpgradeIds::SpecialDuration,
                    {
                        "DURACION DE HABILIDADES",
                        "AUMENTA SU DURACION EN 15 POR CIENTO",
                        "assets/mejora_duracion_habilidades.png",
                        12, 8, 5
                    }
                },
                {
                    ShopUpgradeIds::HazardResistance,
                    {
                        "PELIGROS AMBIENTALES",
                        "REDUCE EL DANO AMBIENTAL EN 8 POR CIENTO",
                        "assets/mejora_resistencia_peligros.png",
                        15, 10, 5
                    }
                }
            }
        }
    };
}

const ShopUpgradeCatalog& Game::getShopUpgradeCatalog() const
{
    return shopUpgradeCatalog;
}

int Game::getShopUpgradeLevel(
    const std::string& category,
    const std::string& upgradeId) const
{
    const auto categoryEntry = shopUpgradeLevels.find(category);
    if (categoryEntry == shopUpgradeLevels.end())
    {
        return 0;
    }

    const auto upgradeEntry = categoryEntry->second.find(upgradeId);
    return upgradeEntry == categoryEntry->second.end()
        ? 0
        : upgradeEntry->second;
}

int Game::getWeaponUpgradeLevel(
    const std::string& weaponId,
    const std::string& upgradeId) const
{
    const auto weaponEntry = weaponUpgradeLevels.find(weaponId);
    if (weaponEntry == weaponUpgradeLevels.end())
    {
        return 0;
    }

    const auto upgradeEntry = weaponEntry->second.find(upgradeId);
    return upgradeEntry == weaponEntry->second.end()
        ? 0
        : upgradeEntry->second;
}

std::uint64_t Game::getShopUpgradePrice(
    const std::string& category,
    const std::string& upgradeId,
    const std::string& weaponId) const
{
    const auto categoryEntry = shopUpgradeCatalog.find(category);
    if (categoryEntry == shopUpgradeCatalog.end())
    {
        return 0;
    }
    const auto upgradeEntry = categoryEntry->second.find(upgradeId);
    if (upgradeEntry == categoryEntry->second.end())
    {
        return 0;
    }

    int level = 0;
    if (isWeaponUpgrade(upgradeId))
    {
        if (category != ShopUpgradeIds::Weapons ||
            weaponId.empty() ||
            getShopUpgradeLevel(category, weaponId) == 0)
        {
            return 0;
        }
        level = getWeaponUpgradeLevel(weaponId, upgradeId);
    }
    else
    {
        if (!weaponId.empty())
        {
            return 0;
        }
        level = getShopUpgradeLevel(category, upgradeId);
    }

    if (level >= upgradeEntry->second.maximumLevel)
    {
        return 0;
    }
    return upgradeEntry->second.basePrice +
           upgradeEntry->second.priceIncrease *
               static_cast<std::uint64_t>(level);
}

bool Game::purchaseShopUpgrade(
    const std::string& category,
    const std::string& upgradeId,
    const std::string& weaponId)
{
    const auto categoryEntry = shopUpgradeCatalog.find(category);
    if (categoryEntry == shopUpgradeCatalog.end())
    {
        return false;
    }
    const auto upgradeEntry = categoryEntry->second.find(upgradeId);
    if (upgradeEntry == categoryEntry->second.end())
    {
        return false;
    }

    const bool weaponUpgrade = isWeaponUpgrade(upgradeId);
    if (weaponUpgrade &&
        (category != ShopUpgradeIds::Weapons ||
         weaponId.empty() ||
         getShopUpgradeLevel(category, weaponId) == 0))
    {
        return false;
    }
    if (!weaponUpgrade && !weaponId.empty())
    {
        return false;
    }

    const int currentLevel = weaponUpgrade
        ? getWeaponUpgradeLevel(weaponId, upgradeId)
        : getShopUpgradeLevel(category, upgradeId);
    if (currentLevel >= upgradeEntry->second.maximumLevel)
    {
        return false;
    }

    const std::uint64_t price =
        getShopUpgradePrice(category, upgradeId, weaponId);
    if (accumulatedCoins < price)
    {
        return false;
    }

    accumulatedCoins -= price;
    if (weaponUpgrade)
    {
        weaponUpgradeLevels[weaponId][upgradeId] = currentLevel + 1;
    }
    else
    {
        shopUpgradeLevels[category][upgradeId] = currentLevel + 1;
    }
    return true;
}

void Game::applyShopUpgrades(Player& player) const
{
    player.applyShopUpgrades(shopUpgradeLevels, weaponUpgradeLevels);

    const auto category = shopUpgradeCatalog.find(ShopUpgradeIds::Weapons);
    if (category == shopUpgradeCatalog.end())
    {
        return;
    }

    const char* weaponIds[] = {
        ShopUpgradeIds::Pistol,
        ShopUpgradeIds::Rifle,
        ShopUpgradeIds::Shotgun,
        ShopUpgradeIds::MachineGun
    };
    for (const char* weaponId : weaponIds)
    {
        const auto entry = category->second.find(weaponId);
        if (entry == category->second.end() ||
            getShopUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) == 0 ||
            player.hasWeapon(weaponId))
        {
            continue;
        }

        const ShopUpgradeDefinition& definition = entry->second;
        auto weapon = std::make_unique<Weapon>(
            definition.imagePath,
            definition.frameWidth,
            definition.frameHeight,
            definition.visualScale,
            weaponId,
            definition.weaponDamage,
            definition.magazineCapacity,
            definition.fireInterval,
            definition.rangeMultiplier);
        if (!player.addItem(std::move(weapon)))
        {
            break;
        }
    }
}

const LevelTree& Game::getLevelTree() const
{
    return levelTree;
}

void Game::run() 
{
    sf::Clock clock;
    while (window->isOpen()) 
    {
        float deltaTime = clock.restart().asSeconds();

        // 1. Procesar eventos (solo para el estado superior)
        while (auto event = window->pollEvent()) {
            if (!states.is_empty()) {
                states.top()->handleEvent(*event);
            }

            if (event->is<sf::Event::Closed>()) {
                window->close();
            }
        }

        // 2. Actualizar (solo el estado superior)
        if (!states.is_empty()) 
        {
            states.top()->update(deltaTime);
        }

        // 3. Renderizar solo el estado superior
        window->clear(sf::Color::Black);

        if (!states.is_empty())
        {
            window->setView(window->getDefaultView());
            states.top()->draw();
        }

        window->display();
        if (pendingTransition)
        {
            auto action = std::move(pendingTransition);
            pendingTransition = nullptr;
            action();
        }
    }
}