#pragma once

#include "include/enemies/shared/Enemy.hpp"

class Serpent final : public Enemy
{
public:
    Serpent();

private:
    bool deathAnimationLoaded = false;
    void startDeathAnimation();

protected:
    void buildBehaviorTree() override;
    void updateChase(float deltaTime, const Player& player) override;
    void updateAttack(float deltaTime, Player& player) override;
};
