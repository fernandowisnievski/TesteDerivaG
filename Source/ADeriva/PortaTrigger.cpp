// Implementação da área de proximidade de várias portas.
#include "PortaTrigger.h"

#include "Components/BoxComponent.h"
#include "MeuPlayerControl.h"
#include "Porta.h"
#include "Jogador.h"

APortaTrigger::APortaTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	trigger_box = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = trigger_box;

	trigger_box->SetBoxExtent(FVector(120.0f, 100.0f, 120.0f));
	trigger_box->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	trigger_box->SetCollisionObjectType(ECC_WorldDynamic);
	trigger_box->SetCollisionResponseToAllChannels(ECR_Ignore);
	trigger_box->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	trigger_box->SetGenerateOverlapEvents(true);
}

void APortaTrigger::BeginPlay()
{
	Super::BeginPlay();

	if (trigger_box)
	{
		trigger_box->OnComponentBeginOverlap.AddDynamic(this, &APortaTrigger::OnTriggerBeginOverlap);
		trigger_box->OnComponentEndOverlap.AddDynamic(this, &APortaTrigger::OnTriggerEndOverlap);
	}
}

void APortaTrigger::OnTriggerBeginOverlap(
	UPrimitiveComponent* overlapped_component,
	AActor* other_actor,
	UPrimitiveComponent* other_comp,
	int32 other_body_index,
	bool bFromSweep,
	const FHitResult& sweep_result)
{
	AJogador* jogador = Cast<AJogador>(other_actor);
	if (!jogador)
		return;

	AMeuPlayerController* controller = Cast<AMeuPlayerController>(jogador->GetController());
	if (controller)
		controller->AdicionarPortasProximas(portas, trigger_box->GetComponentLocation());
}

void APortaTrigger::OnTriggerEndOverlap(
	UPrimitiveComponent* overlapped_component,
	AActor* other_actor,
	UPrimitiveComponent* other_comp,
	int32 other_body_index)
{
	AJogador* jogador = Cast<AJogador>(other_actor);
	if (!jogador)
		return;

	AMeuPlayerController* controller = Cast<AMeuPlayerController>(jogador->GetController());
	if (controller)
		controller->RemoverPortasProximas(portas);
}