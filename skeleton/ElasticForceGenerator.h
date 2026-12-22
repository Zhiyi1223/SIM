#pragma once
#include "SpringForceGenerator.h"
class ElasticForceGenerator :
    public SpringForceGenerator
{
public:
    ElasticForceGenerator(float k, float restLength,Particle* first, Particle* second,float dampingRatio = 0.1f);

    void updateForce(Particle* particle, float dt) override;
};

