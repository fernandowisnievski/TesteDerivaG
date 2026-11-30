// Essa é a implementação da munição.
#include "Municao.h"
#include "Components/StaticMeshComponent.h"
#include "Espingarda.h"
#include "inventario.h"
#include "jogador.h"

AMunicao::AMunicao() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MunicaoMesh"));
	RootComponent = mesh;
}

void AMunicao::BeginPlay() {
	Super::BeginPlay();
}

void AMunicao::UsarItem(AJogador *jogador, AActor *ator) {
	AEspingarda *espingarda = jogador->ObterInventario()->ObterItemPorTipo<AEspingarda>();
	if (espingarda) {
		espingarda->Recarregar();
		Destroy();
	}
}