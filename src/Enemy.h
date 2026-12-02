#pragma once
#include "Player.h"

enum class DamageResult { Ignored, Hit, Killed };
enum class EnemyType { Normal, Bomber };
enum class BomberState { Moving, Preparing, Exploded, Dead };

struct BomberConfig {
    static constexpr float TriggerRadius=60.0f;
    static constexpr float ExplosionRadius=100.0f;
    static constexpr float PrepareDuration=1.2f;
    static constexpr int Damage=30;
};

struct ExplosionRequest {
    Vector2 position;
    float radius;
    int damage;
};

class Enemy {
public:
    explicit Enemy(Vector2 position,EnemyType type=EnemyType::Normal)
        : previous_(position),position_(position),type_(type) {}

    void Update(Vector2 target,float dt) {
        previous_=position_;
        if(IsDead() || dt<=0) return;
        if(state_==BomberState::Preparing) {
            prepareRemaining_=std::max(0.0f,prepareRemaining_-dt);
            return;
        }
        if(TryStartPreparing(target)) return;
        const Vector2 delta=Sub(target,position_);
        const float distance=std::sqrt(LengthSquared(delta));
        if(distance>0) position_=Add(position_,Scale(delta,std::min(70*dt,distance)/distance));
        TryStartPreparing(target);
    }

    DamageResult ApplyDamage(int damage) {
        if(IsDead() || damage<=0) return DamageResult::Ignored;
        hp_=std::max(0,hp_-damage);
        if(hp_==0) state_=BomberState::Dead;
        return IsDead() ? DamageResult::Killed : DamageResult::Hit;
    }

    void DebugKill() {
        hp_=0;
        state_=BomberState::Dead;
    }

    // Resolve after weapon damage, so a last-moment kill cancels the explosion.
    std::optional<ExplosionRequest> ConsumeExplosion() {
        if(IsDead() || state_!=BomberState::Preparing || prepareRemaining_>0) return std::nullopt;
        state_=BomberState::Exploded;
        return ExplosionRequest{position_,BomberConfig::ExplosionRadius,BomberConfig::Damage};
    }

    bool IsDead() const { return state_==BomberState::Dead || state_==BomberState::Exploded; }
    Vector2 GetPosition() const { return position_; }
    Vector2 GetPreviousPosition() const { return previous_; }
    float GetRadius() const { return 12; }
    int GetContactDamage() const { return type_==EnemyType::Normal && !IsDead() ? 10 : 0; }
    EnemyType GetType() const { return type_; }
    BomberState GetState() const { return state_; }

    void DrawWarning() const {
        if(state_!=BomberState::Preparing) return;
        DrawCircleV(position_,BomberConfig::ExplosionRadius,Fade(RED,0.18f));
        DrawCircleLinesV(position_,BomberConfig::ExplosionRadius,RED);
    }

    void Draw() const {
        if(IsDead()) return;
        Color color=type_==EnemyType::Bomber ? ORANGE : RED;
        if(state_==BomberState::Preparing) {
            const float elapsed=BomberConfig::PrepareDuration-prepareRemaining_;
            // Continuous phase with an increasing blink frequency.
            const float phase=3.0f*elapsed+4.0f*elapsed*elapsed;
            if(std::fmod(phase,1.0f)<0.5f) color=WHITE;
        }
        DrawCircleV(position_,GetRadius(),color);
    }

private:
    bool TryStartPreparing(Vector2 target) {
        if(type_!=EnemyType::Bomber || state_!=BomberState::Moving) return false;
        if(!Overlap(position_,BomberConfig::TriggerRadius,target,0)) return false;
        state_=BomberState::Preparing;
        prepareRemaining_=BomberConfig::PrepareDuration;
        return true;
    }

    Vector2 previous_,position_;
    EnemyType type_;
    BomberState state_=BomberState::Moving;
    float prepareRemaining_=0;
    int hp_=60;
};
