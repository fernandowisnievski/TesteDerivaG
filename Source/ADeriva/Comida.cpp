// Essa é a implementação das comidas.
#include "Comida.h"
#include "Components/StaticMeshComponent.h"
#include "Boneco.h"

AComida::AComida() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ComidaMesh"));
	RootComponent = mesh;
}

void AComida::BeginPlay() {
	Super::BeginPlay();
}

void AComida::UsarItem(AJogador *jogador, AActor *ator) {
	ABoneco *boneco = Cast<ABoneco>(ator);
	if (boneco) {
		boneco->ReceberComida();
		Destroy();
	}
}