// Essa é a implementação das pilhas.
#include "Pilha.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Lanterna.h"
#include "inventario.h"
#include "jogador.h"

APilha::APilha() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PilhaMesh"));
	RootComponent = mesh;
}

void APilha::UsarItem(AJogador *jogador, AActor *ator) {
	ALanterna *lanterna = jogador->ObterInventario()->ObterItemPorTipo<ALanterna>();
	if (lanterna) {
		lanterna->Carregar();
		Destroy();
	}
}