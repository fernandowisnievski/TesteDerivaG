// Essa é a implementação da classe do jogador.
#include "Jogador.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Inventario.h"
#include "MeuPlayerControl.h"

AJogador::AJogador() {
	PrimaryActorTick.bCanEverTick = false;
	VidaMaxima = 100;
	Vida = VidaMaxima;
	inventario = CreateDefaultSubobject<UInventario>(TEXT("Inventario"));
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;
}

void AJogador::BeginPlay() {
	Super::BeginPlay();
	vida_maxima = FMath::Max(1.0f, vida_maxima);
	vida = vida_maxima;
}

void AJogador::Esconder() {
	Crouch();
}

void AJogador::Curar(float fator) {
	if (fator > 0.0f) {
		vida += FMath::Min(fator, vida_maxima - vida);
		if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(GetController()))
			controlador->AtualizarHUD();
	}
}

void AJogador::ReceberDano(float dano_recebido) {
	if (dano_recebido <= 0.0f || vida <= 0.0f)
		return;

	vida -= FMath::Min(dano_recebido, vida);
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(GetController()))
		controlador->AtualizarHUD();
	if (vida <= 0.0f) {
		AMeuPlayerController *controlador = Cast<AMeuPlayerController>(GetController());
		if (controlador)
			controlador->MostrarTelaMorte();
	}
}

float AJogador::ObterVida() const {
	return vida;
}

UInventario *AJogador::ObterInventario() const {
	return inventario;
}

float AJogador::ObterVidaMaxima() const {
	return vida_maxima;
}