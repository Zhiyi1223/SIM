#pragma once
#include "../Scene.h"
#include "../Practica5/SistemaSolidoRigido.h"

class AngryBirdsScene :public Scene
{
public:
    explicit AngryBirdsScene(std::string name);
    ~AngryBirdsScene() override;

    void init() override;
    void update(double dt) override;
    void cleanup() override;
    void keyPress(unsigned char key,const physx::PxTransform& camera) override;

private:

    SistemaSolidoRigido* systemSR;

    //Propiedades iniciales del lanzamiento
    Vector3 birdPosition;
    float launchAngle;
    float launchSpeed;

    //Elementos del escenario
    void createGround();
    void createStructure();
    void createEnemies();

    //Bloque de la estructura
    void createBlock(Vector3 position,Vector3 halfSize,float density,Vector4 color);

    void launchBird();
};

