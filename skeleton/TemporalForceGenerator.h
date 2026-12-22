#pragma once
#include "ForceGenerator.h"
class TemporalForceGenerator :
    public ForceGenerator
{
public:
    TemporalForceGenerator(Vector3D force, float duration);

    void updateForce(Particle* particle, float dt) override;

    void activate();
    void updateTime(float dt);
    void deactivate();

private:
    Vector3D force;
    float duration;
    float remainingTime;
};

