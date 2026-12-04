// Implementação da classe do jogador.
#include "Jogador.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SceneComponent.h"
#include "Inventario.h"
#include "MeuPlayerControl.h"

AJogador::AJogador() {
	PrimaryActorTick.bCanEverTick = true;
	vida_maxima = 100.0f;
	vida = vida_maxima;
	inventario = CreateDefaultSubobject<UInventario>(TEXT("Inventario"));
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;
}

void AJogador::BeginPlay() {
	Super::BeginPlay();
	vida_maxima = FMath::Max(1.0f, vida_maxima);
	vida = FMath::Clamp(vida, 0.0f, vida_maxima);
	bateria_lanterna_maxima = FMath::Max(1.0f, bateria_lanterna_maxima);
	bateria_lanterna = FMath::Clamp(bateria_lanterna, 0.0f, bateria_lanterna_maxima);
}

void AJogador::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);
	if (!bLanternaLigada) return;
	const int32 antes = FMath::CeilToInt(bateria_lanterna);
	bateria_lanterna = FMath::Max(0.0f, bateria_lanterna - FMath::Max(0.0f, consumo_bateria_por_segundo) * DeltaSeconds);
	if (antes != FMath::CeilToInt(bateria_lanterna))
		if (AMeuPlayerController *pc = Cast<AMeuPlayerController>(GetController())) pc->AtualizarBateriaLanternaHUD();
	if (bateria_lanterna <= 0.0f) {
		bLanternaLigada = false;
		AoEsgotarBateriaLanterna();
		if (AMeuPlayerController *pc = Cast<AMeuPlayerController>(GetController())) pc->AtualizarBateriaLanternaHUD();
	}
}

bool AJogador::AlternarLanterna() {
	if (bLanternaLigada) {
		bLanternaLigada = false;
	} else {
		if (bateria_lanterna <= 0.0f) return false;
		bLanternaLigada = true;
	}
	if (AMeuPlayerController *pc = Cast<AMeuPlayerController>(GetController()))
		pc->AtualizarBateriaLanternaHUD();
	return bLanternaLigada;
}

bool AJogador::RecarregarLanterna() {
	if (!PodeRecarregarLanterna()) return false;
	bateria_lanterna = bateria_lanterna_maxima;
	if (AMeuPlayerController *pc = Cast<AMeuPlayerController>(GetController())) pc->AtualizarBateriaLanternaHUD();
	return true;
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