#include "P4S.h"
#include <iostream>

using namespace physx;

P4S::P4S(std::string name): Scene(name),anchorPosition(0, 10, 0),spring(100.0f, 3.0f, anchorPosition, 0.1f),
anchorPose(PxTransform(anchorPosition)), temporalForce(Vector3D(40, 0, 0), 0.3f)
{
}

void P4S::init()
{
    //Gravedad aplicada a las particulas del sistema
    system.setAcceleration(Vector3D(0, -10, 0));

    system.setEulerExplicit(false);
    system.addForceGenerator(&spring);
    system.addForceGenerator(&temporalForce);

    //Crear el cubo que representa el anclaje
    PxShape* shape = CreateShape(PxBoxGeometry(0.35f, 0.35f, 0.35f));

    if (shape != nullptr)
    {
        anchorRenderItem = new RenderItem(shape,&anchorPose,Vector4(1.0f, 0.8f, 0.2f, 1.0f));
        shape->release();
    }

    //Crear la particula
    resetParticle();
}

void P4S::resetParticle()
{
    temporalForce.deactivate();
    //Eliminar la particula anterior
    system.clearParticles();

    Particle* p = new Particle(
        Vector3D(0, 6, 0),
        Vector3D(0, 0, 0),
        Vector3D(0, 0, 0),
        1.0f,100000.0f,0.6f,Vector4(0.2f, 0.8f, 1.0f, 1.0f)
    );

    p->setMass(1.0f);
    system.createParticle(p);
}

void P4S::update(double dt)
{
    float time = static_cast<float>(dt);
    system.update(time);
    temporalForce.updateTime(time);
}

void P4S::cleanup()
{
    system.clearParticles();

    system.removeForceGenerator(&spring);

    if (anchorRenderItem != nullptr)
    {
        anchorRenderItem->release();
        anchorRenderItem = nullptr;
    }

    system.removeForceGenerator(&temporalForce);
    temporalForce.deactivate();
}

void P4S::keyPress(unsigned char key,
    const physx::PxTransform& camera)
{
    PX_UNUSED(camera);

    switch (key)
    {
    case 'M':
        spring.setK(spring.getK() + 50.0f);

        std::cout << "K: "<< spring.getK() << std::endl;
        break;

    case 'N':
        spring.setK(spring.getK() - 50.0f);

        std::cout << "K: "<< spring.getK() << std::endl;
        break;

    case 'U':
        system.setEulerExplicit(true);
        resetParticle();

        std::cout << "Euler explicito" << std::endl;
        break;

    case 'I':
        system.setEulerExplicit(false);
        resetParticle();

        std::cout << "Euler semiimplicito" << std::endl;
        break;

    case 'R':
        resetParticle();

        std::cout << "Particula reiniciada" << std::endl;
        break;

    case 'T':
        temporalForce.activate();

        std::cout << "Fuerza temporal activada" << std::endl;
        break;
    }
}