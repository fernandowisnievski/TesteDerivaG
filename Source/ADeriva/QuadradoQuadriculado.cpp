#include "QuadradoQuadriculado.h"
#include "Components/StaticMeshComponent.h"

AQuadradoQuadriculado::AQuadradoQuadriculado() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("mesh"));
	RootComponent = mesh;
	linha = 0;
	coluna = 0;
	bJaPisado = false;
	SetActorEnableCollision(true);
}

void AQuadradoQuadriculado::Pisar() {
	if (bJaPisado)
		return;

	bJaPisado = true;
	ao_pisarem.Broadcast(this, linha, coluna);
}

void AQuadradoQuadriculado::Desselecionar() {
	bJaPisado = false;
}

void AQuadradoQuadriculado::NotifyActorBeginOverlap(AActor *ator) {
	Super::NotifyActorBeginOverlap(ator);
	Pisar();
}

int32 AQuadradoQuadriculado::ObterLinha() const {
	return linha;
}

int32 AQuadradoQuadriculado::ObterColuna() const {
	return coluna;
}

void AQuadradoQuadriculado::ResetarPisada() {
	Desselecionar();
}
