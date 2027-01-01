#include "AngryBirdsScene.h"
#include "../SceneManager.h"

#include <iostream>

//Variables globales definidas en main.cpp
extern PxPhysics* gPhysics;
extern PxScene* gScene;

AngryBirdsScene::AngryBirdsScene(std::string name): 
    Scene(name),systemSR(nullptr),birdPosition(-12.0f, 4.0f, 0.0f),launchAngle(35.0f), stretch(2.0f),
    springK(350.0f),currentBird(nullptr),rubber1(nullptr),rubber2(nullptr), launchState(LaunchState::AIMING),
    spring(nullptr),releaseDirection(1.0f, 0.0f, 0.0f)
{
}

AngryBirdsScene::~AngryBirdsScene()
{
}

void AngryBirdsScene::init()
{
    systemSR = new SistemaSolidoRigido(gPhysics, gScene);
    systemSR->activarGeneracion(false);
    systemSR->activarGravedad(true);

    spring = new MuelleSR(birdPosition, springK);
    launchState = LaunchState::AIMING;

    //Crear el escenario
    createGround();
    createStructure();
    createEnemies();
    //Tirachinas y pajaro
    crearTirachinas();
    createBird();

    createRubbers();
    createTrajectory();

    std::cout << "\n----- PHYSICS BIRDS -----\n";
    std::cout << "Espacio: Lanzar pajaro\n";
    std::cout << "Z/X: Cambiar angulo\n";
    std::cout << "C/V: Cambiar velocidad\n";
    std::cout << "R: Reiniciar nivel\n";
    std::cout << "-----------------------------\n";
}

void AngryBirdsScene::createGround()
{
    SolidoRigido* ground =SistemaSolidoRigido::crearCajaEstatica(
            gPhysics,gScene,PxTransform(Vector3(0.0f, -0.5f, 0.0f)),
            Vector3(20.0f, 0.5f, 3.0f),Vector4(0.35f, 0.65f, 0.25f, 1.0f));

    ground->_nombre = "suelo";
    systemSR->agregar(ground);
}

void AngryBirdsScene::createBlock(Vector3 position,Vector3 halfSize,float density,Vector4 color)
{
    SolidoRigido* block =SistemaSolidoRigido::crearCajaDinamica(gPhysics,gScene,PxTransform(position),halfSize,density,color);
    block->_nombre = "bloque";
    //Restringir movimiento en plano XY
    block->bloquearMovimiento2D();

    systemSR->agregar(block);
}

void AngryBirdsScene::createStructure()
{
    Vector4 woodColor(0.65f, 0.40f, 0.20f, 1.0f);
    Vector4 stoneColor(0.55f, 0.55f, 0.60f, 1.0f);

    float woodDensity = 0.5f;
    float stoneDensity = 2.5f;

    //Primer piso
    //Col izquierda
    createBlock(Vector3(5.5f, 2.0f, 0.0f),Vector3(0.5f, 2.0f, 0.8f),woodDensity,woodColor);

    //Col derecha
    createBlock(Vector3(10.5f, 2.0f, 0.0f),Vector3(0.5f, 2.0f, 0.8f),woodDensity,woodColor);

    //Plataforma
    createBlock(Vector3(8.0f, 4.5f, 0.0f),Vector3(3.5f, 0.5f, 0.8f),stoneDensity,stoneColor);

    //Segundo piso
    //Col izquierda
    createBlock(Vector3(5.5f, 7.0f, 0.0f), Vector3(0.5f, 2.0f, 0.8f), woodDensity, woodColor);

    //Col derecha
    createBlock(Vector3(10.5f, 7.0f, 0.0f), Vector3(0.5f, 2.0f, 0.8f), woodDensity, woodColor);

    //Tejado
    createBlock(Vector3(8.0f, 9.5f, 0.0f),Vector3(3.5f, 0.5f, 0.8f),woodDensity,woodColor);
}

void AngryBirdsScene::createBird()
{
    Vector4 birdColor(0.9f, 0.1f, 0.1f, 1.0f);

    currentBird =SistemaSolidoRigido::crearEsferaDinamica(gPhysics,gScene,PxTransform(birdPosition),0.8f,2.0f,birdColor);
    currentBird->_nombre = "pajaro";
    currentBird->bloquearMovimiento2D();

    PxRigidDynamic* actor =currentBird->comprobarDinamico();

    //Mientras espera, pajaro es cinematico
    actor->setActorFlag(PxActorFlag::eDISABLE_SIMULATION,true);
    updateBirdPosition();
}

void AngryBirdsScene::createEnemies()
{
    Vector4 enemyColor(0.4f, 0.85f, 0.2f, 1.0f);

    //Enemigo del primer piso
    SolidoRigido* enemy1 =SistemaSolidoRigido::crearEsferaDinamica(gPhysics,gScene,PxTransform(Vector3(8.0f, 0.8f, 0.0f)),0.8f,1.0f,enemyColor);

    enemy1->_nombre = "enemigo";
    enemy1->bloquearMovimiento2D();
    systemSR->agregar(enemy1);

    //Enemigo del segundo piso
    SolidoRigido* enemy2 =SistemaSolidoRigido::crearEsferaDinamica(gPhysics,gScene,PxTransform(Vector3(8.0f, 5.8f, 0.0f)),0.8f,1.0f,enemyColor);

    enemy2->_nombre = "enemigo";
    enemy2->bloquearMovimiento2D();
    systemSR->agregar(enemy2);
}

void AngryBirdsScene::updateBirdPosition()
{
    if (currentBird == nullptr ||launchState != LaunchState::AIMING)
        return;

    Vector3 direction = getLaunchDirection();

    //Desplazar el pajaro en dir contraria al tiro
    Vector3 position =birdPosition - direction * stretch;
    currentBird->getActor()->setGlobalPose(PxTransform(position));
}

void AngryBirdsScene::launchBird()
{
    if (currentBird == nullptr ||launchState != LaunchState::AIMING)
        return;

    releaseDirection = getLaunchDirection();

    PxRigidDynamic* actor =currentBird->comprobarDinamico();

    //Reactivar la simulacion
    actor->setActorFlag(PxActorFlag::eDISABLE_SIMULATION, false);
    actor->setRigidBodyFlag(PxRigidBodyFlag::eKINEMATIC, false);

    //Durante la contraccion solo actua el muelle
    actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);

    actor->setLinearVelocity(Vector3(0, 0, 0));
    actor->setAngularVelocity(Vector3(0, 0, 0));

    actor->setLinearDamping(0.0f);

    launchState = LaunchState::RELEASING;

    std::cout << "\nContrayendo tirachinas...\n";
}

void AngryBirdsScene::crearTirachinas()
{
    Vector4 madera(0.65f, 0.40f, 0.18f, 1.0f);

    float x = birdPosition.x;

    //Base vertical
    SolidoRigido* base = SistemaSolidoRigido::crearCajaEstatica(
        gPhysics, gScene, PxTransform(Vector3(x, 1.1f, 0.0f)), Vector3(0.3f, 1.1f, 0.3f), madera);

    tirachinas.push_back(base);

    float angle = 30.0f * PxPi / 180.0f;

    PxQuat rot1(angle, Vector3(1, 0, 0));
    PxQuat rot2(-angle, Vector3(1, 0, 0));

    //Brazo delantero
    SolidoRigido* brazo1 = SistemaSolidoRigido::crearCajaEstatica(
        gPhysics, gScene, PxTransform(Vector3(x, 3.1f, 0.55f), rot1), Vector3(0.25f, 1.1f, 0.25f), madera);

    tirachinas.push_back(brazo1);

    //Brazo trasero
    SolidoRigido* brazo2 = SistemaSolidoRigido::crearCajaEstatica(
        gPhysics, gScene, PxTransform(Vector3(x, 3.1f, -0.55f), rot2), Vector3(0.25f, 1.1f, 0.25f), madera);

    tirachinas.push_back(brazo2);

    for (SolidoRigido* pieza : tirachinas)
    {
        disableCollision(pieza);
    }
}

void AngryBirdsScene::createRubbers()
{
    Vector4 color(0.15f, 0.10f, 0.08f, 1.0f);

    rubber1 =SistemaSolidoRigido::crearCajaEstatica(gPhysics,gScene,PxTransform(birdPosition),Vector3(0.5f, 0.1f, 0.1f),color);
    rubber2 = SistemaSolidoRigido::crearCajaEstatica(gPhysics, gScene, PxTransform(birdPosition), Vector3(0.5f, 0.1f, 0.1f), color);

    disableCollision(rubber1);
    disableCollision(rubber2);

    updateRubbers();
}

void AngryBirdsScene::updateRubber(SolidoRigido* rubber,Vector3 start,Vector3 end)
{
    Vector3 difference = end - start;

    float length = difference.magnitude();

    if (length < 0.001f)
        return;

    Vector3 direction = difference.getNormalized();

    //Punto medio
    Vector3 center = (start + end) * 0.5f;

    //Rot desde el eje X hasta la direccion de la goma
    PxQuat rotation = PxShortestRotation(Vector3(1, 0, 0),direction);

    rubber->getActor()->setGlobalPose(PxTransform(center, rotation));

    PxShape* shape = nullptr;
    rubber->getActor()->getShapes(&shape, 1);

    if (shape != nullptr)
    {
        shape->setGeometry(PxBoxGeometry(length / 2.0f,0.1f,0.1f));
    }
}

void AngryBirdsScene::updateRubbers()
{
    if (currentBird == nullptr ||rubber1 == nullptr ||rubber2 == nullptr)
    {
        return;
    }

    Vector3 anchor1 =birdPosition + Vector3(0, 0, 1.1f);
    Vector3 anchor2 =birdPosition + Vector3(0, 0, -1.1f);
    Vector3 birdPos = currentBird->getPosicion();

    updateRubber(rubber1, anchor1, birdPos);
    updateRubber(rubber2, anchor2, birdPos);
}

void AngryBirdsScene::createTrajectory()
{
    Vector4 color(1.0f, 1.0f, 1.0f, 1.0f);
    const int numPoints = 50;

    for (int i = 0; i < numPoints; i++)
    {
        SolidoRigido* point =SistemaSolidoRigido::crearCajaEstatica(gPhysics,gScene,PxTransform(birdPosition),Vector3(0.09f, 0.09f, 0.09f),color);
        disableCollision(point);
        trajectoryPoints.push_back(point);
    }

    updateTrajectory();
}

void AngryBirdsScene::updateTrajectory()
{
    Vector3 direction = getLaunchDirection();
    float speed = getLaunchSpeed();
    Vector3 velocity = direction * speed;

    Vector3 gravity(0.0f, -9.8f, 0.0f);
    float timeStep = 0.08f;

    for (int i = 0; i < trajectoryPoints.size(); i++)
    {
        float t = (i + 1) * timeStep;

        //movimiento parabolico
        Vector3 position =birdPosition +velocity * t +gravity * (0.5f * t * t);

        //Ocultar puntos que salen del escenario
        if (position.y < 0.8f ||position.x > 20.0f)
        {
            position = Vector3(0, -100.0f, 0);
        }
        trajectoryPoints[i]->getActor()->setGlobalPose(PxTransform(position));
    }
}

void AngryBirdsScene::updateSpring()
{
    if (currentBird == nullptr ||launchState != LaunchState::RELEASING)
    {
        return;
    }

    Vector3 displacement =birdPosition - currentBird->getPosicion();
    float distance =displacement.dot(releaseDirection);

    //Comprobar si ha alcanzado o superado el punto de equilibrio
    if (distance <= 0.0f)
    {
        finishLaunch();
    }
    else
    {
        spring->updateForce(currentBird);
    }
}

void AngryBirdsScene::finishLaunch()
{
    if (currentBird == nullptr)
        return;

    PxRigidDynamic* actor =currentBird->comprobarDinamico();

    //Vel conseguida mediante el muelle
    Vector3 velocity = actor->getLinearVelocity();

    std::cout << "Velocidad real: "<< velocity.magnitude() << "\n";
    std::cout << "Velocidad teorica: "<< getLaunchSpeed() << "\n";

    //Comenzar el vuelo desde el punto de equilibrio
    actor->setGlobalPose(PxTransform(birdPosition));

    //Registrar para aplicar la gravedad manual
    systemSR->agregar(currentBird);

    launchState = LaunchState::FLYING;

    currentBird = nullptr;
    //siguiente pajaro
    createBird();

    launchState = LaunchState::AIMING;

    updateRubbers();
    updateTrajectory();
}

//Direccion mediante cuaternion manual
Vector3 AngryBirdsScene::getLaunchDirection() const
{
    float angleRad = launchAngle * PxPi / 180.0f;
    float halfAngle = angleRad / 2.0f;

    float x = 0.0f;
    float y = 0.0f;
    float z = sinf(halfAngle);
    float w = cosf(halfAngle);

    PxQuat rotation(x, y, z, w);

    //Dir horizontal
    Vector3 direction(1.0f, 0.0f, 0.0f);

    //Rotar la dir alrededor de Z
    return rotation.rotate(direction);
}

float AngryBirdsScene::getLaunchSpeed() const
{
    if (currentBird == nullptr)
        return 0.0f;

    float mass =currentBird->comprobarDinamico()->getMass();

    return stretch * sqrtf(springK / mass);
}

void AngryBirdsScene::disableCollision(SolidoRigido* solid)
{
    if (solid == nullptr)
        return;

    PxRigidActor* actor = solid->getActor();

    //Desactivar
    actor->setActorFlag(PxActorFlag::eDISABLE_SIMULATION,true);

    PxShape* shape = nullptr;
    actor->getShapes(&shape, 1);

    if (shape != nullptr)
    {
        shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE,false);
        shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE,false);
    }
}

void AngryBirdsScene::update(double dt)
{
    //Aplicar fuerza del muelle
    if (launchState == LaunchState::RELEASING)
    {
        updateSpring();
        updateRubbers();
    }

    //Actualizar solidos rigidos
    if (systemSR != nullptr)
    {
        systemSR->update(static_cast<float>(dt));
    }
}

void AngryBirdsScene::cleanup()
{
    //Pajaro preparado
    if (currentBird != nullptr)
    {
        delete currentBird;
        currentBird = nullptr;
    }
    //Gomas
    if (rubber1 != nullptr)
    {
        delete rubber1;
        rubber1 = nullptr;
    }
    if (rubber2 != nullptr)
    {
        delete rubber2;
        rubber2 = nullptr;
    }

    //Previsualizacion
    for (SolidoRigido* point : trajectoryPoints)
    {
        delete point;
    }
    trajectoryPoints.clear();

    //Tirachinas
    for (SolidoRigido* pieza : tirachinas)
    {
        delete pieza;
    }
    tirachinas.clear();

    //Suelo,bloques,enemigos y pajaros lanzados
    if (systemSR != nullptr)
    {
        delete systemSR;
        systemSR = nullptr;
    }

    if (spring != nullptr)
    {
        delete spring;
        spring = nullptr;
    }
}

void AngryBirdsScene::keyPress(unsigned char key,const physx::PxTransform& camera)
{
    PX_UNUSED(camera);
    if (launchState == LaunchState::RELEASING &&
        toupper(key) != 'R')
    {
        return;
    }
    switch (toupper(key))
    {
    case ' ':
        launchBird();
        break;

    case 'Z':
        launchAngle += 5.0f;

        if (launchAngle > 70.0f)
            launchAngle = 70.0f;

        break;

    case 'X':
        launchAngle -= 5.0f;

        if (launchAngle < 10.0f)
            launchAngle = 10.0f;

        break;

    case 'C':
        stretch += 0.25f;

        if (stretch > 3.0f)
            stretch = 3.0f;

        break;

    case 'V':
        stretch -= 0.25f;

        if (stretch < 0.5f)
            stretch = 0.5f;

        break;

    case 'R':
        SceneManager::instance().changeScene(getName());
        break;

    default:
        break;
    }

    //Actualizar los elementos del lanzamiento
    updateBirdPosition();
    updateRubbers();
    updateTrajectory();

    std::cout << "Angulo: " << launchAngle<< " | Estiramiento: " << stretch<< " | Velocidad: " << getLaunchSpeed()<< "\n";
}
