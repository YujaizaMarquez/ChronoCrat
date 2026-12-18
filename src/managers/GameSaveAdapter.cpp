#include "include/managers/GameSaveAdapter.hpp"

#include <string>

namespace
{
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

SaveData GameSaveAdapter::build(
    const LevelTree& levelTree,
    const shop::ShopSystem& shopSystem,
    const std::array<bool, 3>& gemFragments,
    LevelEra lastPlayedEra,
    int lastPlayedLevelNumber)
{
    SaveData data;
    data.currentEra = eraToDisplayName(lastPlayedEra);
    data.levelId = lastPlayedLevelNumber;
    data.gemFragments = gemFragments;
    data.hasGemFragmentData = true;
    shopSystem.writeSaveData(data);

    const LevelEra eras[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    const int levelsPerEra = levelTree.get_levels_per_era();
    for (LevelEra era : eras)
    {
        const std::string prefix = eraToKey(era);
        for (int number = 1; number <= levelsPerEra; ++number)
        {
            if (levelTree.is_node_completed(
                    LevelInfo::Type::Level,
                    era,
                    number))
            {
                data.completedNodes.append(
                    prefix + "_level_" + std::to_string(number));
            }
        }
        if (levelTree.is_node_completed(
                LevelInfo::Type::MiniBoss,
                era,
                0))
        {
            data.completedNodes.append(prefix + "_miniboss");
        }
    }

    if (levelTree.is_node_completed(
            LevelInfo::Type::FinalBoss,
            LevelEra::None,
            0))
    {
        data.completedNodes.append("final_boss");
    }

    return data;
}

std::array<bool, 3> GameSaveAdapter::restore(
    const SaveData& data,
    LevelTree& levelTree,
    shop::ShopSystem& shopSystem)
{
    levelTree.reset_progress();
    const LevelEra eras[] = {
        LevelEra::Past,
        LevelEra::Present,
        LevelEra::Future
    };
    const int levelsPerEra = levelTree.get_levels_per_era();

    for (std::size_t index = 0; index < data.completedNodes.size(); ++index)
    {
        const std::string& token = data.completedNodes[index];
        if (token == "final_boss")
        {
            levelTree.set_node_completed(
                LevelInfo::Type::FinalBoss,
                LevelEra::None,
                0,
                true);
            continue;
        }

        for (LevelEra era : eras)
        {
            const std::string prefix = eraToKey(era);
            if (token == prefix + "_miniboss")
            {
                levelTree.set_node_completed(
                    LevelInfo::Type::MiniBoss,
                    era,
                    0,
                    true);
                break;
            }

            for (int number = 1; number <= levelsPerEra; ++number)
            {
                if (token == prefix + "_level_" + std::to_string(number))
                {
                    levelTree.set_node_completed(
                        LevelInfo::Type::Level,
                        era,
                        number,
                        true);
                    break;
                }
            }
        }
    }

    shopSystem.readSaveData(data);
    if (data.hasGemFragmentData)
    {
        return data.gemFragments;
    }

    return {
        levelTree.is_node_completed(
            LevelInfo::Type::MiniBoss,
            LevelEra::Past,
            0),
        levelTree.is_node_completed(
            LevelInfo::Type::MiniBoss,
            LevelEra::Present,
            0),
        levelTree.is_node_completed(
            LevelInfo::Type::MiniBoss,
            LevelEra::Future,
            0)
    };
}
