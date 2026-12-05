// Implementação do puzzle do ritual.
#include "PuzzleRitual.h"
#include "VelaRitual.h"
#include "Jogador.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Kismet/GameplayStatics.h"

APuzzleRitual::APuzzleRitual() {
	PrimaryActorTick.bCanEverTick = false;
	cont_velas_molhadas = 0;
	cont_velas_acesas = 0;
	bJogadorNoCentro = false;

	USceneComponent* raiz = CreateDefaultSubobject<USceneComponent>(TEXT("RaizPuzzle"));
	RootComponent = raiz;

	trigger_centro = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerCentro"));
	trigger_centro->SetupAttachment(RootComponent);
	trigger_centro->SetBoxExtent(FVector(150.0f, 150.0f, 100.0f));
	trigger_centro->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	trigger_centro->SetCollisionObjectType(ECC_WorldDynamic);
	trigger_centro->SetCollisionResponseToAllChannels(ECR_Ignore);
	trigger_centro->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	trigger_centro->SetGenerateOverlapEvents(true);
}

void APuzzleRitual::BeginPlay() {
	Super::BeginPlay();

	ListaVelasMolhadas.Reset();
	ListaVelasAcesas.Reset();
	VelasDoRitual.Reset();

	if (trigger_centro) {
		trigger_centro->OnComponentBeginOverlap.AddUniqueDynamic(this, &APuzzleRitual::AoEntrarNoCentro);
		trigger_centro->OnComponentEndOverlap.AddUniqueDynamic(this, &APuzzleRitual::AoSairDoCentro);

		// Também reconhece o jogador caso ele já comece a partida dentro da área.
		TArray<AActor*> jogadores_dentro;
		trigger_centro->GetOverlappingActors(jogadores_dentro, AJogador::StaticClass());
		if (jogadores_dentro.Num() > 0)
			PosicionarNoCentro();
	}

	TArray<AActor*> atores;
	UGameplayStatics::GetAllActorsOfClass(this, AVelaRitual::StaticClass(), atores);

	for (AActor* ator : atores) {
		AVelaRitual* vela = Cast<AVelaRitual>(ator);
		if (!IsValid(vela))
			continue;

		VelasDoRitual.AddUnique(vela);
		vela->ao_estado_alterar.AddUniqueDynamic(this, &APuzzleRitual::AoEstadoDaVelaAlterar);
		if (vela->EstaMolhada())
			ListaVelasMolhadas.AddUnique(vela);
		if (vela->EstaAcesa())
			ListaVelasAcesas.AddUnique(vela);
	}

	AtualizarContagem();
}

void APuzzleRitual::AoEstadoDaVelaAlterar(AVelaRitual* vela_alterada, bool bMolhada, bool bAcesa) {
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

	AtualizarContagem();
}

void APuzzleRitual::AtualizarContagem() {
	cont_velas_molhadas = ListaVelasMolhadas.Num();
	cont_velas_acesas = ListaVelasAcesas.Num();

	if (bJogadorNoCentro && VelasDoRitual.Num() >= 5
		&& cont_velas_molhadas >= 5 && cont_velas_acesas >= 5) {
		bResolvido = true;
	}
}

void APuzzleRitual::AoEntrarNoCentro(UPrimitiveComponent* ComponenteSobreposto, AActor* OutroAtor,
	UPrimitiveComponent* ComponenteOutroAtor, int32 IndiceOutro, bool bSweep, const FHitResult& Resultado) {
	if (Cast<AJogador>(OutroAtor))
		PosicionarNoCentro();
}

void APuzzleRitual::AoSairDoCentro(UPrimitiveComponent* ComponenteSobreposto, AActor* OutroAtor,
	UPrimitiveComponent* ComponenteOutroAtor, int32 IndiceOutro) {
	if (Cast<AJogador>(OutroAtor))
		SairDoCentro();
}

void APuzzleRitual::PosicionarNoCentro() {
	bJogadorNoCentro = true;
	AtualizarContagem();
}

void APuzzleRitual::SairDoCentro() {
	bJogadorNoCentro = false;
}

bool APuzzleRitual::PodeAcenderAgora() const {
	return bJogadorNoCentro;
}

bool APuzzleRitual::TentarAcenderVela(AVelaRitual* vela) {
	if (!bJogadorNoCentro || !IsValid(vela) || !VelasDoRitual.Contains(vela))
		return false;
	if (!vela->EstaMolhada() || vela->EstaAcesa())
		return false;
	return vela->Acender();
}
