// Essa é a implementação do projétil.
#include "Projetil.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "BichoFeio.h"

AProjetil::AProjetil() {
	PrimaryActorTick.bCanEverTick = false;
	dano = 0.0f;
	colisao = CreateDefaultSubobject<USphereComponent>(TEXT("ProjetilColisao"));
	colisao->InitSphereRadius(10);
	colisao->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	colisao->SetGenerateOverlapEvents(true);
	colisao->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RootComponent = colisao;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjetilMesh"));
	mesh->SetupAttachment(colisao);
	mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	movimento = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjetilMovimento"));
	movimento->ProjectileGravityScale = 0;
	movimento->bRotationFollowsVelocity = true;
	velocidade = 3000;
	InitialLifeSpan = 3;
}

void AProjetil::Disparar(FVector direcao, float novo_dano) {
	if (direcao.IsNearlyZero() || novo_dano <= 0.0f)
		return;

	dano = novo_dano;
	movimento->Velocity = direcao.GetSafeNormal() * velocidade;
	colisao->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AProjetil::NotifyActorBeginOverlap(AActor *ator) {
	Super::NotifyActorBeginOverlap(ator);
	ABichoFeio *bicho = Cast<ABichoFeio>(ator);
	if (bicho) {
		bicho->ReceberDano(dano);
		Destroy();
	}
}