#include "Game.hpp"
#include "GameConfig.hpp"
#include "Player.hpp"
#include "item/BoneItem.hpp"
#include "item/DefensiveEquipmentItem.hpp"
#include "item/KnifeItem.hpp"
#include "item/Medkit.hpp"
#include "item/MeleeWeaponItem.hpp"
#include "item/PotionItem.hpp"
#include "item/Weapon.hpp"
#include "States/LevelSelectionMenu.hpp"
#include "levels/level_past/Level1.hpp"
#include "levels/level_past/PastLevel2.hpp"
#include "levels/level_past/PastLevel3.hpp"
#include "levels/Level_present/level2.hpp"
#include "levels/Level_present/level2_present.hpp"
#include "levels/Level_Future/FutureLevel1.hpp"
#include "levels/Level_Future/FutureLevel2.hpp"
#include "levels/Level_Future/FutureMiniBoss.hpp"
#include "States/UpgradeShopState.hpp"
#include "State.hpp"
#include "States/Menu.hpp"
#include "States/LobbyState.hpp"
#include <utility>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <filesystem>
#include <iostream>

namespace
{
bool isWeaponUpgrade(const std::string& upgradeId)
{
    return upgradeId == ShopUpgradeIds::WeaponDamage ||
           upgradeId == ShopUpgradeIds::FireRate ||
           upgradeId == ShopUpgradeIds::MagazineCapacity ||
           upgradeId == ShopUpgradeIds::WeaponRange;
}

std::string eraToKey(LevelEra era)
{
    switch (era)
    {
        case LevelEra::Past: return "past";
        case LevelEra::Present: return "present";
        case LevelEra::Future: return "future";
        default: return "none";
    }
}

EquipmentEra levelEraToEquipmentEra(LevelEra era)
{
    switch (era)
    {
    case LevelEra::Past: return EquipmentEra::Past;
    case LevelEra::Present: return EquipmentEra::Present;
    case LevelEra::Future: return EquipmentEra::Future;
    default: return EquipmentEra::None;
    }
}

std::string eraToDisplayName(LevelEra era)
{
    switch (era)
    {
        case LevelEra::Past: return "PASADO";
        case LevelEra::Present: return "PRESENTE";
        case LevelEra::Future: return "FUTURO";
        default: return "LOBBY";
    }
}
}

Game::Game() 
{
    initializeShopUpgradeCatalog();
    initializeLevelTreeStates();
    window = std::make_unique<sf::RenderWindow>(
        sf::VideoMode::getDesktopMode(),
        GameConfig::Window::Title,
        sf::State::Fullscreen);
    window->setFramerateLimit(GameConfig::Window::FrameRateLimit);
    pushState(std::make_shared<Menu>(window.get(), this));
    
}

Game::~Game() {}

void Game::initializeLevelTreeStates()
{
    levelTree.bind_state(
        LevelInfo::Type::MiniBoss,
        LevelEra::Past,
        0,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<PastLevel3>(win, g);
        });

    levelTree.bind_state(
        LevelInfo::Type::Level,
        LevelEra::Past,
        1,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<Level1>(win, g);
        });

    levelTree.bind_state(
        LevelInfo::Type::Level,
        LevelEra::Past,
        2,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<PastLevel2>(win, g);
        });

    levelTree.bind_state(
        LevelInfo::Type::Level,
        LevelEra::Present,
        1,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<Level2>(win, g);
        });

    levelTree.bind_state(
        LevelInfo::Type::Level,
        LevelEra::Present,
        2,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<Level2Present>(win, g);
        });

    levelTree.bind_state(
        LevelInfo::Type::Level,
        LevelEra::Future,
        1,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<FutureLevel1>(win, g);
        });

    levelTree.bind_state(
        LevelInfo::Type::Level,
        LevelEra::Future,
        2,
        [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
        {
            return std::make_shared<FutureLevel2>(win, g);
        });

    levelTree.bind_state(
    LevelInfo::Type::MiniBoss,
    LevelEra::Future,
    0,
    [](sf::RenderWindow* win, Game* g) -> std::shared_ptr<State>
    {
        return std::make_shared<FutureMiniBoss>(win, g);
    });
}

void Game::pushState(std::shared_ptr<State> state)
{
    states.push(std::move(state));
}

void Game::popState()
{
    if (!states.is_empty())
    {
        states.pop();
    }
}

void Game::returnToMainMenu()
{
    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        unlockAllLevels = false;
        cheatBuffer.clear();
        pushState(std::make_unique<Menu>(window.get(), this));
    };
}

void Game::returnToLobby()
{
    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        pushState(std::make_shared<LobbyState>(window.get(), this));
    };
}

void Game::retryCurrentLevel()
{
    pendingTransition = [this]()
    {
        popState();
        popState();
        levelTree.release_node_state(
            lastPlayedType,
            lastPlayedEra,
            lastPlayedLevelNumber);
        hasActiveEra = false;

        if (lastPlayedType == LevelInfo::Type::MiniBoss)
        {
            startMiniBoss(lastPlayedEra);
        }
        else if (lastPlayedType == LevelInfo::Type::FinalBoss)
        {
            startFinalBoss();
        }
        else
        {
            startLevel(lastPlayedEra, lastPlayedLevelNumber);
        }
    };
}

void Game::startNextLevel()
{
    pendingTransition = [this]()
    {
        popState();
        popState();
        levelTree.release_node_state(
            lastPlayedType,
            lastPlayedEra,
            lastPlayedLevelNumber);
        hasActiveEra = false;

        if (unlockAllLevels)
        {
            return;
        }

        const auto* nextLevel = levelTree.get_next_level(lastPlayedEra);
        if (nextLevel != nullptr &&
            startLevel(lastPlayedEra, nextLevel->get_key().number))
        {
            return;
        }

        if (levelTree.can_fight_mini_boss(lastPlayedEra) &&
            startMiniBoss(lastPlayedEra))
        {
            return;
        }

        states.clear();
        levelTree.release_all_states();
        pushState(std::make_shared<LobbyState>(window.get(), this));
    };
}

bool Game::startNewGame()
{
    if (hasActiveEra)
    {
        return false;
    }

    levelTree.reset_progress();
    accumulatedCoins = unlockAllLevels
        ? GameConfig::Admin::CheatCoins
        : 0;
    ownedWeaponIds.clear();
    weaponInventoryOrder = WeaponInventoryOrder::Damage;
    shopUpgradeLevels.clear();
    weaponUpgradeLevels.clear();
    pendingMedkitHealAmounts.clear();
    pushState(std::make_shared<LobbyState>(window.get(), this));

    return true;
}

void Game::enableUnlockAllLevels()
{
    unlockAllLevels = true;
}

bool Game::areAllLevelsUnlocked() const
{
    return unlockAllLevels;
}

void Game::applyAdminBenefits(Player& player) const
{
    if (!unlockAllLevels)
    {
        return;
    }

    player.setMaxHp(std::max(
        player.getMaxHp(),
        GameConfig::Admin::CheatPlayerMaxHealth));
    player.setHp(player.getMaxHp());
    player.setAccumulatedCoins(accumulatedCoins);
}

bool Game::processCheatEvent(const sf::Event& event)
{
    const auto* textEntered = event.getIf<sf::Event::TextEntered>();
    if (textEntered == nullptr || textEntered->unicode >= 128)
    {
        return false;
    }

    const unsigned char raw =
        static_cast<unsigned char>(textEntered->unicode);
    if (!std::isalpha(raw))
    {
        return false;
    }

    constexpr char SecretCode[] = "PAJAYU";
    constexpr std::size_t SecretLength = 6;

    cheatBuffer.push_back(static_cast<char>(std::toupper(raw)));
    if (cheatBuffer.size() > SecretLength)
    {
        cheatBuffer.erase(0, cheatBuffer.size() - SecretLength);
    }

    if (cheatBuffer == SecretCode)
    {
        cheatBuffer.clear();
        const bool wasUnlocked = unlockAllLevels;
        enableUnlockAllLevels();
        if (!wasUnlocked)
        {
            addAccumulatedCoins(GameConfig::Admin::CheatCoins);
        }
        return !wasUnlocked;
    }

    return false;
}

bool Game::startLevel(LevelEra era, int number)
{
    if (!unlockAllLevels)
    {
        const auto* nextLevel = levelTree.get_next_level(era);
        if (nextLevel == nullptr ||
            nextLevel->get_key().number != number)
        {
            return false;
        }
    }

    if (!selectEra(era))
    {
        return false;
    }

    std::shared_ptr<State> levelState = levelTree.enter_node(
        LevelInfo::Type::Level,
        era,
        number,
        window.get(),
        this);

    if (!levelState)
    {
        hasActiveEra = false;
        return false;
    }

    lastPlayedType = LevelInfo::Type::Level;
    lastPlayedEra = era;
    lastPlayedLevelNumber = number;
    pushState(std::move(levelState));
    return true;
}

bool Game::startMiniBoss(LevelEra era)
{
    if ((!unlockAllLevels && !levelTree.can_fight_mini_boss(era)) ||
        !selectEra(era))
    {
        return false;
    }

    std::shared_ptr<State> bossState = levelTree.enter_node(
        LevelInfo::Type::MiniBoss,
        era,
        0,
        window.get(),
        this);

    if (!bossState)
    {
        hasActiveEra = false;
        return false;
    }

    lastPlayedType = LevelInfo::Type::MiniBoss;
    lastPlayedEra = era;
    lastPlayedLevelNumber = 0;
    pushState(std::move(bossState));
    return true;
}

bool Game::startFinalBoss()
{
    if (!canFightFinalBoss())
    {
        return false;
    }

    std::shared_ptr<State> bossState = levelTree.enter_node(
        LevelInfo::Type::FinalBoss,
        LevelEra::None,
        0,
        window.get(),
        this);

    if (!bossState)
    {
        return false;
    }

    lastPlayedType = LevelInfo::Type::FinalBoss;
    lastPlayedEra = LevelEra::None;
    lastPlayedLevelNumber = 0;
    pushState(std::move(bossState));
    return true;
}

bool Game::selectEra(LevelEra era)
{
    const auto* finalBoss =
        levelTree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
    if (hasActiveEra || levelTree.get_mini_boss(era) == nullptr ||
        levelTree.is_era_completed(era) ||
        (finalBoss != nullptr && finalBoss->get_key().completed))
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
    {
        return false;
    }

    if (!unlockAllLevels)
    {
        if (!levelTree.complete_next_level(activeEra))
        {
            return false;
        }
    }

    hasActiveEra = false;
    return true;
}

bool Game::canFightCurrentMiniBoss() const
{
    return hasActiveEra &&
           (unlockAllLevels || levelTree.can_fight_mini_boss(activeEra));
}

bool Game::completeCurrentMiniBoss()
{
    if (!hasActiveEra)
    {
        return false;
    }

    if (!unlockAllLevels)
    {
        if (!canFightCurrentMiniBoss() || !levelTree.complete_mini_boss(activeEra))
        {
            return false;
        }
    }

    hasActiveEra = false;
    return true;
}

bool Game::canFightFinalBoss() const
{
    const auto* finalBoss =
        levelTree.get_node(LevelInfo::Type::FinalBoss, LevelEra::None);
    return !hasActiveEra && finalBoss != nullptr &&
           !finalBoss->get_key().completed &&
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
            ShopUpgradeIds::MeleeWeapons,
            {
                {
                    ShopUpgradeIds::Bone,
                    {
                        "HUESO",
                        "ARMA PREHISTORICA DE GRAN ALCANCE",
                        "",
                        18, 0, 1, false, 0.f, 0, 0.f, 1.f, 32, 16, 2.f,
                        true, 55, 105.f, MeleeEraAffinity::Past, 50
                    }
                },
                {
                    ShopUpgradeIds::Knife,
                    {
                        "CUCHILLO",
                        "ARMA RAPIDA, POTENCIADA EN LA ERA PRESENTE",
                        "",
                        25, 0, 1, false, 0.f, 0, 0.f, 1.f, 32, 16, 2.f,
                        true, 42, 90.f, MeleeEraAffinity::Present, 50
                    }
                }
            }
        },
        {
            ShopUpgradeIds::Equipment,
            {
                {
                    ShopUpgradeIds::WoodShield,
                    {
                        "ESCUDO DE MADERA",
                        "LIGERO Y EFECTIVO EN LA PREHISTORIA; MAS DEBIL EN EL PRESENTE",
                        "",
                        24, 0, 1, false, 0.f, 0, 0.f, 1.f, 16, 16, 2.f,
                        false, 0, 0.f, MeleeEraAffinity::Past, 50,
                        ShopEquipmentKind::WoodShield, 120.f, 0.25f, 0.5f,
                        EquipmentEra::Past, 2
                    }
                },
                {
                    ShopUpgradeIds::MetalShield,
                    {
                        "ESCUDO DE METAL",
                        "PROTECCION RESISTENTE, CON AFINIDAD AL NIVEL MEDIEVAL",
                        "",
                        55, 0, 1, false, 0.f, 0, 0.f, 1.f, 16, 16, 2.f,
                        false, 0, 0.f, MeleeEraAffinity::Past, 50,
                        ShopEquipmentKind::MetalShield, 220.f, 0.45f, 0.5f,
                        EquipmentEra::Past, 3
                    }
                },
                {
                    ShopUpgradeIds::Mask,
                    {
                        "TAPABOCAS",
                        "BLOQUEA LOS TUBOS DE VIRUS DEL PRIMER NIVEL PRESENTE",
                        GameConfig::Level2::TapabocasImagePath,
                        20, 0, 1, false, 0.f, 0, 0.f, 1.f, 20, 20, 1.f,
                        false, 0, 0.f, MeleeEraAffinity::Present, 50,
                        ShopEquipmentKind::Mask, 100.f, 0.f, 1.f,
                        EquipmentEra::Present, 1
                    }
                },
                {
                    ShopUpgradeIds::Armor,
                    {
                        "ARMADURA",
                        "PROTECCION GENERAL, REFORZADA PARA LA GUERRA DEL PASADO 1",
                        "",
                        40, 0, 1, false, 0.f, 0, 0.f, 1.f, 16, 16, 2.f,
                        false, 0, 0.f, MeleeEraAffinity::Past, 50,
                        ShopEquipmentKind::Armor, 180.f, 0.3f, 0.4f,
                        EquipmentEra::Past, 1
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
                    ShopUpgradeIds::Medkit,
                    {
                        "COMPRAR BOTIQUIN",
                        "RECUPERA ENTRE 20 Y 100 PUNTOS DE VIDA",
                        "assets/mejora_recuperar_salud.png",
                        GameConfig::Medkit::ShopPrice, 0, 1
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
    if (category == ShopUpgradeIds::Health &&
        upgradeId == ShopUpgradeIds::Medkit)
    {
        return weaponId.empty() ? GameConfig::Medkit::ShopPrice : 0;
    }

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
    if (category == ShopUpgradeIds::Health &&
        upgradeId == ShopUpgradeIds::Medkit)
    {
        const std::uint64_t price =
            getShopUpgradePrice(category, upgradeId, weaponId);
        if (price == 0 || accumulatedCoins < price)
        {
            return false;
        }

        pendingMedkitHealAmounts.push_back(Medkit::rollHealAmount());
        accumulatedCoins -= price;
        return true;
    }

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
        if (category == ShopUpgradeIds::Weapons &&
            upgradeEntry->second.unlocksWeapon)
        {
            addOwnedWeapon(upgradeId);
        }
    }
    return true;
}

void Game::applyPendingMedkits(Player& player)
{
    for (std::size_t index = 0; index < pendingMedkitHealAmounts.size();)
    {
        auto medkit = std::make_unique<Medkit>(
            GameConfig::Medkit::ImagePath,
            pendingMedkitHealAmounts[index]);
        if (!player.addItem(std::move(medkit)))
        {
            break;
        }
        pendingMedkitHealAmounts.erase(
            pendingMedkitHealAmounts.begin() +
            static_cast<std::ptrdiff_t>(index));
    }
}

const std::vector<int>& Game::getPendingMedkitHealAmounts() const
{
    return pendingMedkitHealAmounts;
}

const std::vector<InventoryItemSaveData>&
Game::getSavedInventoryItems() const
{
    return savedInventoryItems;
}

void Game::initializePlayerInventory(Player& player)
{
    if (!hasSavedInventory)
    {
        applyShopUpgrades(player);
        return;
    }

    player.clearInventory();
    std::vector<std::pair<Weapon*, int>> restoredWeapons;
    std::vector<std::pair<DefensiveEquipmentItem*, float>> restoredEquipment;

    for (const InventoryItemSaveData& savedItem : savedInventoryItems)
    {
        std::unique_ptr<Item> item;
        switch (savedItem.type)
        {
        case ItemType::Weapon:
        {
            std::unique_ptr<Weapon> weapon;
            if (savedItem.id == "mp40")
            {
                weapon = std::make_unique<Weapon>();
            }
            else if (savedItem.id == GameConfig::Level2::InjectorId)
            {
                weapon = std::make_unique<Weapon>(
                    GameConfig::Level2::InjectorImagePath,
                    GameConfig::Level2::InjectorFrameWidth,
                    GameConfig::Level2::InjectorFrameHeight,
                    GameConfig::Level2::InjectorVisualScale,
                    GameConfig::Level2::InjectorId,
                    GameConfig::Weapon::Damage,
                    GameConfig::Weapon::MagazineCapacity,
                    GameConfig::Weapon::FireInterval,
                    1.f);
            }
            else if (savedItem.id == GameConfig::Weapon::RocketLauncherId)
            {
                const bool hasCustomSprite = std::filesystem::exists(
                    GameConfig::Weapon::RocketLauncherImagePath);
                weapon = std::make_unique<Weapon>(
                    hasCustomSprite
                        ? GameConfig::Weapon::RocketLauncherImagePath
                        : GameConfig::Weapon::RocketLauncherFallbackImagePath,
                    hasCustomSprite
                        ? GameConfig::Weapon::RocketLauncherFrameWidth
                        : GameConfig::Weapon::RocketLauncherFallbackFrameWidth,
                    hasCustomSprite
                        ? GameConfig::Weapon::RocketLauncherFrameHeight
                        : GameConfig::Weapon::RocketLauncherFallbackFrameHeight,
                    hasCustomSprite
                        ? GameConfig::Weapon::RocketLauncherVisualScale
                        : GameConfig::Weapon::RocketLauncherFallbackVisualScale,
                    GameConfig::Weapon::RocketLauncherId,
                    GameConfig::Weapon::RocketLauncherDamage,
                    GameConfig::Weapon::RocketLauncherMagazineCapacity,
                    GameConfig::Weapon::RocketLauncherFireInterval,
                    GameConfig::Weapon::RocketLauncherRangeMultiplier);
            }
            else
            {
                const auto category =
                    shopUpgradeCatalog.find(ShopUpgradeIds::Weapons);
                const auto definition = category == shopUpgradeCatalog.end()
                    ? ShopUpgradeCategory::const_iterator{}
                    : category->second.find(savedItem.id);
                if (category != shopUpgradeCatalog.end() &&
                    definition != category->second.end() &&
                    definition->second.unlocksWeapon)
                {
                    const ShopUpgradeDefinition& weaponData =
                        definition->second;
                    weapon = std::make_unique<Weapon>(
                        weaponData.imagePath,
                        weaponData.frameWidth,
                        weaponData.frameHeight,
                        weaponData.visualScale,
                        savedItem.id,
                        weaponData.weaponDamage,
                        weaponData.magazineCapacity,
                        weaponData.fireInterval,
                        weaponData.rangeMultiplier);
                }
            }

            if (weapon == nullptr)
            {
                std::cerr << "[Game] No se pudo restaurar el arma guardada: "
                          << savedItem.id << "\n";
                continue;
            }

            Weapon* weaponPointer = weapon.get();
            item = std::move(weapon);
            if (player.addItem(std::move(item)))
            {
                restoredWeapons.emplace_back(
                    weaponPointer,
                    savedItem.ammo);
            }
            break;
        }
        case ItemType::HealthPotion:
            if (savedItem.healAmount <
                    GameConfig::Medkit::MinimumHealAmount ||
                savedItem.healAmount >
                    GameConfig::Medkit::MaximumHealAmount)
            {
                std::cerr << "[Game] Curacion guardada invalida: "
                          << savedItem.healAmount << "\n";
                continue;
            }
            item = std::make_unique<Medkit>(
                GameConfig::Medkit::ImagePath,
                savedItem.healAmount);
            player.addItem(std::move(item));
            break;
        case ItemType::StaminaPotion:
            std::cerr << "[Game] No hay una pocion de energia restaurable\n";
            continue;
        case ItemType::MeleeWeapon:
            if (savedItem.id == ShopUpgradeIds::Bone)
            {
                item = std::make_unique<BoneItem>();
            }
            else if (savedItem.id == ShopUpgradeIds::Knife)
            {
                item = std::make_unique<KnifeItem>();
            }
            else
            {
                std::cerr << "[Game] Arma melee guardada desconocida: "
                          << savedItem.id << "\n";
                continue;
            }
            player.addItem(std::move(item));
            break;
        case ItemType::Mask:
        case ItemType::Shield:
        case ItemType::Armor:
        {
            const auto category =
                shopUpgradeCatalog.find(ShopUpgradeIds::Equipment);
            const auto definition = category == shopUpgradeCatalog.end()
                ? ShopUpgradeCategory::const_iterator{}
                : category->second.find(savedItem.id);
            if (category == shopUpgradeCatalog.end() ||
                definition == category->second.end() ||
                definition->second.equipmentKind == ShopEquipmentKind::None)
            {
                std::cerr << "[Game] Equipo guardado desconocido: "
                          << savedItem.id << "\n";
                continue;
            }

            item = createDefensiveEquipmentItem(
                savedItem.id,
                definition->second);
            auto* equipment =
                dynamic_cast<DefensiveEquipmentItem*>(item.get());
            if (equipment == nullptr)
            {
                std::cerr << "[Game] No se pudo restaurar el equipo: "
                          << savedItem.id << "\n";
                continue;
            }

            if (player.addItem(std::move(item)))
            {
                restoredEquipment.emplace_back(
                    equipment,
                    savedItem.durability);
            }
            break;
        }
        case ItemType::GrayPotion:
            item = std::make_unique<PotionItem>(
                ItemType::GrayPotion,
                GameConfig::Level2::GrayPotionImagePath);
            player.addItem(std::move(item));
            break;
        case ItemType::OrangePotion:
            item = std::make_unique<PotionItem>(
                ItemType::OrangePotion,
                GameConfig::Level2::OrangePotionImagePath);
            player.addItem(std::move(item));
            break;
        case ItemType::None:
        case ItemType::Coin:
            std::cerr << "[Game] Tipo de objeto guardado no restaurable\n";
            break;
        }
    }

    applyShopUpgrades(player);
    for (const auto& savedWeapon : restoredWeapons)
    {
        savedWeapon.first->setAmmo(savedWeapon.second);
    }
    for (const auto& savedEquipment : restoredEquipment)
    {
        DefensiveEquipmentItem* equipment = savedEquipment.first;
        const float targetDurability = std::clamp(
            savedEquipment.second,
            0.f,
            equipment->getMaximumDurability());
        equipment->wear(equipment->getDurability() - targetDurability);
    }
    player.getInventory().refreshPriorities();
    player.restoreInventorySelection(savedSelectedInventorySlot);
}

void Game::capturePlayerInventory(const Player& player)
{
    std::vector<InventoryItemSaveData> savedItems;
    savedItems.reserve(player.getInventory().getItems().size());

    for (const std::unique_ptr<Item>& item :
         player.getInventory().getItems())
    {
        InventoryItemSaveData savedItem;
        savedItem.type = item->getType();
        bool supported = true;
        switch (item->getType())
        {
        case ItemType::Weapon:
            if (const auto* weapon = dynamic_cast<const Weapon*>(item.get()))
            {
                savedItem.id = weapon->getWeaponId();
                savedItem.ammo = weapon->getAmmo();
            }
            else
            {
                supported = false;
            }
            break;
        case ItemType::HealthPotion:
            if (const auto* medkit = dynamic_cast<const Medkit*>(item.get()))
            {
                savedItem.healAmount = medkit->getHealAmount();
            }
            else
            {
                supported = false;
            }
            break;
        case ItemType::MeleeWeapon:
            if (const auto* melee =
                    dynamic_cast<const MeleeWeaponItem*>(item.get()))
            {
                savedItem.id = melee->getMeleeWeaponId();
            }
            else
            {
                supported = false;
            }
            break;
        case ItemType::Mask:
        case ItemType::Shield:
        case ItemType::Armor:
            if (const auto* equipment =
                    dynamic_cast<const DefensiveEquipmentItem*>(item.get()))
            {
                savedItem.id = equipment->getEquipmentId();
                savedItem.durability = equipment->getDurability();
            }
            else
            {
                supported = false;
            }
            break;
        case ItemType::GrayPotion:
        case ItemType::OrangePotion:
            break;
        case ItemType::StaminaPotion:
        case ItemType::None:
        case ItemType::Coin:
            supported = false;
            break;
        }

        if (!supported)
        {
            std::cerr << "[Game] No se puede persistir el objeto del tipo "
                      << static_cast<int>(item->getType()) << "\n";
            continue;
        }
        savedItems.push_back(std::move(savedItem));
    }

    savedInventoryItems = std::move(savedItems);
    savedSelectedInventorySlot =
        player.getSelectedInventorySlot();
    hasSavedInventory = true;
}

void Game::applyShopUpgrades(Player& player) const
{
    player.getInventory().setWeaponOrder(weaponInventoryOrder);
    player.applyShopUpgrades(shopUpgradeLevels, weaponUpgradeLevels);
    player.applyEquipmentLevel(
        levelEraToEquipmentEra(lastPlayedEra),
        lastPlayedLevelNumber);

    const auto category = shopUpgradeCatalog.find(ShopUpgradeIds::Weapons);
    if (category == shopUpgradeCatalog.end())
    {
        return;
    }

    for (const std::string& weaponId : ownedWeaponIds)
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

    const auto meleeCategory =
        shopUpgradeCatalog.find(ShopUpgradeIds::MeleeWeapons);
    if (meleeCategory != shopUpgradeCatalog.end())
    {
        for (const auto& entry : meleeCategory->second)
        {
            if (!entry.second.unlocksMeleeWeapon ||
                getShopUpgradeLevel(ShopUpgradeIds::MeleeWeapons, entry.first) == 0 ||
                player.hasMeleeWeapon(entry.first))
            {
                continue;
            }

            std::unique_ptr<Item> meleeWeapon;
            if (entry.first == ShopUpgradeIds::Bone)
            {
                meleeWeapon = std::make_unique<BoneItem>();
            }
            else if (entry.first == ShopUpgradeIds::Knife)
            {
                meleeWeapon = std::make_unique<KnifeItem>();
            }
            if (meleeWeapon != nullptr)
            {
                player.addItem(std::move(meleeWeapon));
            }
        }
    }

    const auto equipmentCategory =
        shopUpgradeCatalog.find(ShopUpgradeIds::Equipment);
    if (equipmentCategory != shopUpgradeCatalog.end())
    {
        for (const auto& entry : equipmentCategory->second)
        {
            if (entry.second.equipmentKind == ShopEquipmentKind::None ||
                getShopUpgradeLevel(
                    ShopUpgradeIds::Equipment,
                    entry.first) == 0 ||
                player.hasGrantedEquipment(entry.first))
            {
                continue;
            }

            bool alreadyOwned = false;
            for (const std::unique_ptr<Item>& item :
                 player.getInventory().getItems())
            {
                const auto* equipment =
                    dynamic_cast<const DefensiveEquipmentItem*>(item.get());
                if (equipment != nullptr &&
                    equipment->getEquipmentId() == entry.first)
                {
                    alreadyOwned = true;
                    break;
                }
            }
            if (!alreadyOwned)
            {
                if (player.addItem(createDefensiveEquipmentItem(
                        entry.first,
                        entry.second)))
                {
                    player.markEquipmentGranted(entry.first);
                }
            }
            else
            {
                player.markEquipmentGranted(entry.first);
            }
        }
    }

    for (const std::unique_ptr<Item>& item : player.getInventory().getItems())
    {
        auto* meleeWeapon = dynamic_cast<MeleeWeaponItem*>(item.get());
        if (meleeWeapon == nullptr)
        {
            continue;
        }

        const bool matchingEra =
            (activeEra == LevelEra::Past &&
             meleeWeapon->getEraAffinity() == MeleeEraAffinity::Past) ||
            (activeEra == LevelEra::Present &&
             meleeWeapon->getEraAffinity() == MeleeEraAffinity::Present) ||
            (activeEra == LevelEra::Future &&
             meleeWeapon->getEraAffinity() == MeleeEraAffinity::Future);
        meleeWeapon->setEraBonusActive(matchingEra);
    }
    player.getInventory().refreshPriorities();
    player.applyEquipmentLevel(
        levelEraToEquipmentEra(lastPlayedEra),
        lastPlayedLevelNumber);
}

const std::vector<std::string>& Game::getOwnedWeaponIds() const
{
    return ownedWeaponIds;
}

bool Game::ownsWeapon(const std::string& weaponId) const
{
    return std::find(
               ownedWeaponIds.begin(),
               ownedWeaponIds.end(),
               weaponId) != ownedWeaponIds.end();
}

bool Game::addOwnedWeapon(const std::string& weaponId)
{
    if (getShopUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) == 0 ||
        ownsWeapon(weaponId))
    {
        return false;
    }

    ownedWeaponIds.push_back(weaponId);
    return true;
}

std::string Game::getTopOwnedWeaponIdExcept(
    const std::string& excludedWeaponId) const
{
    const auto category = shopUpgradeCatalog.find(ShopUpgradeIds::Weapons);
    if (category == shopUpgradeCatalog.end())
    {
        return {};
    }

    std::string bestWeaponId;
    int bestPriority = 0;
    for (const std::string& weaponId : ownedWeaponIds)
    {
        if (weaponId == excludedWeaponId)
        {
            continue;
        }

        const auto definition = category->second.find(weaponId);
        if (definition == category->second.end())
        {
            continue;
        }

        int priority = 0;
        if (weaponInventoryOrder == WeaponInventoryOrder::Ammunition)
        {
            priority = definition->second.magazineCapacity +
                getWeaponUpgradeLevel(
                    weaponId,
                    ShopUpgradeIds::MagazineCapacity) * 5;
        }
        else
        {
            priority = static_cast<int>(definition->second.weaponDamage) +
                getWeaponUpgradeLevel(
                    weaponId,
                    ShopUpgradeIds::WeaponDamage) * 5;
        }

        if (bestWeaponId.empty() || priority > bestPriority)
        {
            bestWeaponId = weaponId;
            bestPriority = priority;
        }
    }

    return bestWeaponId;
}

bool Game::discardOwnedWeapon(const std::string& weaponId)
{
    const auto weapon = std::find(
        ownedWeaponIds.begin(),
        ownedWeaponIds.end(),
        weaponId);
    if (weapon == ownedWeaponIds.end())
    {
        return false;
    }

    ownedWeaponIds.erase(weapon);
    return true;
}

WeaponInventoryOrder Game::getWeaponInventoryOrder() const
{
    return weaponInventoryOrder;
}

void Game::setWeaponInventoryOrder(WeaponInventoryOrder order)
{
    weaponInventoryOrder = order;
}

const LevelTree& Game::getLevelTree() const
{
    return levelTree;
}

void Game::startIrisTransition(
    const sf::Vector2f& screenCenter,
    std::function<void()> onMidpoint,
    float closeDuration,
    float openDuration)
{
    if (irisTransition.phase != IrisTransition::Phase::Inactive)
    {
        return;
    }

    irisTransition.phase = IrisTransition::Phase::Closing;
    irisTransition.progress = 0.f;
    irisTransition.closeDuration = std::max(0.05f, closeDuration);
    irisTransition.openDuration = std::max(0.05f, openDuration);
    irisTransition.center = screenCenter;
    irisTransition.onMidpoint = std::move(onMidpoint);
}

bool Game::isTransitioning() const
{
    return irisTransition.phase != IrisTransition::Phase::Inactive;
}

void Game::updateIrisTransition(float deltaTime)
{
    if (irisTransition.phase == IrisTransition::Phase::Inactive)
    {
        return;
    }

    // Limita el salto de deltaTime tras cargar texturas pesadas de un nivel
    const float dt = std::min(deltaTime, 0.05f);

    if (irisTransition.phase == IrisTransition::Phase::Closing)
    {
        irisTransition.progress += dt / irisTransition.closeDuration;
        if (irisTransition.progress >= 1.f)
        {
            irisTransition.progress = 0.f;
            irisTransition.phase = IrisTransition::Phase::Opening;

            const sf::Vector2u winSize = window->getSize();
            irisTransition.center = {
                static_cast<float>(winSize.x) * 0.5f,
                static_cast<float>(winSize.y) * 0.5f
            };

            auto action = std::move(irisTransition.onMidpoint);
            irisTransition.onMidpoint = nullptr;
            if (action)
            {
                action();
            }
        }
    }
    else if (irisTransition.phase == IrisTransition::Phase::Opening)
    {
        irisTransition.progress += dt / irisTransition.openDuration;
        if (irisTransition.progress >= 1.f)
        {
            irisTransition.phase = IrisTransition::Phase::Inactive;
            irisTransition.progress = 0.f;
        }
    }
}

void Game::drawIrisTransition()
{
    if (irisTransition.phase == IrisTransition::Phase::Inactive)
    {
        return;
    }

    window->setView(window->getDefaultView());
    const sf::Vector2u winSize = window->getSize();
    const float winW = static_cast<float>(winSize.x);
    const float winH = static_cast<float>(winSize.y);

    const float dx = std::max(irisTransition.center.x, winW - irisTransition.center.x);
    const float dy = std::max(irisTransition.center.y, winH - irisTransition.center.y);
    const float maxRadius = std::hypot(dx, dy) + 24.f;

    const float t = std::clamp(irisTransition.progress, 0.f, 1.f);
    const float eased = t * t * (3.f - 2.f * t);

    const float holeRadius =
        irisTransition.phase == IrisTransition::Phase::Closing
            ? maxRadius * (1.f - eased)
            : maxRadius * eased;

    if (holeRadius <= 1.f)
    {
        sf::RectangleShape blackout({winW, winH});
        blackout.setFillColor(sf::Color::Black);
        window->draw(blackout);
        return;
    }

    constexpr std::size_t segments = 64;
    constexpr float twoPi = 6.28318530718f;
    const float outerRadius = maxRadius + 64.f;

    sf::VertexArray mask(sf::PrimitiveType::TriangleStrip, (segments + 1) * 2);
    for (std::size_t i = 0; i <= segments; ++i)
    {
        const float angle = twoPi * static_cast<float>(i) / static_cast<float>(segments);
        const float cosA = std::cos(angle);
        const float sinA = std::sin(angle);

        const std::size_t idx = i * 2;
        mask[idx].position = {
            irisTransition.center.x + cosA * holeRadius,
            irisTransition.center.y + sinA * holeRadius
        };
        mask[idx].color = sf::Color::Black;

        mask[idx + 1].position = {
            irisTransition.center.x + cosA * outerRadius,
            irisTransition.center.y + sinA * outerRadius
        };
        mask[idx + 1].color = sf::Color::Black;
    }

    window->draw(mask);
}
void Game::run()
{
    sf::Clock clock;
    while (window->isOpen())
    {
        float deltaTime = clock.restart().asSeconds();

        while (auto event = window->pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window->close();
                continue;
            }

            if (!states.is_empty() &&
                irisTransition.phase != IrisTransition::Phase::Closing)
            {
                states.top()->handleEvent(*event);
            }
        }

        if (!states.is_empty() &&
            irisTransition.phase != IrisTransition::Phase::Closing)
        {
            states.top()->update(deltaTime);
        }

        updateIrisTransition(deltaTime);

        window->clear(sf::Color::Black);

        if (!states.is_empty())
        {
            window->setView(window->getDefaultView());
            states.top()->draw();
        }

        drawIrisTransition();

        window->display();
        if (pendingTransition)
        {
            auto action = std::move(pendingTransition);
            pendingTransition = nullptr;
            action();
        }
    }
}

void Game::requestPopState()
{
    pendingTransition = [this]()
    {
        popState();
    };
}

SaveData Game::buildSaveData() const
{
    SaveData data;
    data.currentEra = eraToDisplayName(lastPlayedEra);
    data.levelId = lastPlayedLevelNumber;
    data.accumulatedCoins = accumulatedCoins;
    data.weaponInventoryOrder =
        static_cast<int>(weaponInventoryOrder);
    data.hasOwnedWeaponData = true;
    for (const std::string& weaponId : ownedWeaponIds)
    {
        data.ownedWeaponIds.append(weaponId);
    }
    data.shopUpgradeLevels = shopUpgradeLevels;
    data.weaponUpgradeLevels = weaponUpgradeLevels;
    for (const int healAmount : pendingMedkitHealAmounts)
    {
        data.pendingMedkitHealAmounts.append(healAmount);
    }

    const LevelEra eras[] = {LevelEra::Past, LevelEra::Present, LevelEra::Future};
    const int levelsPerEra = levelTree.get_levels_per_era();
    for (LevelEra era : eras)
    {
        const std::string prefix = eraToKey(era);
        for (int number = 1; number <= levelsPerEra; ++number)
        {
            if (levelTree.is_node_completed(LevelInfo::Type::Level, era, number))
            {
                data.completedNodes.append(
                    prefix + "_level_" + std::to_string(number));
            }
        }
        if (levelTree.is_node_completed(LevelInfo::Type::MiniBoss, era, 0))
        {
            data.completedNodes.append(prefix + "_miniboss");
        }
    }

    if (levelTree.is_node_completed(LevelInfo::Type::FinalBoss, LevelEra::None, 0))
    {
        data.completedNodes.append("final_boss");
    }

    return data;
}

bool Game::saveGameToSlot(int slot) const
{
    return SaveManager::saveSlot(slot, buildSaveData());
}

bool Game::loadGameFromSlot(int slot)
{
    SaveData data;
    if (!SaveManager::loadSlot(slot, data))
    {
        return false;
    }

    levelTree.reset_progress();
    const LevelEra eras[] = {LevelEra::Past, LevelEra::Present, LevelEra::Future};
    const int levelsPerEra = levelTree.get_levels_per_era();

    for (std::size_t i = 0; i < data.completedNodes.size(); ++i)
    {
        const std::string& token = data.completedNodes[i];
        if (token == "final_boss")
        {
            levelTree.set_node_completed(
                LevelInfo::Type::FinalBoss, LevelEra::None, 0, true);
            continue;
        }

        for (LevelEra era : eras)
        {
            const std::string prefix = eraToKey(era);
            if (token == prefix + "_miniboss")
            {
                levelTree.set_node_completed(
                    LevelInfo::Type::MiniBoss, era, 0, true);
                break;
            }

            for (int number = 1; number <= levelsPerEra; ++number)
            {
                if (token == prefix + "_level_" + std::to_string(number))
                {
                    levelTree.set_node_completed(
                        LevelInfo::Type::Level, era, number, true);
                    break;
                }
            }
        }
    }

    accumulatedCoins = data.accumulatedCoins;
    pendingMedkitHealAmounts.clear();
    for (std::size_t index = 0;
         index < data.pendingMedkitHealAmounts.size();
         ++index)
    {
        pendingMedkitHealAmounts.push_back(
            data.pendingMedkitHealAmounts[index]);
    }
    shopUpgradeLevels = data.shopUpgradeLevels;
    weaponUpgradeLevels = data.weaponUpgradeLevels;
    ownedWeaponIds.clear();
    weaponInventoryOrder =
        data.weaponInventoryOrder ==
                static_cast<int>(WeaponInventoryOrder::Ammunition)
            ? WeaponInventoryOrder::Ammunition
            : WeaponInventoryOrder::Damage;

    if (data.hasOwnedWeaponData)
    {
        for (std::size_t index = 0; index < data.ownedWeaponIds.size(); ++index)
        {
            const std::string& weaponId = data.ownedWeaponIds[index];
            if (getShopUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) > 0 &&
                std::find(
                    ownedWeaponIds.begin(),
                    ownedWeaponIds.end(),
                    weaponId) == ownedWeaponIds.end())
            {
                ownedWeaponIds.push_back(weaponId);
            }
        }
    }
    else
    {
        const char* legacyWeaponIds[] = {
            ShopUpgradeIds::Pistol,
            ShopUpgradeIds::Rifle,
            ShopUpgradeIds::Shotgun,
            ShopUpgradeIds::MachineGun
        };
        for (const char* weaponId : legacyWeaponIds)
        {
            if (getShopUpgradeLevel(ShopUpgradeIds::Weapons, weaponId) > 0)
            {
                ownedWeaponIds.emplace_back(weaponId);
            }
        }
    }

    pendingTransition = [this]()
    {
        states.clear();
        levelTree.release_all_states();
        hasActiveEra = false;
        unlockAllLevels = false;
        cheatBuffer.clear();
        pushState(std::make_shared<LobbyState>(window.get(), this));
    };

    return true;
}