#include "SolidoRigido.h"

SolidoRigido::SolidoRigido(PxRigidActor* actor, RenderItem* renderItem, const std::string& nombre, float vidaMax)
{
	_actor = actor;
	_renderItem = renderItem;
	_nombre = nombre;
	_vida = 0.0f;
	_vidaMax = vidaMax;
}

SolidoRigido::~SolidoRigido()
{
	_renderItem->release();
	_actor->release();
}

void SolidoRigido::aplicarParPuro(Vector3 par)
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->addTorque(par);
}

void SolidoRigido::bloquearTraslacion()
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->setRigidDynamicLockFlags(PxRigidDynamicLockFlag::eLOCK_LINEAR_X | PxRigidDynamicLockFlag::eLOCK_LINEAR_Y | PxRigidDynamicLockFlag::eLOCK_LINEAR_Z);
}

Vector3 SolidoRigido::calcularInerciaCaja(float masa, Vector3 mitades)
{
	// TODO Actividad 2: usa la formula del cuboide solido del Anexo (a partir de las semi-medidas "mitades") para
	// devolver el tensor de inercia (Ix,Iy,Iz). De momento devuelve un valor cualquiera para que compile.
	float w = mitades.x * 2.0f;
	float h = mitades.y * 2.0f;
	float d = mitades.z * 2.0f;

	//inercia de cada eje
	float Ix = (masa / 12.0f) * (h * h + d * d);
	float Iy = (masa / 12.0f) * (w * w + d * d);
	float Iz = (masa / 12.0f) * (w * w + h * h);

	return Vector3(Ix, Iy, Iz);
}

void SolidoRigido::bloquearMovimiento2D()
{
	PxRigidDynamic* d = comprobarDinamico();

	if (d)
	{
		d->setRigidDynamicLockFlags(PxRigidDynamicLockFlag::eLOCK_LINEAR_Z |PxRigidDynamicLockFlag::eLOCK_ANGULAR_X |PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y);
	}
}
