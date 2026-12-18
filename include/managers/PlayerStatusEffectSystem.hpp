#pragma once

class Player;

class PlayerStatusEffectSystem
{
public:
    void applyBleed();
    void clearBleed();
    void update(Player& player, float deltaTime);
    bool isBleeding() const;
    float getBleedRemainingFraction() const;
    bool didBleedDamageThisUpdate() const;

private:
    float bleedRemainingTimer = 0.f;
    float bleedTickTimer = 0.f;
    bool bleedDamageThisUpdate = false;
};
