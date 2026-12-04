// Essa é a implementação das chaves.
#include "Chave.h"
#include "CoreMinimal.h"
#include "Porta.h"
#include "Components/StaticMeshComponent.h"

AChave::AChave() {
	PrimaryActorTick.bCanEverTick = false;
	bPodeEquiparNaMao = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChaveMesh"));
	RootComponent = mesh;
}

void AChave::UsarItem(AJogador *jogador, AActor *ator) {
	APorta *porta = Cast<APorta>(ator);
	if (porta)
		porta->Abrir(this);
}