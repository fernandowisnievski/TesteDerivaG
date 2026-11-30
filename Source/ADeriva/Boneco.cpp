#include "Boneco.h"
#include "Components/StaticMeshComponent.h"

ABoneco::ABoneco() {
	PrimaryActorTick.bCanEverTick = false;
	mesh_component = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BonecoMesh"));
	RootComponent = mesh_component;
	bComeu = false;
}

void ABoneco::BeginPlay() {
    Super::BeginPlay();
}

void ABoneco::Falar() {
	const FText mensagem = bComeu
		? FText::FromString(TEXT("Apenas a poção mágica revelará a verdade. Beba, e veja a verdade."))
		: FText::FromString(TEXT("Traga-me comida."));
	ExibirDialogo(mensagem);
}

void ABoneco::ReceberComida() {
	bComeu = true;
	Falar();
}