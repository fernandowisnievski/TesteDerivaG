// Implementação das garrafas do puzzle das mesas.
#include "Garrafa.h"

#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

AGarrafa::AGarrafa()
{
	PrimaryActorTick.bCanEverTick = false;

	bPodeEquiparNaMao = true;

	malha_esqueletica = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("GarrafaMesh"));
	RootComponent = malha_esqueletica;

	// Permite que a garrafa seja encontrada pelo Line Trace de interação.
	malha_esqueletica->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	malha_esqueletica->SetCollisionProfileName(TEXT("BlockAll"));
	malha_esqueletica->SetSimulatePhysics(false);
}

void AGarrafa::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	AtualizarCorMateriais();
}

void AGarrafa::BeginPlay()
{
	Super::BeginPlay();
	AtualizarCorMateriais();
}

void AGarrafa::AtualizarCorMateriais()
{
	if (!IsValid(malha_esqueletica))
		return;

	const int32 quantidade_materiais = malha_esqueletica->GetNumMaterials();
	for (int32 indice = 0; indice < quantidade_materiais; ++indice)
	{
		UMaterialInstanceDynamic* material_dinamico =
			malha_esqueletica->CreateAndSetMaterialInstanceDynamic(indice);

		if (IsValid(material_dinamico))
			material_dinamico->SetVectorParameterValue(parametro_cor, cor_garrafa);
	}
}

void AGarrafa::DefinirCorGarrafa(const FLinearColor& nova_cor)
{
	cor_garrafa = nova_cor;
	AtualizarCorMateriais();
}
