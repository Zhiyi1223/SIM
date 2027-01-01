#pragma once
#include "../Scene.h"
#include "../Practica5/SistemaSolidoRigido.h"
#include "../Practica5/MuelleSR.h"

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

    //Propiedades del lanzamiento
    Vector3 birdPosition;
    float launchAngle;
    float stretch;
    float springK;

    //Pajaro preparado para lanzar
    SolidoRigido* currentBird;

    //Gomas del tirachinas
    SolidoRigido* rubber1;
    SolidoRigido* rubber2;

    std::vector<SolidoRigido*> tirachinas;
    std::vector<SolidoRigido*> trajectoryPoints;

    //Creacion del escenario
    void createGround();
    void createStructure();
    void createEnemies();

    void createBlock(Vector3 position,Vector3 halfSize,float density,Vector4 color);

    //Tirachinas
    void crearTirachinas();
    void createRubbers();
    void updateRubbers();

    void updateRubber(SolidoRigido* rubber,Vector3 start,Vector3 end);

    //Pajaro
    void createBird();
    void updateBirdPosition();
    void launchBird();

    //Calculos del lanzamiento
    Vector3 getLaunchDirection() const;
    float getLaunchSpeed() const;

    //Previsualizacion
    void createTrajectory();
    void updateTrajectory();

    //Desactivar colisiones de elementos decorativos
    void disableCollision(SolidoRigido* solid);

    enum class LaunchState
    {
        AIMING,
        RELEASING,
        FLYING
    };

    LaunchState launchState;
    MuelleSR* spring;
    Vector3 releaseDirection;

    void updateSpring();
    void finishLaunch();
};

