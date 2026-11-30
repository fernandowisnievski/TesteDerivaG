// Implementação dos isqueiros.
#include "Isqueiro.h"
#include "Components/StaticMeshComponent.h"
#include "Vela.h"

AIsqueiro::AIsqueiro() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("IsqueiroMesh"));
	RootComponent = mesh;
}

void AIsqueiro::UsarItem(AJogador *jogador, AActor *ator) {
	if (AVela *vela = Cast<AVela>(ator))
		vela->Acender();
}