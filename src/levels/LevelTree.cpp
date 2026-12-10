#include "levels/LevelTree.hpp"
#include <memory>
#include <stdexcept>
#include <utility>

LevelTree::LevelTree(int levelsPerEra, int presentLevels)
    : levelCounts{{levelsPerEra, presentLevels, levelsPerEra}}
{
    for (const int count : levelCounts)
    {
        if (count < 2)
        {
            throw std::invalid_argument("Cada epoca necesita al menos dos niveles");
        }
    }

    auto destroyTree = [](Designar::MTreeNode<LevelInfo>* node)
    {
        Designar::MTreeNode<LevelInfo>::destroy_tree(node);
    };
    std::unique_ptr<Designar::MTreeNode<LevelInfo>, decltype(destroyTree)> tree(
        new Designar::MTreeNode<LevelInfo>(LevelInfo{
            LevelInfo::Type::Lobby,
            LevelEra::None,
            0
        }),
        destroyTree);
    std::unique_ptr<Designar::MTreeNode<LevelInfo>, decltype(destroyTree)> boss(
        new Designar::MTreeNode<LevelInfo>(LevelInfo{
            LevelInfo::Type::FinalBoss,
            LevelEra::None,
            0
        }),
        destroyTree);

    const LevelEra eras[] = {LevelEra::Past, LevelEra::Present, LevelEra::Future};
    for (std::size_t eraIndex = 0; eraIndex < 3; ++eraIndex)
    {
        const LevelEra era = eras[eraIndex];
        Designar::MTreeNode<LevelInfo>* eraNode =
            new Designar::MTreeNode<LevelInfo>(LevelInfo{
                LevelInfo::Type::Era,
                era,
                0
            });
        tree->append_child(eraNode);

        Designar::MTreeNode<LevelInfo>* parent = eraNode;
        for (int number = 1; number <= levelCounts[eraIndex]; ++number)
        {
            Designar::MTreeNode<LevelInfo>* level =
                new Designar::MTreeNode<LevelInfo>(LevelInfo{
                LevelInfo::Type::Level,
                era,
                number
            });
            parent->append_child(level);
            parent = level;
        }

        parent->append_child(new Designar::MTreeNode<LevelInfo>(LevelInfo{
            LevelInfo::Type::MiniBoss,
            era,
            0
        }));
    }

    root = tree.release();
    finalBoss = boss.release();
}

LevelTree::~LevelTree()
{
    Designar::MTreeNode<LevelInfo>::destroy_tree(root);
    Designar::MTreeNode<LevelInfo>::destroy_tree(finalBoss);
}

const Designar::MTreeNode<LevelInfo>* LevelTree::get_root() const
{
    return root;
}

Designar::MTreeNode<LevelInfo>* LevelTree::find_era(LevelEra era) const
{
    if (root == nullptr)
    {
        return nullptr;
    }

    for (Designar::MTreeNode<LevelInfo>* node = root->get_first_child();
         node != nullptr; node = node->get_right_sibling())
    {
        if (node->get_key().type == LevelInfo::Type::Era &&
            node->get_key().era == era)
        {
            return node;
        }
    }

    return nullptr;
}

Designar::MTreeNode<LevelInfo>* LevelTree::find_mini_boss(LevelEra era) const
{
    Designar::MTreeNode<LevelInfo>* eraNode = find_era(era);
    if (eraNode == nullptr)
    {
        return nullptr;
    }

    Designar::MTreeNode<LevelInfo>* node = eraNode;
    while (node->get_first_child() != nullptr)
    {
        node = node->get_first_child();
        if (node->get_key().type == LevelInfo::Type::MiniBoss)
        {
            return node;
        }
    }
    return nullptr;
}

const Designar::MTreeNode<LevelInfo>* LevelTree::get_mini_boss(LevelEra era) const
{
    return find_mini_boss(era);
}

Designar::MTreeNode<LevelInfo>* LevelTree::find_next_level(LevelEra era) const
{
    if (find_era(era) == nullptr)
    {
        return nullptr;
    }

    const int levelCount = get_levels_per_era(era);
    for (int number = 1; number <= levelCount; ++number)
    {
        Designar::MTreeNode<LevelInfo>* node =
            find_node(LevelInfo::Type::Level, era, number);
        if (node != nullptr && !node->get_key().completed)
        {
            return node;
        }
    }

    return nullptr;
}

const Designar::MTreeNode<LevelInfo>* LevelTree::get_next_level(LevelEra era) const
{
    return find_next_level(era);
}

Designar::MTreeNode<LevelInfo>* LevelTree::find_node(
    LevelInfo::Type type,
    LevelEra era,
    int number) const
{
    if (type == LevelInfo::Type::FinalBoss)
    {
        return finalBoss;
    }
    if (type == LevelInfo::Type::Lobby)
    {
        return root;
    }

    if (type == LevelInfo::Type::MiniBoss)
    {
        return find_mini_boss(era);
    }

    Designar::MTreeNode<LevelInfo>* eraNode = find_era(era);
    if (type == LevelInfo::Type::Era || eraNode == nullptr)
    {
        return eraNode;
    }

    const auto findLevel = [number](
        Designar::MTreeNode<LevelInfo>* parent,
        const auto& self) -> Designar::MTreeNode<LevelInfo>*
    {
        for (Designar::MTreeNode<LevelInfo>* node = parent->get_first_child();
             node != nullptr; node = node->get_right_sibling())
        {
            if (node->get_key().type == LevelInfo::Type::Level &&
                node->get_key().number == number)
            {
                return node;
            }

            if (Designar::MTreeNode<LevelInfo>* found = self(node, self))
            {
                return found;
            }
        }
        return nullptr;
    };

    return findLevel(eraNode, findLevel);
}

const Designar::MTreeNode<LevelInfo>* LevelTree::get_node(
    LevelInfo::Type type,
    LevelEra era,
    int number) const
{
    return find_node(type, era, number);
}

bool LevelTree::bind_state(
    LevelInfo::Type type,
    LevelEra era,
    int number,
    LevelStateFactory factory)
{
    Designar::MTreeNode<LevelInfo>* node = find_node(type, era, number);
    if (node == nullptr)
    {
        return false;
    }

    node->get_key().stateFactory = std::move(factory);
    return true;
}

std::shared_ptr<State> LevelTree::enter_node(
    LevelInfo::Type type,
    LevelEra era,
    int number,
    sf::RenderWindow* window,
    Game* game)
{
    Designar::MTreeNode<LevelInfo>* node = find_node(type, era, number);
    if (node == nullptr)
    {
        return nullptr;
    }

    return node->get_key().create_state(window, game);
}

void LevelTree::release_node_state(
    LevelInfo::Type type,
    LevelEra era,
    int number)
{
    Designar::MTreeNode<LevelInfo>* node = find_node(type, era, number);
    if (node != nullptr)
    {
        node->get_key().release_state();
    }
}

void LevelTree::release_all_states()
{
    if (root == nullptr)
    {
        return;
    }

    const auto releaseSubtree = [](Designar::MTreeNode<LevelInfo>* node, const auto& self) -> void
    {
        node->get_key().release_state();
        for (Designar::MTreeNode<LevelInfo>* child = node->get_first_child();
             child != nullptr; child = child->get_right_sibling())
        {
            self(child, self);
        }
    };
    releaseSubtree(root, releaseSubtree);
    if (finalBoss != nullptr)
    {
        finalBoss->get_key().release_state();
    }
}

bool LevelTree::complete_next_level(LevelEra era)
{
    Designar::MTreeNode<LevelInfo>* level = find_next_level(era);
    if (level == nullptr)
    {
        return false;
    }

    level->get_key().completed = true;
    return true;
}

bool LevelTree::can_fight_mini_boss(LevelEra era) const
{
    const Designar::MTreeNode<LevelInfo>* miniBoss = find_mini_boss(era);
    if (miniBoss == nullptr || miniBoss->get_key().completed)
    {
        return false;
    }

    const int levelCount = get_levels_per_era(era);
    for (int number = 1; number <= levelCount; ++number)
    {
        const Designar::MTreeNode<LevelInfo>* level =
            find_node(LevelInfo::Type::Level, era, number);
        if (level == nullptr || !level->get_key().completed)
        {
            return false;
        }
    }

    return true;
}

bool LevelTree::complete_mini_boss(LevelEra era)
{
    if (!can_fight_mini_boss(era))
    {
        return false;
    }

    find_mini_boss(era)->get_key().completed = true;
    return true;
}

bool LevelTree::is_era_completed(LevelEra era) const
{
    const Designar::MTreeNode<LevelInfo>* miniBoss = find_mini_boss(era);
    return miniBoss != nullptr && miniBoss->get_key().completed;
}

bool LevelTree::can_fight_final_boss() const
{
    if (finalBoss == nullptr || finalBoss->get_key().completed)
    {
        return false;
    }

    for (Designar::MTreeNode<LevelInfo>* eraNode = root->get_first_child();
         eraNode != nullptr; eraNode = eraNode->get_right_sibling())
    {
        const Designar::MTreeNode<LevelInfo>* miniBoss =
            find_mini_boss(eraNode->get_key().era);
        if (miniBoss == nullptr || !miniBoss->get_key().completed)
        {
            return false;
        }
    }

    return true;
}

bool LevelTree::complete_final_boss()
{
    if (!can_fight_final_boss())
    {
        return false;
    }

    finalBoss->get_key().completed = true;
    return true;
}

int LevelTree::get_levels_per_era(LevelEra era) const
{
    switch (era)
    {
        case LevelEra::Past: return levelCounts[0];
        case LevelEra::Present: return levelCounts[1];
        case LevelEra::Future: return levelCounts[2];
        case LevelEra::None: return 0;
    }

    return 0;
}

void LevelTree::reset_progress()
{
    if (root != nullptr)
    {
        const auto resetSubtree =
            [](Designar::MTreeNode<LevelInfo>* node, const auto& self) -> void
        {
            node->get_key().completed = false;
            for (Designar::MTreeNode<LevelInfo>* child = node->get_first_child();
                 child != nullptr;
                 child = child->get_right_sibling())
            {
                self(child, self);
            }
        };
        resetSubtree(root, resetSubtree);
    }

    if (finalBoss != nullptr)
    {
        finalBoss->get_key().completed = false;
    }
}

bool LevelTree::is_node_completed(
    LevelInfo::Type type,
    LevelEra era,
    int number) const
{
    const Designar::MTreeNode<LevelInfo>* node = find_node(type, era, number);
    return node != nullptr && node->get_key().completed;
}

bool LevelTree::set_node_completed(
    LevelInfo::Type type,
    LevelEra era,
    int number,
    bool completed)
{
    Designar::MTreeNode<LevelInfo>* node = find_node(type, era, number);
    if (node == nullptr)
    {
        return false;
    }

    node->get_key().completed = completed;
    return true;
}