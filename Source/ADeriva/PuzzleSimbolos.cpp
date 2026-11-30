// Essa é a classe do puzzle dos símbolos.
#include "PuzzleSimbolos.h"
#include "Simbolo.h"
#include "Kismet/GameplayStatics.h"

APuzzleSimbolos::APuzzleSimbolos() {
	PrimaryActorTick.bCanEverTick = false;
	bJaResolvido = false;
}

void APuzzleSimbolos::BeginPlay() {
	Super::BeginPlay();
	ordem_selecionada.Reset();
	bJaResolvido = false;

	TArray<AActor *> simbolos;
	UGameplayStatics::GetAllActorsOfClass(this, ASimbolo::StaticClass(), simbolos);
	for (AActor *ator : simbolos) {
		if (ASimbolo *simbolo = Cast<ASimbolo>(ator)) {
			simbolo->Desselecionar();
			simbolo->ao_selecionar.AddDynamic(this, &APuzzleSimbolos::AoSimboloSelecionado);
		}
	}
}

void APuzzleSimbolos::AoSimboloSelecionado(ASimbolo *simbolo) {
	if (bJaResolvido || !IsValid(simbolo) || ordem_correta.Num() == 0)
		return;
	const int32 indice = ordem_selecionada.Num();
	if (!ordem_correta.IsValidIndex(indice))
		return;
	ordem_selecionada.Add(simbolo);
	if (ordem_correta[indice] != simbolo) {
		ReiniciarSelecao();
		return;
	}
	if (ordem_selecionada.Num() == ordem_correta.Num()) {
		bResolvido = true;
		bJaResolvido = true;
	}
}

void APuzzleSimbolos::ReiniciarSelecao() {
	if (!bJaResolvido) {
		ordem_selecionada.Reset();
		TArray<AActor *> simbolos;
		UGameplayStatics::GetAllActorsOfClass(this, ASimbolo::StaticClass(), simbolos);
		for (AActor *ator : simbolos) {
			if (ASimbolo *simbolo = Cast<ASimbolo>(ator))
				simbolo->Desselecionar();
		}
	}
}