#include "PuzzleLavagemPratos.h"
#include "Prato.h"

APuzzleLavagemPratos::APuzzleLavagemPratos() {
	PrimaryActorTick.bCanEverTick = false;
	pratos_lavados = 0;
	quantidade_pratos = 5;
}

void APuzzleLavagemPratos::BeginPlay() {
	Super::BeginPlay();
	pratos_lavados = 0;
}

void APuzzleLavagemPratos::LavarPrato(APrato *prato) {
	if (bResolvido || pratos_lavados >= quantidade_pratos || !IsValid(prato) || !prato->Limpar())
		return;

	++pratos_lavados;
	if (pratos_lavados >= quantidade_pratos)
		bResolvido = true;
}
