// Implementação do trigger da porta.
#include "PortaTrigger.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Jogador.h"

APortaTrigger::APortaTrigger() {
	PrimaryActorTick.bCanEverTick = false;
	bPortaAberta = false;
	porta_mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("porta_mesh"));
	RootComponent = porta_mesh;
	trigger_box = CreateDefaultSubobject<UBoxComponent>(TEXT("trigger_box"));
	trigger_box->SetupAttachment(RootComponent);
}

void APortaTrigger::BeginPlay() {
	Super::BeginPlay();
	if (trigger_box)
		trigger_box->OnComponentBeginOverlap.AddDynamic(this, &APortaTrigger::OnTriggerBeginOverlap);
}

void APortaTrigger::OnTriggerBeginOverlap(
	UPrimitiveComponent *overlapped_component,
	AActor *other_actor,
	UPrimitiveComponent *other_comp,
	int32 other_body_index,
	bool bFromSweep,
	const FHitResult &sweep_result) {
	if (!bPortaAberta && IsValid(porta) && porta->Destrancada() && Cast<AJogador>(other_actor)) {
		porta->AddActorLocalRotation(porta_delta_rotation);
		bPortaAberta = true;
	}
}