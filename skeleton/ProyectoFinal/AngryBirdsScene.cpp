#include "AngryBirdsScene.h"
#include "../SceneManager.h"

#include <iostream>

//Variables globales definidas en main.cpp
extern PxPhysics* gPhysics;
extern PxScene* gScene;

AngryBirdsScene::AngryBirdsScene(std::string name): Scene(name),systemSR(nullptr),birdPosition(-10.0f, 3.0f, 0.0f),launchAngle(35.0f),launchSpeed(18.0f)
{
}

AngryBirdsScene::~AngryBirdsScene()
{
    cleanup();
}

void AngryBirdsScene::init()
{
    systemSR = new SistemaSolidoRigido(gPhysics, gScene);
    systemSR->activarGeneracion(false);
    systemSR->activarGravedad(true);

    //Crear el escenario
    createGround();
    createStructure();
    createEnemies();

    std::cout << "\n===== PHYSICS BIRDS =====\n";
    std::cout << "ESPACIO: Lanzar pajaro\n";
    std::cout << "W/S: Cambiar angulo\n";
    std::cout << "A/D: Cambiar velocidad\n";
    std::cout << "R: Reiniciar nivel\n";
    std::cout << "=========================\n";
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

void AngryBirdsScene::launchBird()
{
    Vector4 birdColor(0.9f, 0.1f, 0.1f, 1.0f);

    // Crear el pajaro como una esfera dinamica
    SolidoRigido* bird =
        SistemaSolidoRigido::crearEsferaDinamica(
            gPhysics,
            gScene,
            PxTransform(birdPosition),
            0.8f,
            2.0f,
            birdColor,
            10.0f
        );

    bird->_nombre = "pajaro";

    bird->bloquearMovimiento2D();

    // Convertir el angulo de grados a radianes
    float angleRad = launchAngle * PxPi / 180.0f;

    // Calcular la direccion de lanzamiento
    Vector3 direction(
        cosf(angleRad),
        sinf(angleRad),
        0.0f
    );

    // Obtener el actor dinamico
    PxRigidDynamic* actor = bird->comprobarDinamico();

    // Asignar la velocidad inicial
    actor->setLinearVelocity(direction * launchSpeed);

    // Registrar el pajaro en el sistema
    systemSR->agregar(bird);

    std::cout << "Pajaro lanzado\n";
    std::cout << "Angulo: " << launchAngle << " grados\n";
    std::cout << "Velocidad: " << launchSpeed << " m/s\n";
    std::cout << "Masa: " << actor->getMass() << " kg\n";
}

void AngryBirdsScene::update(double dt)
{
    if (systemSR != nullptr)
    {
        systemSR->update(static_cast<float>(dt));
    }
}

void AngryBirdsScene::cleanup()
{
    if (systemSR != nullptr)
    {
        delete systemSR;
        systemSR = nullptr;
    }
}

void AngryBirdsScene::keyPress(
    unsigned char key,
    const physx::PxTransform& camera)
{
    PX_UNUSED(camera);

    switch (toupper(key))
    {
    case ' ':
        launchBird();
        break;

    case 'Z':
        launchAngle += 5.0f;

        if (launchAngle > 80.0f)
            launchAngle = 80.0f;

        std::cout << "Angulo: " << launchAngle << "\n";
        break;

    case 'X':
        launchAngle -= 5.0f;

        if (launchAngle < 10.0f)
            launchAngle = 10.0f;

        std::cout << "Angulo: " << launchAngle << "\n";
        break;

    case 'C':
        launchSpeed += 1.0f;

        if (launchSpeed > 30.0f)
            launchSpeed = 30.0f;

        std::cout << "Velocidad: " << launchSpeed << "\n";
        break;

    case 'V':
        launchSpeed -= 1.0f;

        if (launchSpeed < 5.0f)
            launchSpeed = 5.0f;

        std::cout << "Velocidad: " << launchSpeed << "\n";
        break;

    case 'R':
        SceneManager::instance().changeScene(getName());
        break;

    default:
        break;
    }
}