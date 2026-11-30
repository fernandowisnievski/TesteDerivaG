// Essa é a implementação do canivete.
#include "Canivete.h"
#include "Components/StaticMeshComponent.h"
#include "BichoFeio.h"

ACanivete::ACanivete() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CaniveteMesh"));
	RootComponent = mesh;
	dano = 10.0f;
}

void ACanivete::UsarItem(AJogador *jogador, AActor *ator) {
	ABichoFeio *bicho = Cast<ABichoFeio>(ator);
	if (bicho)
		bicho->ReceberDano(dano);
}