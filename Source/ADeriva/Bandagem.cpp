// Essa é a implementação das bandagens.
#include "Bandagem.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Jogador.h"

ABandagem::ABandagem() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BandagemMesh"));
	RootComponent = mesh;
	fator_cura = 50.0f;
}

void ABandagem::UsarItem(AJogador *jogador, AActor *ator) {
	if (jogador && jogador->ObterVida() < jogador->ObterVidaMaxima()) {
		jogador->Curar(fator_cura);
		Destroy();
	}
}