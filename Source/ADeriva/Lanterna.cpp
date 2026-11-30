// Esse é o arquivo da implementação da Lanterna.
#include "Lanterna.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SpotLightComponent.h"

ALanterna::ALanterna() {
	PrimaryActorTick.bCanEverTick = true;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LanternaMesh"));
	RootComponent = mesh;
	bLigada = false;
	spot_light = CreateDefaultSubobject<USpotLightComponent>(TEXT("spot_light"));
	spot_light->SetupAttachment(mesh);
}

void ALanterna::BeginPlay() {
	Super::BeginPlay();
	spot_light->SetVisibility(false);
	energia = 100.0f;
}

void ALanterna::Tick(float delta_time) {
	Super::Tick(delta_time);
	if (bLigada) {
		energia = FMath::Max(0.0f, energia - 0.056F * delta_time);
		if (energia <= 0.0f) {
			bLigada = false;
			spot_light->SetVisibility(false);
		}
	}
}

void ALanterna::UsarItem(AJogador *jogador, AActor *ator) {
	if (energia > 0) {
		bLigada = !bLigada;
		spot_light->SetVisibility(bLigada);
	}
}

void ALanterna::Carregar() {
	energia = 100.0f;
}