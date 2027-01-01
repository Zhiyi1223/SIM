#pragma once
#include "GeneradorFuerzaSR.h"
class MuelleSR :
    public GeneradorFuerzaSR
{
public:
    MuelleSR(Vector3 anchor, float k);
    void updateForce(SolidoRigido* solido) override;
    void setAnchor(Vector3 anchor);
    void setK(float k);

private:
    Vector3 anchor;
    float k;
};

