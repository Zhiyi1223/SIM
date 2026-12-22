#pragma once
#include "Scene.h"
#include "ParticleSystem.h"
#include "AnchoredSpringForceGenerator.h"
#include "TemporalForceGenerator.h"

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

    Vector3D anchorPosition;

    AnchoredSpringForceGenerator spring;
    physx::PxTransform anchorPose;
    RenderItem* anchorRenderItem = nullptr;

    void resetParticle();

    TemporalForceGenerator temporalForce;
};

