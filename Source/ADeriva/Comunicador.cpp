// Essa é a implementação do comunicador.
#include "Comunicador.h"
#include "Components/StaticMeshComponent.h"

AComunicador::AComunicador() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ComunicadorMesh"));
	RootComponent = mesh;
}

// Por enquanto tá assim mesmo, não lembro se o comunicador faz alguma coisa.
void AComunicador::UsarItem(AJogador *jogador, AActor *ator) {
	AtivarComunicador();
}