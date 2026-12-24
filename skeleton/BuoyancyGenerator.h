#pragma once
#include "ForceGenerator.h"
class BuoyancyGenerator :
    public ForceGenerator
{
public:
    BuoyancyGenerator(float surfaceHeight,float liquidDensity, float k1 = 0.0f);

    void updateForce(Particle* particle, float dt) override;

    void setLiquidDensity(float density);
    float getLiquidDensity() const;

    void setDrag(float newK1);

private:
    float surfaceHeight;
    float liquidDensity;
    float gravity = 9.8f;

    //coef de rozamiento del liquido
    float k1;
};

