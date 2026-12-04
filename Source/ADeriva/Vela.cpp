// Implementação da classe das velas.
#include "Vela.h"
#include "Components/StaticMeshComponent.h"

AVela::AVela() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VelaMesh"));
	RootComponent = mesh;
	bAcesa = false;
	bMolhada = false;
}

void AVela::Acender() {
	if (bAcesa)
		return;

	bAcesa = true;
	ao_estado_alterar.Broadcast(this, bMolhada, bAcesa);
}

void AVela::Molhar() {
	if (bMolhada)
		return;

	bMolhada = true;
	ao_estado_alterar.Broadcast(this, bMolhada, bAcesa);
}

bool AVela::EstaMolhada() const {
	return bMolhada;
}

bool AVela::EstaAcesa() const {
	return bAcesa;
}