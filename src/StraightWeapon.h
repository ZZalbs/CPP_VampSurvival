#pragma once
#include "WeaponStrategy.h"
#include <array>
#include <limits>

class StraightWeapon final : public WeaponStrategy {
public:
    int GetMaxLevel() const override { return static_cast<int>(Levels.size()); }

    int GetProjectileCount() const { return Levels[GetLevel()-1]; }

    void Update(float dt, const Player& player, WeaponContext& context) override {
        remaining_=std::max(0.0f,remaining_-dt);
        if(remaining_>0) return;

        const Vector2 origin=player.GetPosition();
        const Enemy* target=nullptr;
        float closest=std::numeric_limits<float>::max();
        for(const auto& slot:context.Enemies().Slots()) {
            if(!slot) continue;
            const auto& enemy=*slot;
            if(enemy.IsDead()) continue;
            const float distance=LengthSquared(Sub(enemy.GetPosition(),origin));
            if(distance<closest) {
                closest=distance;
                target=&enemy;
            }
        }
        if(!target) return;

        const Vector2 direction=Direction(Sub(target->GetPosition(),origin),player.GetFacing());
        const int count=GetProjectileCount();
        bool fired=false;
        for(int i=0; i<count; ++i) {
            const float angle=(static_cast<float>(i)-0.5f*(count-1))*AngleStep;
            const float cosine=std::cos(angle);
            const float sine=std::sin(angle);
            const Vector2 velocity=Scale({direction.x*cosine-direction.y*sine,
                                          direction.x*sine+direction.y*cosine},500.0f);
            if(!context.TrySpawnProjectile({origin,velocity})) break;
            fired=true;
        }
        if(fired) remaining_=0.6f;
    }
protected:
    void ResetState() override {
        remaining_=0;
    }

private:
    inline static constexpr std::array<int,5> Levels{{1,2,3,4,5}};
    static constexpr float AngleStep=0.20943951f; // 각도 12도를 라디안 변환한 값
    float remaining_=0;
};
