#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel, float k1, float k2): _vel(vel), _k1(k1), _k2(k2)
{
	_vel = vel;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.
    PxRigidDynamic* d = solido->comprobarDinamico();
    if (!d) return;

    //vewl relativa entre viento ysolido
    Vector3 diff = _vel - d->getLinearVelocity();

    //fuerza del viento
    Vector3 forceToApply =diff * _k1 + diff * diff.magnitude() * _k2;
    d->addForce(forceToApply);
}
