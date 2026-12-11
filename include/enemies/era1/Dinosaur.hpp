#pragma once

#include "include/enemies/shared/Enemy.hpp"

class Dinosaur final : public Enemy
{
public:
    Dinosaur();

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;

private:
    int observedHealth = 0;
    float retreatTimer = 0.f;

    NodeStatus stepBite(float deltaTime, Player& player);
    NodeStatus stepChase(float deltaTime, const Player& player);
    NodeStatus stepRetreat(float deltaTime, const Player& player);
};
