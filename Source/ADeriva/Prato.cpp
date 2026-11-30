// Essa é a implementação dos pratos.
#include "Prato.h"
#include "CoreMinimal.h"
#include "PuzzleLavagemPratos.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"

APrato::APrato() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PratoMesh"));
	RootComponent = mesh;
	bLimpo = false;
}

void APrato::UsarItem(AJogador *jogador, AActor *ator) {
	APuzzleLavagemPratos *puzzle = Cast<APuzzleLavagemPratos>(ator);
	if (puzzle)
		puzzle->LavarPrato(this);
}

bool APrato::Limpar() {
	if (bLimpo)
		return false;

	bLimpo = true;
	if (material_limpo)
		mesh->SetMaterial(0, material_limpo);
	return true;
}