#include "Simbolo.h"
#include "Components/StaticMeshComponent.h"

ASimbolo::ASimbolo() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("mesh"));
	RootComponent = mesh;
	bSelecionado = false;
}

void ASimbolo::Selecionar() {
	if (bSelecionado)
		return;

	bSelecionado = true;
	ao_selecionar.Broadcast(this);
}

void ASimbolo::Desselecionar() {
	bSelecionado = false;
}
