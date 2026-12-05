// Implementação dos isqueiros.
#include "Isqueiro.h"
#include "Components/StaticMeshComponent.h"
#include "Vela.h"
#include "VelaRitual.h"
#include "PuzzleRitual.h"
#include "Kismet/GameplayStatics.h"

AIsqueiro::AIsqueiro() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("IsqueiroMesh"));
	RootComponent = mesh;
}

void AIsqueiro::UsarItem(AJogador *jogador, AActor *ator) {
	if (AVelaRitual* vela_ritual = Cast<AVelaRitual>(ator)) {
		if (!GetWorld())
			return;
		APuzzleRitual* puzzle = Cast<APuzzleRitual>(UGameplayStatics::GetActorOfClass(this, APuzzleRitual::StaticClass()));
		if (IsValid(puzzle))
			puzzle->TentarAcenderVela(vela_ritual);
		return;
	}

	if (AVela* vela = Cast<AVela>(ator))
		vela->Acender();
}
