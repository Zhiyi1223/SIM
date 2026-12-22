#include "P4S.h"
#include <iostream>

using namespace physx;

P4S::P4S(std::string name): Scene(name),
    anchorPosition(0, 10, 0), spring(100.0f, 3.0f, anchorPosition, 0.1f),anchorPose(PxTransform(anchorPosition)),
    temporalForce(Vector3D(40, 0, 0), 0.3f),wind(Vector3D(10, 0, 0),Vector3D(-50, -100, -50),Vector3D(100, 150, 100),1.0f,0.0f)
{
}

void P4S::init()
{
    springK = 100.0f;
    slinkySpacing = 1.5f;

    // Integrador por defecto
    system.setEulerExplicit(false);

    // Evitar eliminar particulas conectadas mediante muelles
    system.setAutoRemoveParticles(false);

    // Empezar por la Actividad 1
    changeDemo(ANCHORED);
}

void P4S::createAnchoredSpringDemo()
{
    // Crear el cubo del anclaje
    PxShape* shape = CreateShape(PxBoxGeometry(0.35f, 0.35f, 0.35f));

    if (shape != nullptr)
    {
        anchorRenderItem = new RenderItem(shape,&anchorPose,Vector4(1.0f, 0.8f, 0.2f, 1.0f));
        shape->release();
    }

    Particle* p = new Particle(Vector3D(0, 6, 0),Vector3D(0, 0, 0),Vector3D(0, 0, 0),1.0f,100000.0f,0.6f,Vector4(0.2f, 0.8f, 1.0f, 1.0f));
    p->setMass(1.0f);
    system.createParticle(p);

    // Registrar el muelle anclado
    spring.setK(springK);
    system.addForceGenerator(&spring);
}

void P4S::createSpringDemo(bool elastic)
{
    Particle* p1 = new Particle(Vector3D(-3, 7, 0),Vector3D(0, 0, 0),Vector3D(0, 0, 0),1.0f,100000.0f,0.7f,Vector4(1.0f, 0.2f, 0.2f, 1.0f));
    p1->setMass(1.0f);

    Particle* p2 = new Particle(Vector3D(3, 7, 0),Vector3D(0, 0, 0),Vector3D(0, 0, 0),1.0f,100000.0f,0.7f,Vector4(0.2f, 1.0f, 0.3f, 1.0f));
    p2->setMass(1.0f);

    system.createParticle(p1);
    system.createParticle(p2);

    SpringForceGenerator* generator = nullptr;

    if (elastic)
    {
        generator = new ElasticForceGenerator(springK, 4.0f, p1, p2, 0.1f);
    }
    else
    {
        generator = new SpringForceGenerator(springK, 4.0f, p1, p2, 0.1f);
    }

    springs.push_back(generator);
    system.addForceGenerator(generator);
}

void P4S::createSlinkyDemo()
{
    std::vector<Particle*> slinkyParticles;
    int numParticles = 6;

    //seis particulas en vertical
    for (int i = 0; i < numParticles; i++)
    {
        Particle* p = new Particle(Vector3D(0, 15.0f - i * slinkySpacing, 0),Vector3D(0, 0, 0),Vector3D(0, 0, 0),1.0f,100000.0f,0.4f,Vector4(0.2f, 0.5f, 1.0f, 1.0f));
        p->setMass(1.0f);
        system.createParticle(p);
        slinkyParticles.push_back(p);
    }

    //conectar cada particula
    for (int i = 0; i < numParticles - 1; i++)
    {
        SpringForceGenerator* generator =new SpringForceGenerator(springK,1.0f,slinkyParticles[i],slinkyParticles[i + 1],0.1f);

        springs.push_back(generator);
        system.addForceGenerator(generator);
    }
}

void P4S::update(double dt)
{
    float time = static_cast<float>(dt);
    system.update(time);
    temporalForce.updateTime(time);
}

void P4S::cleanup()
{
    clearDemo();
    system.setAutoRemoveParticles(true);
}

void P4S::clearDemo()
{
    system.removeForceGenerator(&spring);
    system.removeForceGenerator(&wind);
    system.removeForceGenerator(&temporalForce);

    temporalForce.deactivate();

    for (SpringForceGenerator* generator : springs)
    {
        system.removeForceGenerator(generator);

        delete generator;
    }

    springs.clear();
    system.clearParticles();
    if (anchorRenderItem != nullptr)
    {
        anchorRenderItem->release();
        anchorRenderItem = nullptr;
    }
}

void P4S::changeDemo(DemoType demo)
{
    currentDemo = demo;
    enableWind = false;

    //gravedad inicial segun la demostracion
    enableGravity = (demo == ANCHORED || demo == SLINKY);

    resetDemo();
    switch (currentDemo)
    {
    case ANCHORED:
        std::cout << "Demo: Muelle anclado\n";
        break;

    case SPRING:
        std::cout << "Demo: Dos particulas con muelle\n";
        break;

    case ELASTIC:
        std::cout << "Demo: Goma elastica\n";
        break;

    case SLINKY:
        std::cout << "Demo: Slinky\n";
        break;
    }
}

void P4S::resetDemo()
{
    clearDemo();
    switch (currentDemo)
    {
    case ANCHORED:
        createAnchoredSpringDemo();
        break;

    case SPRING:
        createSpringDemo(false);
        break;

    case ELASTIC:
        createSpringDemo(true);
        break;

    case SLINKY:
        createSlinkyDemo();
        break;
    }

    if (enableGravity)
    {
        system.setAcceleration(Vector3D(0, -10, 0));
    }
    else
    {
        system.setAcceleration(Vector3D(0, 0, 0));
    }
    system.addForceGenerator(&temporalForce);

    if (enableWind)
    {
        system.addForceGenerator(&wind);
    }
}

void P4S::changeK(float amount)
{
    springK += amount;
    if (springK < 10.0f)
    {
        springK = 10.0f;
    }
    spring.setK(springK);

    //actualizar todos los muelles registrados
    for (SpringForceGenerator* generator : springs)
    {
        generator->setK(springK);
    }
    std::cout << "K: " << springK << std::endl;
}

void P4S::keyPress(unsigned char key,
    const physx::PxTransform& camera)
{
    PX_UNUSED(camera);

    switch (key)
    {
    case 'a':
        changeDemo(ANCHORED);
        break;

    case 's':
        changeDemo(SPRING);
        break;

    case 'b':
        changeDemo(ELASTIC);
        break;

    case 'k':
        changeDemo(SLINKY);
        break;

    case 'M':
        spring.setK(spring.getK() + 50.0f);

        std::cout << "K: "<< spring.getK() << std::endl;
        break;

    case 'N':
        spring.setK(spring.getK() - 50.0f);

        std::cout << "K: "<< spring.getK() << std::endl;
        break;

    case 'g':
        enableGravity = !enableGravity;

        if (enableGravity)
        {
            system.setAcceleration(Vector3D(0, -10, 0));
        }
        else
        {
            system.setAcceleration(Vector3D(0, 0, 0));
        }

        std::cout << "Gravedad: "<< (enableGravity ? "Activada" : "Desactivada")<< std::endl;
        break;

    case 'v':
        enableWind = !enableWind;

        if (enableWind)
        {
            system.addForceGenerator(&wind);
        }
        else
        {
            system.removeForceGenerator(&wind);
        }

        std::cout << "Viento: "<< (enableWind ? "Activado" : "Desactivado")<< std::endl;
        break;
    case 'U':
        system.setEulerExplicit(true);
        resetDemo();
        std::cout << "Euler explicito" << std::endl;
        break;

    case 'I':
        system.setEulerExplicit(false);
        resetDemo();
        std::cout << "Euler semiimplicito" << std::endl;
        break;

    case 'R':
        resetDemo();
        std::cout << "Particula reiniciada" << std::endl;
        break;

    case 'T':
        temporalForce.activate();

        std::cout << "Fuerza temporal activada" << std::endl;
        break;
        //disminuir separacion slinky
    case 'i':
        if (currentDemo == SLINKY)
        {
            slinkySpacing -= 0.1f;

            if (slinkySpacing < 0.8f)
            {
                slinkySpacing = 0.8f;
            }

            resetDemo();

            std::cout << "Separacion: "<< slinkySpacing << std::endl;
        }
        break;

        //aumentar sep slinky
    case 'o':
        if (currentDemo == SLINKY)
        {
            slinkySpacing += 0.1f;
            resetDemo();
            std::cout << "Separacion: "<< slinkySpacing << std::endl;
        }
        break;
    }
}