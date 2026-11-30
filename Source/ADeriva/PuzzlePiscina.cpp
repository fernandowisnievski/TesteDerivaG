#include "PuzzlePiscina.h"

APuzzlePiscina::APuzzlePiscina() {
	PrimaryActorTick.bCanEverTick = false;
	bPiscinaCheia = false;
	bPilhaLiberada = false;
}

void APuzzlePiscina::BeginPlay() {
	Super::BeginPlay();
	bPiscinaCheia = false;
	bPilhaLiberada = false;
}

void APuzzlePiscina::EncherPiscina() {
	if (bResolvido)
		return;

	bPiscinaCheia = true;
	bPilhaLiberada = true;
	bResolvido = true;
}
