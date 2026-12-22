#pragma once
#include "ForceGenerator.h"
class SpringForceGenerator :
    public ForceGenerator
{
public:
    SpringForceGenerator(float k, float restLength,Particle* first, Particle* second,float dampingRatio = 0.1f);

    void updateForce(Particle* particle, float dt) override;

    void setK(float newK);
    float getK() const;

protected:
    void applySpringForce(Particle* particle, bool elasticOnly);

    float k;
    float restingLength;
    Particle* firstParticle;
    Particle* secondParticle;
    float dampingRatio;
};

