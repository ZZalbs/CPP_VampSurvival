#pragma once
#include "Projectile.h"
#include "Enemy.h"
#include <cstddef>
#include "ObjectPool.h"

class WeaponContext {
public:
    virtual ~WeaponContext() = default;
    virtual const ObjectPool<Enemy,300>& Enemies() const = 0;
    virtual bool TrySpawnProjectile(const ShotRequest& shot) = 0;
    virtual void ApplyWeaponDamage(std::size_t index, int damage) = 0;
};

enum class WeaponType { Straight, Circular };

class WeaponStrategy {
public:
    virtual ~WeaponStrategy() = default;
    virtual void Draw() const {    }
    int GetLevel() const { return level_; }

    bool TryLevelUp() {
        if (level_ >= GetMaxLevel()) return false;
        ++level_;
        return true;
    }

    void Reset() {
        level_ = 1;
        ResetState();
    }

    virtual int GetMaxLevel() const = 0;

    virtual void Update(
        float dt,
        const Player& player,
        WeaponContext& context
    ) = 0;

protected:
    virtual void ResetState() = 0;

private:
    int level_ = 1;
};
