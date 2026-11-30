// Essa é a classe do puzzle do ritual.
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
	cont_velas_molhadas = 0;
	cont_velas_acesas = 0;
	bJogadorNoCentro = false;
	ListaVelasMolhadas.Reset();
	ListaVelasAcesas.Reset();
	TArray<AActor *> velas;
	UGameplayStatics::GetAllActorsOfClass(this, AVela::StaticClass(), velas);
	for (AActor *ator : velas) {
		if (AVela *vela = Cast<AVela>(ator)) {
			vela->ao_estado_alterar.AddDynamic(this, &APuzzleRitual::AoEstadoDaVelaAlterar);
			if (vela->EstaMolhada())
				ListaVelasMolhadas.AddUnique(vela);
			if (vela->EstaAcesa())
				ListaVelasAcesas.AddUnique(vela);
		}
	}
	velasMolhadas = ListaVelasMolhadas.Num();
	velasAcesas = ListaVelasAcesas.Num();
}

void APuzzleRitual::AoEstadoDaVelaAlterar(AVela *vela_alterada, bool bMolhada, bool bAcesa) {
	if (!vela_alterada)
		return;

	if (bMolhada)
		ListaVelasMolhadas.AddUnique(velaAlterada);
	if (bAcesa)
		ListaVelasAcesas.AddUnique(velaAlterada);
	velasMolhadas = ListaVelasMolhadas.Num();
	velasAcesas = ListaVelasAcesas.Num();
	if (bJogadorNoCentro && velasMolhadas >= 5 && velasAcesas >= 5)
		resolvido = true;
}

void APuzzleRitual::PosicionarNoCentro() {
	bJogadorNoCentro = true;
	if (cont_velas_molhadas >= 5 && cont_velas_acesas >= 5)
		bResolvido = true;
}