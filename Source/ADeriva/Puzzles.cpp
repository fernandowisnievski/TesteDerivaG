#include "Puzzles.h"

APuzzles::APuzzles() {
	PrimaryActorTick.bCanEverTick = false;
	bResolvido = false;
}

void APuzzles::BeginPlay() {
	Super::BeginPlay();
	bResolvido = false;
}
