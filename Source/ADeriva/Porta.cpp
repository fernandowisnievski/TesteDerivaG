// Essa é a implementação das portas.
#include "Porta.h"
#include "CoreMinimal.h"
#include "Chave.h"
#include "Components/StaticMeshComponent.h"

APorta::APorta() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("porta_mesh"));
	RootComponent = mesh;
	chave = nullptr;
	bTrancada = true;
}

void APorta::BeginPlay() {
	Super::BeginPlay();
}

void APorta::Abrir(AItem *item_segurado) {
	AChave *chave_segurada = Cast<AChave>(item_segurado);
	if (bTrancada && chave_segurada && chave == chave_segurada)
		bTrancada = false;
}

bool APorta::Destrancada() {
	return !bTrancada;
}