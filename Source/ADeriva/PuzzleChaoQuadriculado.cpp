#include "PuzzleChaoQuadriculado.h"
#include "QuadradoQuadriculado.h"
#include "Kismet/GameplayStatics.h"

APuzzleChaoQuadriculado::APuzzleChaoQuadriculado() {
	PrimaryActorTick.bCanEverTick = false;
}

void APuzzleChaoQuadriculado::BeginPlay() {
	Super::BeginPlay();
	sequencia_pisada.Reset();

	TArray<AActor *> quadrados;
	UGameplayStatics::GetAllActorsOfClass(this, AQuadradoQuadriculado::StaticClass(), quadrados);
	for (AActor *ator : quadrados) {
		if (AQuadradoQuadriculado *quadrado = Cast<AQuadradoQuadriculado>(ator))
			quadrado->ao_pisarem.AddDynamic(this, &APuzzleChaoQuadriculado::AoQuadradoPisado);
	}
}

void APuzzleChaoQuadriculado::AoQuadradoPisado(AQuadradoQuadriculado *quadrado, int32 linha, int32 coluna) {
	if (bResolvido || sequencia_correta.Num() == 0)
		return;

	const FIntPoint posicao(linha, coluna);
	const int32 indice = sequencia_pisada.Num();
	if (!sequencia_correta.IsValidIndex(indice))
		return;

	sequencia_pisada.Add(posicao);
	if (sequencia_correta[indice] != posicao) {
		ReiniciarSequencia();
		return;
	}

	if (sequencia_pisada.Num() == sequencia_correta.Num())
		bResolvido = true;
}

void APuzzleChaoQuadriculado::ReiniciarSequencia() {
	if (!bResolvido) {
		sequencia_pisada.Reset();
		TArray<AActor *> quadrados;
		UGameplayStatics::GetAllActorsOfClass(this, AQuadradoQuadriculado::StaticClass(), quadrados);
		for (AActor *ator : quadrados) {
			if (AQuadradoQuadriculado *quadrado = Cast<AQuadradoQuadriculado>(ator))
				quadrado->Desselecionar();
		}
	}
}
