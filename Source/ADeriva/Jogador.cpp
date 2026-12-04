// Implementação da classe do jogador.
#include "Jogador.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SceneComponent.h"
#include "Inventario.h"
#include "MeuPlayerControl.h"

AJogador::AJogador() {
	PrimaryActorTick.bCanEverTick = false;
	vida_maxima = 100.0f;
	vida = vida_maxima;
	inventario = CreateDefaultSubobject<UInventario>(TEXT("Inventario"));
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;
}

void AJogador::BeginPlay() {
	Super::BeginPlay();
	vida_maxima = FMath::Max(1.0f, vida_maxima);
	vida = FMath::Clamp(vida, 0.0f, vida_maxima);
}

USceneComponent *AJogador::ObterPontoAnexacaoItem() const {
	TArray<USceneComponent*> componentes;
	GetComponents<USceneComponent>(componentes);
	for (USceneComponent *componente : componentes) {
		if (IsValid(componente) && componente->ComponentHasTag(TEXT("PontoMaoItem")))
			return componente;
	}
	return GetMesh();
}

void AJogador::Esconder() {
	Crouch();
}

void AJogador::Curar(float fator) {
	if (fator <= 0.0f || vida <= 0.0f)
		return;

	vida = FMath::Clamp(vida + fator, 0.0f, vida_maxima);
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(GetController()))
		controlador->AtualizarHUD();
}

void AJogador::ReceberDano(float dano_recebido) {
	if (dano_recebido <= 0.0f || vida <= 0.0f)
		return;

	vida = FMath::Max(0.0f, vida - dano_recebido);
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(GetController())) {
		controlador->AtualizarHUD();
		if (vida <= 0.0f)
			controlador->MostrarTelaMorte();
	}
}

float AJogador::ObterVida() const { return vida; }
UInventario *AJogador::ObterInventario() const { return inventario; }
float AJogador::ObterVidaMaxima() const { return vida_maxima; }