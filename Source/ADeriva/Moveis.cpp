#include "Moveis.h"
#include "Components/StaticMeshComponent.h"

AMoveis::AMoveis() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MoveisMesh"));
	RootComponent = mesh;
	bEscondeJogador = false;
}

void AMoveis::BeginPlay() {
	Super::BeginPlay();
}

bool AMoveis::PodeEsconderJogador() const {
	return bEscondeJogador;
}
