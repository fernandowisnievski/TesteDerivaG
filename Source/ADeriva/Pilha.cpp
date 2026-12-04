// Essa é a implementação das pilhas.
#include "Pilha.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Jogador.h"

APilha::APilha() {
	PrimaryActorTick.bCanEverTick = false;
	bPodeEquiparNaMao = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PilhaMesh"));
	RootComponent = mesh;
}

void APilha::UsarItem(AJogador *jogador, AActor *ator) {
	// A pilha é consumida pela ação "Recarregar lanterna" no inventário.
}