// Essa é a implementação da espingarda.
#include "Espingarda.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Projetil.h"

AEspingarda::AEspingarda() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EspingardaMesh"));
	RootComponent = mesh;
	dano = 25.0f;
	municao = 4;
}

void AEspingarda::UsarItem(AJogador *jogador, AActor *ator) {
	if (municao <= 0 || !GetWorld())
		return;
	const FVector direcao = ator ? ator->GetActorLocation() - GetActorLocation() : GetActorForwardVector();
	if (direcao.IsNearlyZero())
		return;
	FActorSpawnParameters parametros;
	parametros.Owner = GetOwner();
	parametros.Instigator = Cast<APawn>(GetOwner());
	AProjetil *projetil = GetWorld()->SpawnActor<AProjetil>(
		GetActorLocation(),
		direcao.Rotation(),
		parametros);
	if (!projetil)
		return;
	projetil->Disparar(direcao, dano);
	--municao;
}

int32 AEspingarda::QuantidadeMunicao() const {
	return municao;
}

void AEspingarda::Recarregar() {
	if (municao < 4)
		++municao;
}