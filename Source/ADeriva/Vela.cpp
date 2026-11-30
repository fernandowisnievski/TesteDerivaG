<<<<<<< HEAD:Source/ADeriva/Vela.cpp
// Essa é a implementação da classe das velas.
=======
﻿// Essa é a implementação da classe das velas.
#include "CoreMinimal.h"
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/Vela.cpp
#include "Vela.h"
#include "CoreMinimal.h"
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