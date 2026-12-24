#pragma once
#include "Scene.h"
#include "ParticleSystem.h"
#include "AnchoredSpringForceGenerator.h"
#include "TemporalForceGenerator.h"
#include "SpringForceGenerator.h"
#include "ElasticForceGenerator.h"
#include "BuoyancyGenerator.h"
#include "WindGenerator.h"

class P4S :
    public Scene
{
public:
    explicit P4S(std::string name);

    void init() override;
    void update(double dt) override;
    void cleanup() override;
    void keyPress(unsigned char key,const physx::PxTransform& camera) override;

private:
    ParticleSystem system;
    //Act1
    Vector3D anchorPosition;
    AnchoredSpringForceGenerator spring;
    physx::PxTransform anchorPose;
    RenderItem* anchorRenderItem = nullptr;

    //Fuerzas adicionales
    TemporalForceGenerator temporalForce;
    WindGenerator wind;

    bool enableGravity = true;
    bool enableWind = false;

    //Act2
    std::vector<SpringForceGenerator*> springs;

    // Configuracion de los muelles
    float springK = 100.0f;

    // Configuracion del Slinky
    float slinkySpacing = 1.5f;

    // Tipo de demostracion actual
    enum DemoType
    {
        ANCHORED,SPRING,ELASTIC,SLINKY, FLOATING
    };
    DemoType currentDemo = ANCHORED;

    //creacion de las demostraciones
    void createAnchoredSpringDemo();
    void createSpringDemo(bool elastic);
    void createSlinkyDemo();

    //gestion de la escena
    void changeDemo(DemoType demo);
    void clearDemo();
    void resetDemo();

    void changeK(float amount);

    //act 3 Flotacion
    BuoyancyGenerator buoyancy;

    Particle* floatingParticle = nullptr;

    // agua
    physx::PxTransform waterPose;
    RenderItem* waterRenderItem = nullptr;

    //config del objeto
    float floatingMass = 4800.0f;
    float boxSize = 1.0f;

    //Metodos de flotacion
    void createFloatDemo();
    void changeFloatingMass(float amount);
    void changeFloatingVolume(float amount);
    void changeLiquid(float density, float drag);
    void printFloatingInfo();
};

