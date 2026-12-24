#include "P4S.h"
#include <iostream>

using namespace physx;

P4S::P4S(std::string name): Scene(name),
    anchorPosition(0, 10, 0), spring(100.0f, 3.0f, anchorPosition, 0.1f),anchorPose(PxTransform(anchorPosition)),
    temporalForce(Vector3D(40, 0, 0), 0.3f),wind(Vector3D(10, 0, 0),Vector3D(-50, -100, -50),Vector3D(100, 150, 100),1.0f,0.0f),
    buoyancy(0.0f, 1000.0f, 15000.0f),waterPose(PxTransform(Vector3D(0, -0.05f, 0)))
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
void P4S::createFloatDemo()
{
    //superficie del agua
    PxShape* shape = CreateShape(PxBoxGeometry(10.0f, 0.05f, 10.0f));

    if (shape != nullptr)
    {
        waterRenderItem = new RenderItem(shape,&waterPose,Vector4(0.1f, 0.5f, 1.0f, 1.0f));
        shape->release();
    }

    //objeto flotante
    floatingParticle = new Particle(Vector3D(0, 4, 0),Vector3D(0, 0, 0),Vector3D(0, 0, 0),1.0f,100000.0f,Vector3D(boxSize, boxSize, boxSize),
        Vector4(1.0f, 0.5f, 0.1f, 1.0f));

    floatingParticle->setMass(floatingMass);
    system.createParticle(floatingParticle);
    system.addForceGenerator(&buoyancy);

    printFloatingInfo();
}

void P4S::changeFloatingMass(float amount)
{
    if (floatingParticle != nullptr)
    {
        floatingMass += amount;

        if (floatingMass < 100.0f)
        {
            floatingMass = 100.0f;
        }

        floatingParticle->setMass(floatingMass);
        printFloatingInfo();
    }
}
void P4S::changeFloatingVolume(float amount)
{
    if (floatingParticle != nullptr)
    {
        boxSize += amount;
        if (boxSize < 0.5f)
        {
            boxSize = 0.5f;
        }

        floatingParticle->setBoxSize(Vector3D(boxSize, boxSize, boxSize));
        printFloatingInfo();
    }
}

void P4S::printFloatingInfo()
{
    if (floatingParticle != nullptr)
    {
        float mass = floatingParticle->getMass();
        float volume = floatingParticle->getVolume();

        float objectDensity = mass / volume;
        float liquidDensity = buoyancy.getLiquidDensity();

        std::cout << "\n===== FLOTACION =====\n";
        std::cout << "Masa: " << mass << " kg\n";
        std::cout << "Volumen: " << volume << " m3\n";

        std::cout << "Densidad objeto: "<< objectDensity;
        std::cout << "Densidad liquido: "<< liquidDensity;

        if (objectDensity < liquidDensity)
        {
            std::cout << "Resultado esperado: Flotacion\n";
        }
        else if (objectDensity > liquidDensity)
        {
            std::cout << "Resultado esperado: Hundimiento\n";
        }
        else
        {
            std::cout << "Resultado esperado: Caso limite\n";
        }
    }
}

void P4S::changeLiquid(float density, float drag)
{
    buoyancy.setLiquidDensity(density);
    buoyancy.setDrag(drag);

    printFloatingInfo();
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
    system.removeForceGenerator(&buoyancy);

    floatingParticle = nullptr;

    if (waterRenderItem != nullptr)
    {
        waterRenderItem->release();
        waterRenderItem = nullptr;
    }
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
    enableGravity = (demo == ANCHORED || demo == SLINKY|| demo == FLOATING);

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
    case FLOATING:
        std::cout << "Demo: Flotacion\n";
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
    case FLOATING:
        createFloatDemo();
        break;
    }

    if (enableGravity)
    {
        if (currentDemo == FLOATING)
        {
            system.setAcceleration(Vector3D(0, -9.8f, 0));
        }
        else
        {
            system.setAcceleration(Vector3D(0, -10, 0));
        }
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
    case 'n':
        changeDemo(ANCHORED);
        break;

    case 'm':
        changeDemo(SPRING);
        break;

    case 'b':
        changeDemo(ELASTIC);
        break;

    case 'k':
        changeDemo(SLINKY);
        break;
    case 'h':
        changeDemo(FLOATING);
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

        //disminuir masa    
    case 'u':
        if (currentDemo == FLOATING)
        {
            changeFloatingMass(-800.0f);
        }
        break;
        //aumentar masa flotacion
    case 'j':
        if (currentDemo == FLOATING)
        {
            changeFloatingMass(800.0f);
        }
        break;
        //aumentar y disminuir volumen
    case 'p':
        if (currentDemo == FLOATING)
        {
            changeFloatingVolume(-0.1f);
        }
        break;

    case 'q':
        if (currentDemo == FLOATING)
        {
            changeFloatingVolume(0.1f);
        }
        break;
        // Aceite
    case 'l':
        if (currentDemo == FLOATING)
        {
            changeLiquid(900.0f, 30000.0f);

            std::cout << "Liquido: Aceite\n";
        }
        break;

        // Miel
    case 'y':
        if (currentDemo == FLOATING)
        {
            changeLiquid(1420.0f, 60000.0f);

            std::cout << "Liquido: Miel\n";
        }
        break;
    }
}