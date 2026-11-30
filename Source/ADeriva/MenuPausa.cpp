#include "MenuPausa.h"
#include "MenuInicial.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/KismetSystemLibrary.h"

UMenuPausa::UMenuPausa(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
}

void UMenuPausa::RetomarJogo() {
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	if (APlayerController *controlador = GetOwningPlayer()) {
		controlador->bShowMouseCursor = false;
		controlador->SetInputMode(FInputModeGameOnly());
	}
	RemoveFromParent();
}

void UMenuPausa::AbrirOpcoes() {
	UE_LOG(LogTemp, Warning, TEXT("O menu de opcoes ainda nao foi implementado."));
}

void UMenuPausa::VoltarMenuInicial() {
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

void UMenuPausa::Sair() {
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
