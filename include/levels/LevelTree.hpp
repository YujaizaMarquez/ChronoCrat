#pragma once

#include "State.hpp"
#include <array>
#include <functional>
#include <memory>
#include <mtreenode.hpp>

enum class LevelEra
{
    None,
    Past,
    Present,
    Future
};

using LevelStateFactory =
    std::function<std::shared_ptr<State>(sf::RenderWindow*, Game*)>;

struct LevelInfo
{
    enum class Type
    {
        Lobby,
        Era,
        FinalBoss,
        MiniBoss,
        Level
    };

    Type type;
    LevelEra era;
    int number;
    bool completed = false;
    std::shared_ptr<State> state = nullptr;
    LevelStateFactory stateFactory = nullptr;

    bool has_state() const
    {
        return static_cast<bool>(stateFactory);
    }

    std::shared_ptr<State> create_state(
        sf::RenderWindow* window,
        Game* game)
    {
        if (!stateFactory)
        {
            return nullptr;
        }

        state = stateFactory(window, game);
        return state;
    }

    void release_state()
    {
        state.reset();
    }
};

class LevelTree
{
public:
    LevelTree(int levelsPerEra = 2, int presentLevels = 2);
    ~LevelTree();

    LevelTree(const LevelTree&) = delete;
    LevelTree& operator=(const LevelTree&) = delete;

    const Designar::MTreeNode<LevelInfo>* get_root() const;
    const Designar::MTreeNode<LevelInfo>* get_mini_boss(LevelEra era) const;
    const Designar::MTreeNode<LevelInfo>* get_next_level(LevelEra era) const;
    const Designar::MTreeNode<LevelInfo>* get_node(
        LevelInfo::Type type,
        LevelEra era,
        int number = 0) const;

    bool bind_state(
        LevelInfo::Type type,
        LevelEra era,
        int number,
        LevelStateFactory factory);
    std::shared_ptr<State> enter_node(
        LevelInfo::Type type,
        LevelEra era,
        int number,
        sf::RenderWindow* window,
        Game* game);
    void release_node_state(
        LevelInfo::Type type,
        LevelEra era,
        int number = 0);
    void release_all_states();

    bool complete_next_level(LevelEra era);
    bool can_fight_mini_boss(LevelEra era) const;
    bool complete_mini_boss(LevelEra era);
    bool is_era_completed(LevelEra era) const;
    bool can_fight_final_boss() const;
    bool complete_final_boss();

    int get_levels_per_era(LevelEra era) const;
    void reset_progress();
    bool is_node_completed(
        LevelInfo::Type type,
        LevelEra era,
        int number = 0) const;
    bool set_node_completed(
        LevelInfo::Type type,
        LevelEra era,
        int number,
        bool completed);

private:
    Designar::MTreeNode<LevelInfo>* root = nullptr;
    Designar::MTreeNode<LevelInfo>* finalBoss = nullptr;
    std::array<int, 3> levelCounts;

    Designar::MTreeNode<LevelInfo>* find_era(LevelEra era) const;
    Designar::MTreeNode<LevelInfo>* find_mini_boss(LevelEra era) const;
    Designar::MTreeNode<LevelInfo>* find_next_level(LevelEra era) const;
    Designar::MTreeNode<LevelInfo>* find_node(
        LevelInfo::Type type,
        LevelEra era,
        int number = 0) const;
};