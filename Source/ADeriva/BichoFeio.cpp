// Implementação do Bicho Feio.
#include "BichoFeio.h"
#include "AIController.h"
#include "Jogador.h"
#include "Moveis.h"
#include "Kismet/GameplayStatics.h"

ABichoFeio::ABichoFeio() {
	PrimaryActorTick.bCanEverTick = false;
	vida = 100.0f;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ABichoFeio::Perseguir(AActor *alvo) {
	if (!IsValid(alvo))
		return;

	AAIController *controlador = Cast<AAIController>(GetController());
	if (!controlador) {
		SpawnDefaultController();
		controlador = Cast<AAIController>(GetController());
	}

	if (controlador)
		controlador->MoveToActor(alvo);
}

void ABichoFeio::Farejar(AActor *alvo) {
	AAIController *controlador = Cast<AAIController>(GetController());
	if (!controlador) {
		SpawnDefaultController();
		controlador = Cast<AAIController>(GetController());
	}
	if (!controlador || !GetWorld())
		return;

	AJogador *jogador = Cast<AJogador>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!IsValid(jogador))
		return;

	const bool bJogadorAgachado = jogador->IsCrouched();
	const FVector origem = GetActorLocation();
	const FVector destino = jogador->GetActorLocation();
	const float distancia = FVector::Dist(origem, destino);

	if (distancia <= distancia_de_perseguicao) {
		Perseguir(jogador);
		return;
	}

	AMoveis *movel_alvo = Cast<AMoveis>(alvo);
	if (IsValid(movel_alvo) && movel_alvo->PodeEsconderJogador()) {
		if (bJogadorAgachado &&
			FVector::Dist(movel_alvo->GetActorLocation(), destino) <= 200.0f) {
			Perseguir(jogador);
			return;
		}
		controlador->MoveToLocation(movel_alvo->GetActorLocation());
		return;
	}

	FHitResult resultado;
	FCollisionQueryParams parametros(SCENE_QUERY_STAT(FarejarJogador), false);
	parametros.AddIgnoredActor(this);
	parametros.AddIgnoredActor(jogador);
	const bool bTemLinhaDeVisao = !GetWorld()->LineTraceSingleByChannel(
		resultado, origem, destino, ECC_Visibility, parametros);

	if (!bJogadorAgachado && bTemLinhaDeVisao) {
		Perseguir(jogador);
		return;
	}

	TArray<AActor *> moveis;
	UGameplayStatics::GetAllActorsOfClass(this, AMoveis::StaticClass(), moveis);
	AMoveis *movel_mais_proximo = nullptr;
	float distancia_mais_proxima = distancia_de_perseguicao * distancia_de_perseguicao;

	for (AActor *ator : moveis) {
		AMoveis *movel = Cast<AMoveis>(ator);
		if (!IsValid(movel) || !movel->PodeEsconderJogador())
			continue;

		const float distancia_movel = FVector::DistSquared(origem, movel->GetActorLocation());
		if (distancia_movel < distancia_mais_proxima) {
			distancia_mais_proxima = distancia_movel;
			movel_mais_proximo = movel;
		}

		if (bJogadorAgachado &&
			FVector::Dist(movel->GetActorLocation(), destino) <= 200.0f) {
			Perseguir(jogador);
			return;
		}
	}

	if (movel_mais_proximo)
		controlador->MoveToLocation(movel_mais_proximo->GetActorLocation());
}

void ABichoFeio::Atacar(AActor *alvo) {
	if (AJogador *jogador = Cast<AJogador>(alvo))
		jogador->ReceberDano(20.0f);
}

void ABichoFeio::ReceberDano(float dano_recebido) {
	if (dano_recebido <= 0.0f || IsActorBeingDestroyed())
		return;

	vida -= FMath::Min(dano_recebido, vida);
	if (vida <= 0.0f)
		Destroy();
}