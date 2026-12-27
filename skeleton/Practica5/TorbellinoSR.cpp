#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float upStrength, float k1, float k2)
    : _centro(centro),_intensidad(intensidad),_upStrength(upStrength),_k1(k1),_k2(k2)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.
    PxRigidDynamic* d = solido->comprobarDinamico();
    if (!d) return;

    //poa actual del sr
    Vector3 pos = d->getGlobalPose().p;

    //veldel torbellino segun pos
    Vector3 tornadoVelocity(-(pos.z - _centro.z),_upStrength - (pos.y - _centro.y),pos.x - _centro.x);
    tornadoVelocity = tornadoVelocity * _intensidad;

    Vector3 diff =tornadoVelocity - d->getLinearVelocity();

    //fuerza del torbellino
    Vector3 forceToApply =diff * _k1 + diff * diff.magnitude() * _k2;
    d->addForce(forceToApply);
}
