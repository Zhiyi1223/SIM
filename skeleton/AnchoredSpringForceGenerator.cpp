#include "AnchoredSpringForceGenerator.h"
#include <cmath>

AnchoredSpringForceGenerator::AnchoredSpringForceGenerator(float k, float restLength, Vector3D anchor, float dampingRatio)
    : k(k), restingLength(restLength),anchor(anchor), dampingRatio(dampingRatio)
{
}

void AnchoredSpringForceGenerator::updateForce(Particle* particle, float dt)
{
    PX_UNUSED(dt);
    //Vector desde la particula hasta el anclaje
    Vector3D relativePos = anchor - particle->getPosition();

    //Longitud actual del muelle
    float length = relativePos.magnitude();

    if (length > 0.0001f)
    {
        //Diferencia respectola longitud natural
        float deltaX = length - restingLength;

        //fuerza elastica del muelle
        Vector3D force = relativePos.normalize() * deltaX * k;

        //coef de amortiguamiento critico
        float bc = 2.0f * std::sqrt(particle->getMass() * k);

        //amortiguamiento aplicado
        float b = bc * dampingRatio;

        // Fuerza total
        Vector3D forceToApply = force - particle->getVelocity() * b;

        particle->addForce(forceToApply);
    }
}

void AnchoredSpringForceGenerator::setK(float newK)
{
    if (newK > 0)
    {
        k = newK;
    }
}

float AnchoredSpringForceGenerator::getK() const
{
    return k;
}