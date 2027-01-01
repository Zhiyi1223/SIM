#include "MuelleSR.h"

MuelleSR::MuelleSR(Vector3 anchor, float k): anchor(anchor), k(k)
{
}

void MuelleSR::updateForce(SolidoRigido* solido)
{
    if (solido == nullptr)
        return;

    PxRigidDynamic* actor = solido->comprobarDinamico();

    if (actor == nullptr)
        return;

    //Desplazamiento respecto al equilibrio
    Vector3 displacement =solido->getPosicion() - anchor;

    //Ley de Hooke
    Vector3 force = displacement * (-k);
    actor->addForce(force);
}

void MuelleSR::setAnchor(Vector3 anchor)
{
    this->anchor = anchor;
}

void MuelleSR::setK(float k)
{
    this->k = k;
}