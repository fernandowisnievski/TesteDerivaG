// Essa é a implementação classe do gatilho do boneco.
#include "BonecoTrigger.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "jogador.h"

ABonecoTrigger::ABonecoTrigger() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BonecoTriggerMesh"));
	RootComponent = mesh;
	trigger_box = CreateDefaultSubobject<UBoxComponent>(TEXT("trigger_box"));
	trigger_box->SetupAttachment(RootComponent);
	bJaFalou = false;
}

void ABonecoTrigger::BeginPlay() {
	Super::BeginPlay();
	if (trigger_box)
		trigger_box->OnComponentBeginOverlap.AddDynamic(this, &ABonecoTrigger::OnOverlapBegin);
}

void ABonecoTrigger::OnOverlapBegin(
	UPrimitiveComponent *overlapped_comp,
	AActor *other_actor,
	UPrimitiveComponent *other_comp,
	int32 other_body_index,
	bool bFromSweep,
	const FHitResult &sweep_result) {
	if (!bJaFalou && Cast<AJogador>(other_actor) && boneco) {
		boneco->Falar();
		bJaFalou = true;
	}
}