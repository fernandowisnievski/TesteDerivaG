// Essa é a implementação do HUD do jogador.
#include "HUDJogador.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "GameFramework/Pawn.h"
#include "Jogador.h"

UHUDJogador::UHUDJogador(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
}

void UHUDJogador::AtualizarBarraVida(APawn *Jogador) {
	AJogador *JogadorCast = Cast<AJogador>(Jogador);
	if (!BarraVida || !JogadorCast)
		return;
	const float percentual = FMath::Clamp(
		static_cast<float>(JogadorCast->ObterVida()) / FMath::Max(1, JogadorCast->ObterVidaMaxima()),
		0.0f,
		1.0f);
	BarraVida->SetPercent(percentual);
}

void UHUDJogador::AtualizarObjetivo(const FText &novo_objetivo) {
	objetivo = novo_objetivo;
	if (texto_objetivo)
		texto_objetivo->SetText(objetivo);
}

void UHUDJogador::AtualizarAtalhos(const TArray<AItem *> &NovosAtalhos) {
	Atalhos = NovosAtalhos;
}
