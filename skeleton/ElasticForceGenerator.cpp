#include "ElasticForceGenerator.h"
ElasticForceGenerator::ElasticForceGenerator(float k, float restLength,Particle* first, Particle* second,float dampingRatio)
    : SpringForceGenerator(k, restLength,first, second, dampingRatio)
{
}

void ElasticForceGenerator::updateForce(Particle* particle, float dt)
{
    PX_UNUSED(dt);
    applySpringForce(particle, true);
}