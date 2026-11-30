// Essa é a implementação da base do game mode.
#include "MeuGameModeBase.h"
#include "jogador.h"
#include "MeuGameInstance.h"
#include "MeuPlayerControl.h"
#include "TelaCreditos.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

AMeuGameModeBase::AMeuGameModeBase() {
	bJogoTerminou = false;
	bAcessouTerceiroAndar = false;
}

void AMeuGameModeBase::BeginPlay() {
	Super::BeginPlay();
	IniciarJogo();
}

AActor *AMeuGameModeBase::ChoosePlayerStart_Implementation(AController *player) {
	return Super::ChoosePlayerStart_Implementation(player);
}

void AMeuGameModeBase::IniciarJogo() {
	bJogoTerminou = false;
	bAcessouTerceiroAndar = false;
	if (UMeuGameInstance *instancia = Cast<UMeuGameInstance>(GetGameInstance()))
		instancia->DefinirAndarAtual(1);
	AtualizarObjetivo(FText::FromString(TEXT("Encontre a sala do capitao.")));
}

void AMeuGameModeBase::AtualizarObjetivo(FText novo_objetivo) {
	objetivo = novo_objetivo;
	if (UMeuGameInstance *instancia = Cast<UMeuGameInstance>(GetGameInstance())) {
		instancia->AtualizarObjetivo(novo_objetivo);
	}
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(UGameplayStatics::GetPlayerController(this, 0))) {
		controlador->AtualizarObjetivo(novo_objetivo);
	}
}

void AMeuGameModeBase::FimDeJogo(APawn *Jogador) {
	AJogador *JogadorCast = Cast<AJogador>(Jogador);
	if (!JogadorCast)
		return;
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(JogadorCast->GetController()))
		controlador->MostrarTelaMorte();
}

void AMeuGameModeBase::RegistrarProgresso(AActor *objeto) {
	if (!objeto)
		return;
	if (UMeuGameInstance *instancia = Cast<UMeuGameInstance>(GetGameInstance())) {
		bAcessouTerceiroAndar = instancia->andar_atual >= 3;
	}
}

void AMeuGameModeBase::Vitoria() {
	if (bJogoTerminou)
		return;
	bJogoTerminou = true;
	MostrarCreditos();
}

void AMeuGameModeBase::MostrarCreditos() {
	if (!classe_tela_creditos) {
		UE_LOG(LogTemp, Warning, TEXT("Defina classe_tela_creditos no GameMode para mostrar os creditos."));
		return;
	}
	APlayerController *controlador = UGameplayStatics::GetPlayerController(this, 0);
	if (!controlador)
		return;
	UTelaCreditos *creditos = CreateWidget<UTelaCreditos>(controlador, classe_tela_creditos);
	if (!creditos)
		return;
	creditos->AddToViewport();
	controlador->bShowMouseCursor = true;
	controlador->SetInputMode(FInputModeUIOnly());
}