// Essa é a implementação do trigger da porta.
// Eu copiei do pdf do professor, aí a gente altera se precisar de alguma alteração.
#include "PortaTrigger.h"
#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "jogador.h"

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
	if (!bPortaAberta && porta && porta->Destrancada() && Cast<AJogador>(other_actor)) {
		porta->AddActorLocalRotation(porta_delta_rotation);
		bPortaAberta = true;
	}
}