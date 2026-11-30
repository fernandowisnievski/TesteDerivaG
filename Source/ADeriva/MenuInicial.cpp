// Essa é a implementação do menu inicial.
#include "MenuInicial.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

UMenuInicial::UMenuInicial(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
	bPodeContinuar = false;
}

void UMenuInicial::IniciarJogo() {
	UGameplayStatics::SetGamePaused(this, false);
	UGameplayStatics::OpenLevel(this, FName(TEXT("AreaDoJogoADeriva")));
}

void UMenuInicial::ContinuarJogo() {
	if (!bPodeContinuar) {
		UE_LOG(LogTemp, Warning, TEXT("Nao ha um jogo salvo para continuar."));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Carregar um jogo salvo ainda nao foi implementado."));
}

void UMenuInicial::AbrirMenuOpcoes() {
	UE_LOG(LogTemp, Warning, TEXT("O menu de opcoes ainda nao foi implementado."));
}

void UMenuInicial::SairDoJogo() {
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}