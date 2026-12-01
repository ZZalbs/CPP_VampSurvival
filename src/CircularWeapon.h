#pragma once
#include "WeaponStrategy.h"
#include <array>

class CircularWeapon final : public WeaponStrategy {
public:
    int GetMaxLevel() const override { return static_cast<int>(Levels.size()); }

    float GetRadius() const { return Levels[GetLevel()-1]; }

    void Update(float dt, const Player& player, WeaponContext& context) override {
        flashRemaining_=std::max(0.0f,flashRemaining_-dt);
        remaining_=std::max(0.0f,remaining_-dt);
        if(remaining_>0) return;

        const Vector2 origin=player.GetPosition();
        const float radius=GetRadius();
        const auto& enemies=context.Enemies();
        bool hit=false;
        for(std::size_t i=0;i<enemies.Slots().size();++i) {
            const auto& slot=enemies.Slots()[i];
            if(!slot) continue;
            const auto& enemy=*slot;
            if(enemy.IsDead() || !Overlap(origin,radius,enemy.GetPosition(),enemy.GetRadius())) continue;
            context.ApplyWeaponDamage(i,20);
            hit=true;
        }
        if(hit) {
            remaining_=2.0f;
            flashOrigin_=origin;
            flashRadius_=radius;
            flashRemaining_=0.2f;
        }
    }

    void Draw() const override {
        if(flashRemaining_<=0) return;
        DrawCircleV(flashOrigin_,flashRadius_,Fade(SKYBLUE,0.22f));
        DrawCircleLinesV(flashOrigin_,flashRadius_,SKYBLUE);
    }
protected:
    void ResetState() override {
        remaining_=0;
        flashRemaining_=0;
        flashRadius_=0;
    }

private:
    inline static constexpr std::array<float,5> Levels{{80,95,110,130,155}};
    float flashRadius_=0;
    float remaining_=0;
    float flashRemaining_=0;
    Vector2 flashOrigin_{};
};
