#include "tela_morte.h"
#include "MenuInicial.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

UTelaMorte::UTelaMorte(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
	mensagem = FText::FromString(TEXT("Voce morreu."));
}

void UTelaMorte::Renascer() {
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	RemoveFromParent();
	const FName NomeNivelAtual = FName(*UGameplayStatics::GetCurrentLevelName(this, true));
	UGameplayStatics::OpenLevel(this, NomeNivelAtual);
}

void UTelaMorte::VoltarMenuInicial() {
	if (!classe_menu_inicial) {
		UE_LOG(LogTemp, Warning, TEXT("Defina classe_menu_inicial para retornar ao menu."));
		return;
	}

	APlayerController *controlador = GetOwningPlayer();
	UMenuInicial *menu_inicial = controlador
		? CreateWidget<UMenuInicial>(controlador, classe_menu_inicial)
		: nullptr;
	if (!menu_inicial)
		return;

	RemoveFromParent();
	menu_inicial->AddToViewport();
	UGameplayStatics::SetGamePaused(GetWorld(), true);
	if (controlador) {
		controlador->bShowMouseCursor = true;
		controlador->SetInputMode(FInputModeUIOnly());
	}
}

FText UTelaMorte::ObterMensagem() const {
	return mensagem;
}
