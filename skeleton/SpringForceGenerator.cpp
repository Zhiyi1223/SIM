#include "SpringForceGenerator.h"
#include <cmath>

SpringForceGenerator::SpringForceGenerator(float k, float restLength,Particle* first, Particle* second,float dampingRatio)
    : k(k), restingLength(restLength),firstParticle(first), secondParticle(second),dampingRatio(dampingRatio)
{
}

void SpringForceGenerator::updateForce(Particle* particle, float dt)
{
    PX_UNUSED(dt);
    applySpringForce(particle, false);
}

void SpringForceGenerator::applySpringForce(Particle* particle, bool elasticOnly)
{
    if (particle != firstParticle && particle != secondParticle)
        return;
    if (firstParticle == nullptr || secondParticle == nullptr)
        return;

    // Vector desde la primera particula hasta la segunda
    Vector3D relativePos =secondParticle->getPosition() - firstParticle->getPosition();

    float length = relativePos.magnitude();

    if (length > 0.0001f)
    {
        float deltaX = length - restingLength;

        //si es una goma elastica, solo actua cuando esta estirada
        if (elasticOnly && deltaX <= 0)
            return;

        //DIR del muelle
        Vector3D direction = relativePos * (1.0f / length);

        //VEL relativa entre las dos particulas
        Vector3D relativeVelocity =secondParticle->getVelocity() - firstParticle->getVelocity();
        float relativeSpeed = relativeVelocity.dot(direction);

        //Masa reducida de las dos particulas
        float reducedMass =(firstParticle->getMass() * secondParticle->getMass()) /(firstParticle->getMass() + secondParticle->getMass());

        //Amortiguamiento
        float b = 2.0f * dampingRatio *std::sqrt(reducedMass * k);

        // Fuerza elastica y amortiguamiento
        float forceMagnitude = k * deltaX + b * relativeSpeed;
        if (elasticOnly && forceMagnitude < 0)
        {
            forceMagnitude = 0;
        }
        Vector3D force = direction * forceMagnitude;

        //Aplicar fuerzas opuestas a cada particula
        if (particle == firstParticle)
        {
            particle->addForce(force);
        }
        else if (particle == secondParticle)
        {
            particle->addForce(force * -1.0f);
        }
    }
}

void SpringForceGenerator::setK(float newK)
{
    if (newK > 0)
        k = newK;
}

float SpringForceGenerator::getK() const
{
    return k;
}