// Essa é a implementação dos copos.
#include "Copo.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"

ACopo::ACopo() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CopoMesh"));
	RootComponent = mesh;
	bEhBase = false;
	bTemFenol = false;
}

void ACopo::Misturar() {
	bTemFenol = true;
	if (bEhBase && rosa)
		mesh->SetMaterial(0, rosa);
}

bool ACopo::EhBase() const {
	return bEhBase;
}

bool ACopo::TemFenol() const {
	return bTemFenol;
}