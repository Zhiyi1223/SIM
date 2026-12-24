#include "BuoyancyGenerator.h"

BuoyancyGenerator::BuoyancyGenerator(float surfaceHeight, float liquidDensity, float k1): surfaceHeight(surfaceHeight),
    liquidDensity(liquidDensity), k1(k1)
{
}

void BuoyancyGenerator::updateForce(
    Particle* particle, float dt)
{
    PX_UNUSED(dt);

    // Altura del centro del objeto
    float h = particle->getPosition().y;

    // Altura de la superficie del agua
    float h0 = surfaceHeight;

    // Altura y volumen total del cubo
    float height = particle->getHeight();
    float volume = particle->getVolume();

    float immersed;

    // Caso 1: completamente fuera del agua
    if (h - h0 > height * 0.5f)
    {
        immersed = 0.0f;
    }

    // Caso 2: completamente sumergido
    else if (h0 - h > height * 0.5f)
    {
        immersed = 1.0f;
    }

    // Caso 3: parcialmente sumergido
    else
    {
        immersed = (h0 - h) / height + 0.5f;
    }

    // Volumen de agua desalojada
    float immersedVolume = volume * immersed;

    // Empuje vertical hacia arriba
    float buoyancy =liquidDensity * gravity * immersedVolume;

    Vector3D buoyancyForce(0, buoyancy, 0);

    // Rozamiento del liquido
    Vector3D dragForce =particle->getVelocity() * (-k1 * immersed);

    // Aplicar empuje y rozamiento
    particle->addForce(buoyancyForce + dragForce);
}

void BuoyancyGenerator::setLiquidDensity(float density)
{
    if (density > 0)
    {
        liquidDensity = density;
    }
}

float BuoyancyGenerator::getLiquidDensity() const
{
    return liquidDensity;
}

void BuoyancyGenerator::setDrag(float newK1)
{
    if (newK1 >= 0)
    {
        k1 = newK1;
    }
}