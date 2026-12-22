#pragma once
#include "ForceGenerator.h"
class AnchoredSpringForceGenerator :
    public ForceGenerator
{
public:
    AnchoredSpringForceGenerator(float k, float restLength,Vector3D anchor, float dampingRatio = 0.1f);

    void updateForce(Particle* particle, float dt) override;

    void setK(float newK);
    float getK() const;

private:
    float k;
    float restingLength;
    Vector3D anchor;
    float dampingRatio;
};

