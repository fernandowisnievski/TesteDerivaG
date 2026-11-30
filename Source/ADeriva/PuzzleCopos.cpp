#include "PuzzleCopos.h"
#include "Copo.h"

APuzzleCopos::APuzzleCopos() {
	PrimaryActorTick.bCanEverTick = false;
	bAguaNormalBebida = false;
	bBaseRevelada = false;
}

void APuzzleCopos::BeginPlay() {
	Super::BeginPlay();
	bAguaNormalBebida = false;
	bBaseRevelada = false;
}

void APuzzleCopos::RevelarBase(AItem *copo_item) {
	ACopo *copo = Cast<ACopo>(copo_item);
	if (copo && copo->EhBase() && copo->TemFenol())
		bBaseRevelada = true;
}

void APuzzleCopos::BeberAgua(AItem *copo_item) {
	ACopo *copo = Cast<ACopo>(copo_item);
	if (bResolvido || !bBaseRevelada || !copo || copo->EhBase())
		return;

	bAguaNormalBebida = true;
	bResolvido = true;
}
