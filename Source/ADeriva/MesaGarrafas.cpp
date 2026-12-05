#include "MesaGarrafas.h"

#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Garrafa.h"
#include "Inventario.h"
#include "PuzzleGarrafas.h"
#include "Kismet/GameplayStatics.h"

bool AMesaGarrafas::EstaOcupada() const
{
	return IsValid(garrafa_colocada);
}

AMesaGarrafas::AMesaGarrafas()
{
	PrimaryActorTick.bCanEverTick = false;

	raiz = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
	RootComponent = raiz;

	malha_mesa = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MalhaMesa"));
	malha_mesa->SetupAttachment(raiz);
	malha_mesa->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	malha_mesa->SetCollisionProfileName(TEXT("BlockAll"));

	area_interacao = CreateDefaultSubobject<UBoxComponent>(TEXT("AreaInteracao"));
	area_interacao->SetupAttachment(raiz);
	area_interacao->SetBoxExtent(FVector(45.0f, 45.0f, 45.0f));
	area_interacao->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	area_interacao->SetCollisionObjectType(ECC_WorldDynamic);
	area_interacao->SetCollisionResponseToAllChannels(ECR_Ignore);
	area_interacao->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	ponto_garrafa = CreateDefaultSubobject<USceneComponent>(TEXT("PontoGarrafa"));
	ponto_garrafa->SetupAttachment(raiz);

	garrafa_colocada = nullptr;
	bInteracaoBloqueada = false;
}

bool AMesaGarrafas::PodeColocarGarrafa(UInventario* inventario) const
{
	return !bInteracaoBloqueada
		&& !EstaOcupada()
		&& IsValid(inventario)
		&& Cast<AGarrafa>(inventario->ObterItemNaMao()) != nullptr;
}

bool AMesaGarrafas::Interagir(UInventario* inventario)
{
	if (bInteracaoBloqueada || !IsValid(inventario))
		return false;

	// Mesa ocupada: devolve a garrafa ao inventário do jogador.
	if (IsValid(garrafa_colocada))
	{
		AGarrafa* garrafa = garrafa_colocada;
		garrafa_colocada = nullptr;
		inventario->AdicionarItem(garrafa);

		if (APuzzleGarrafas* puzzle = Cast<APuzzleGarrafas>(
			UGameplayStatics::GetActorOfClass(this, APuzzleGarrafas::StaticClass())))
		{
			puzzle->RegistrarAlteracaoMesa();
		}
		return true;
	}

	// Mesa vazia: só recebe uma garrafa que esteja na mão.
	AGarrafa* garrafa = Cast<AGarrafa>(inventario->ObterItemNaMao());
	if (!IsValid(garrafa))
		return false;

	inventario->RemoverItem(garrafa);
	garrafa->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	garrafa->SetOwner(this);
	garrafa->SetActorHiddenInGame(false);
	garrafa->SetActorEnableCollision(false);
	if (USkeletalMeshComponent* malha_garrafa = garrafa->ObterMalhaEsqueletica())
		malha_garrafa->SetSimulatePhysics(false);
	garrafa->AttachToComponent(ponto_garrafa, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	garrafa->SetActorRelativeLocation(FVector::ZeroVector);
	garrafa->SetActorRelativeRotation(FRotator::ZeroRotator);
	garrafa_colocada = garrafa;

	if (APuzzleGarrafas* puzzle = Cast<APuzzleGarrafas>(
		UGameplayStatics::GetActorOfClass(this, APuzzleGarrafas::StaticClass())))
	{
		puzzle->RegistrarAlteracaoMesa();
	}
	return true;
}

void AMesaGarrafas::BloquearInteracao()
{
	bInteracaoBloqueada = true;
	if (IsValid(garrafa_colocada))
	{
		garrafa_colocada->SetActorEnableCollision(false);
		if (USkeletalMeshComponent* malha_garrafa = garrafa_colocada->ObterMalhaEsqueletica())
			malha_garrafa->SetSimulatePhysics(false);
	}
}
