// Implementação do HUD do jogador.
#include "HUDJogador.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "GameFramework/Pawn.h"
#include "Jogador.h"

UHUDJogador::UHUDJogador(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
}

void UHUDJogador::AtualizarBarraVida(APawn *jogador) {
	AJogador *jogador_cast = Cast<AJogador>(jogador);
	if (!BarraVida || !IsValid(jogador_cast))
		return;

	const float vida_maxima = FMath::Max(1.0f, jogador_cast->ObterVidaMaxima());
	const float percentual = FMath::Clamp(jogador_cast->ObterVida() / vida_maxima, 0.0f, 1.0f);
	BarraVida->SetPercent(percentual);
}

void UHUDJogador::AtualizarObjetivo(const FText &novo_objetivo) {
	objetivo = novo_objetivo;
	if (texto_objetivo)
		texto_objetivo->SetText(objetivo);
}

void UHUDJogador::AtualizarAtalhos(const TArray<AItem *> &novos_atalhos) {
	atalhos = novos_atalhos;
}

void UHUDJogador::AtualizarItemNaMao(AItem *item) {
	if (!texto_item_na_mao)
		return;

	texto_item_na_mao->SetText(IsValid(item) ? item->ObterNomeItem() : FText::FromString(TEXT("Mão vazia")));
}