#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/enemies/era1/Caveman.hpp"
#include "include/enemies/era1/Dinosaur.hpp"
#include "include/enemies/era2/Serpent.hpp"
#include "include/enemies/era2/Scientist.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include "include/enemies/era3/Robot.hpp"
#include "include/enemies/era3/Infected.hpp"
#include "include/enemies/era3/Chavezneitor.hpp"
#include "include/enemies/era1/Knight.hpp"
#include "include/enemies/shared/FinalBoss.hpp"
#include <stdexcept>
#include <utility>

EnemyFactory::EnemyFactory()
{
    registerEnemyType("soldier", [] {
        return std::make_unique<Soldier>();
    });

    registerEnemyType("cientifico1", [] {
        return std::make_unique<Scientist>();
    });

    registerEnemyType("serpiente_murcielago", [] {
        return std::make_unique<Serpent>();
    });

    registerEnemyType("robot", [] {
        return std::make_unique<Robot>();
    });
    registerEnemyType("mordedor", [] {
        return std::make_unique<Infected>(Infected::Variant::Biter);
    });

    registerEnemyType("machetero", [] {
        return std::make_unique<Infected>(Infected::Variant::Machete);
    });

    registerEnemyType("caveman_melee", [] {
        return std::make_unique<Caveman>(Caveman::Variant::Melee);
    });

    registerEnemyType("caveman_spear", [] {
        return std::make_unique<Caveman>(Caveman::Variant::Spear);
    });

    registerEnemyType("dinosaur", [] {
        return std::make_unique<Dinosaur>();
    });

    registerEnemyType("knight", [] {
        return std::make_unique<Knight>(
            loadKnightData(GameConfig::PastLevel3::KnightDataPath));
    });

    registerEnemyType("future_soldier", [] {
        auto soldier = std::make_unique<Soldier>(GameConfig::FutureSoldier::DataPath);
        soldier->setMaxHp(GameConfig::FutureSoldier::MaxHealth);
        soldier->setHp(GameConfig::FutureSoldier::MaxHealth);
        soldier->setRangedCombatStats(
            GameConfig::FutureSoldier::ShotCooldown,
            GameConfig::FutureSoldier::ProjectileDamage);
        return soldier;
    });

    registerEnemyType("chavezneitor", [] {
        return std::make_unique<Chavezneitor>();
    });

    registerEnemyType("final_boss", [] {
    return std::make_unique<FinalBoss>();
    });

}

void EnemyFactory::registerEnemyType(const std::string& type, Creator creator)
{
    if (type.empty() || !creator)
    {
        throw std::invalid_argument("El tipo y el creador del enemigo son obligatorios");
    }

    for (std::size_t index = 0; index < creators.size(); ++index)
    {
        if (creators[index].type == type)
        {
            throw std::logic_error("El tipo de enemigo ya está registrado: " + type);
        }
    }

    creators.append({type, std::move(creator)});
}

Designar::DynArray<std::unique_ptr<Enemy>> EnemyFactory::createEnemies(
    const std::string& type,
    std::size_t count) const
{
    const Creator* creator = nullptr;
    for (std::size_t index = 0; index < creators.size(); ++index)
    {
        if (creators[index].type == type)
        {
            creator = &creators[index].creator;
            break;
        }
    }

    if (creator == nullptr)
    {
        throw std::invalid_argument("Tipo de enemigo no registrado: " + type);
    }

    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    enemies.reserve(count);
    for (std::size_t index = 0; index < count; ++index)
    {
        std::unique_ptr<Enemy> enemy = (*creator)();
        if (!enemy)
        {
            throw std::logic_error("El creador devolvió un enemigo nulo: " + type);
        }
        enemies.append(std::move(enemy));
    }

    return enemies;
}
