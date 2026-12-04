// Implementação das portas.
#include "Porta.h"

#include "Chave.h"
#include "Components/StaticMeshComponent.h"
#include "Item.h"

APorta::APorta()
{
	PrimaryActorTick.bCanEverTick = false;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortaMesh"));
	RootComponent = mesh;

	mesh->SetMobility(EComponentMobility::Movable);

	chave = nullptr;
	bTrancada = true;
	bPortaAberta = false;
	rotacao_abertura = FRotator(0.0f, 90.0f, 0.0f);
}

void APorta::Abrir(AItem* item_segurado)
{
	if (bPortaAberta)
		return;

	if (bTrancada)
	{
		const AChave* chave_segurada = Cast<AChave>(item_segurado);
		if (!IsValid(chave) || chave_segurada != chave)
		{
			UE_LOG(LogTemp, Verbose, TEXT("A porta esta trancada ou a chave nao corresponde."));
			return;
		}

		bTrancada = false;
	}

	// A rotação é aplicada uma única vez, de forma instantânea.
	AddActorLocalRotation(rotacao_abertura);
	bPortaAberta = true;
}

bool APorta::Destrancada() const
{
	return !bTrancada;
}

bool APorta::EstaAberta() const
{
	return bPortaAberta;
}

void APorta::BeginPlay()
{
	Super::BeginPlay();

	if (mesh)
	{
		mesh->SetMobility(EComponentMobility::Movable);
	}
}