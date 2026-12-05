#include "PuzzleGarrafas.h"

#include "Engine/World.h"
#include "Garrafa.h"
#include "MesaGarrafas.h"
#include "MeuPlayerControl.h"
#include "Kismet/GameplayStatics.h"

void APuzzleGarrafas::BeginPlay()
{
	Super::BeginPlay();
	LocalizarMesas();
}

void APuzzleGarrafas::LocalizarMesas()
{
	if (mesas.Num() > 0 || !GetWorld())
		return;

	TArray<AActor*> atores_encontrados;
	UGameplayStatics::GetAllActorsOfClass(this, AMesaGarrafas::StaticClass(), atores_encontrados);
	for (AActor* ator : atores_encontrados)
	{
		if (AMesaGarrafas* mesa = Cast<AMesaGarrafas>(ator))
			mesas.Add(mesa);
	}
}

void APuzzleGarrafas::RegistrarAlteracaoMesa()
{
	if (bResolvido)
		return;

	LocalizarMesas();

	// A conferência só acontece quando existem exatamente seis mesas ocupadas.
	if (mesas.Num() != 6)
		return;

	for (AMesaGarrafas* mesa : mesas)
	{
		if (!IsValid(mesa) || !mesa->EstaOcupada())
			return;
	}

	for (AMesaGarrafas* mesa : mesas)
	{
		const AGarrafa* garrafa = mesa->ObterGarrafaColocada();
		if (!IsValid(garrafa) || !garrafa->ObterCorGarrafa().Equals(mesa->ObterCorToalha(), 0.03f))
			return;
	}

	bResolvido = true;
	for (AMesaGarrafas* mesa : mesas)
	{
		if (IsValid(mesa))
			mesa->BloquearInteracao();
	}

	if (AMeuPlayerController* controlador = Cast<AMeuPlayerController>(UGameplayStatics::GetPlayerController(this, 0)))
		controlador->MostrarMensagemTemporaria(FText::FromString(TEXT("Você escutou um barulho metálico vindo do corredor")));

	UE_LOG(LogTemp, Log, TEXT("Puzzle das seis garrafas resolvido."));
}
