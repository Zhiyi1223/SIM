#include "TemporalForceGenerator.h"
TemporalForceGenerator::TemporalForceGenerator(Vector3D force, float duration): force(force), duration(duration), remainingTime(0)
{
}

void TemporalForceGenerator::updateForce(
    Particle* particle, float dt)
{
    if (remainingTime > 0 && dt > 0)
    {
        // Ajustar la fuerza si queda menos de un paso temporal
        float activeTime = remainingTime;

        if (activeTime > dt)
        {
            activeTime = dt;
        }

        particle->addForce(force * (activeTime / dt));
    }
}

void TemporalForceGenerator::activate()
{
    remainingTime = duration;
}

void TemporalForceGenerator::updateTime(float dt)
{
    if (remainingTime > 0)
    {
        remainingTime -= dt;

        if (remainingTime < 0)
        {
            remainingTime = 0;
        }
    }
}

void TemporalForceGenerator::deactivate()
{
    remainingTime = 0;
}