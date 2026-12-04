// Implementação do puzzle do ritual.
#include "PuzzleRitual.h"
#include "Vela.h"
#include "Kismet/GameplayStatics.h"

APuzzleRitual::APuzzleRitual() {
	PrimaryActorTick.bCanEverTick = false;
	cont_velas_molhadas = 0;
	cont_velas_acesas = 0;
	bJogadorNoCentro = false;
}

void APuzzleRitual::BeginPlay() {
	Super::BeginPlay();

	ListaVelasMolhadas.Reset();
	ListaVelasAcesas.Reset();

	TArray<AActor *> velas;
	UGameplayStatics::GetAllActorsOfClass(this, AVela::StaticClass(), velas);

	for (AActor *ator : velas) {
		AVela *vela = Cast<AVela>(ator);
		if (!IsValid(vela))
			continue;

		vela->ao_estado_alterar.AddUniqueDynamic(this, &APuzzleRitual::AoEstadoDaVelaAlterar);
		if (vela->EstaMolhada())
			ListaVelasMolhadas.AddUnique(vela);
		if (vela->EstaAcesa())
			ListaVelasAcesas.AddUnique(vela);
	}

	cont_velas_molhadas = ListaVelasMolhadas.Num();
	cont_velas_acesas = ListaVelasAcesas.Num();
}

void APuzzleRitual::AoEstadoDaVelaAlterar(AVela *vela_alterada, bool bMolhada, bool bAcesa) {
	if (!IsValid(vela_alterada))
		return;

	if (bMolhada)
		ListaVelasMolhadas.AddUnique(vela_alterada);
	else
		ListaVelasMolhadas.Remove(vela_alterada);

	if (bAcesa)
		ListaVelasAcesas.AddUnique(vela_alterada);
	else
		ListaVelasAcesas.Remove(vela_alterada);

	cont_velas_molhadas = ListaVelasMolhadas.Num();
	cont_velas_acesas = ListaVelasAcesas.Num();

	if (bJogadorNoCentro && cont_velas_molhadas >= 5 && cont_velas_acesas >= 5)
		bResolvido = true;
}

void APuzzleRitual::PosicionarNoCentro() {
	bJogadorNoCentro = true;
	if (cont_velas_molhadas >= 5 && cont_velas_acesas >= 5)
		bResolvido = true;
}