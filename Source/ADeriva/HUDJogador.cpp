// Implementação do HUD do jogador.
#include "HUDJogador.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "GameFramework/Pawn.h"
#include "Jogador.h"

UHUDJogador::UHUDJogador(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
}

void UHUDJogador::NativeOnInitialized() {
	Super::NativeOnInitialized();
	CriarHUDNativo();
}

void UHUDJogador::CriarHUDNativo() {
	if (!WidgetTree || WidgetTree->RootWidget)
		return;

	UCanvasPanel *canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("HUDCanvas"));
	if (!canvas)
		return;

	WidgetTree->RootWidget = canvas;

	// Barra de vida no canto superior esquerdo.
	BarraVida = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("BarraVida"));
	if (BarraVida) {
		UCanvasPanelSlot *slot_vida = canvas->AddChildToCanvas(BarraVida);
		if (slot_vida) {
			slot_vida->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
			slot_vida->SetPosition(FVector2D(30.0f, 30.0f));
			slot_vida->SetSize(FVector2D(220.0f, 18.0f));
		}
		BarraVida->SetPercent(1.0f);
	}

	// Objetivo no centro da parte superior.
	texto_objetivo = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoObjetivo"));
	if (texto_objetivo) {
		UCanvasPanelSlot *slot_objetivo = canvas->AddChildToCanvas(texto_objetivo);
		if (slot_objetivo) {
			slot_objetivo->SetAnchors(FAnchors(0.5f, 0.0f, 0.5f, 0.0f));
			slot_objetivo->SetAlignment(FVector2D(0.5f, 0.0f));
			slot_objetivo->SetPosition(FVector2D(0.0f, 28.0f));
			slot_objetivo->SetSize(FVector2D(600.0f, 36.0f));
		}
		texto_objetivo->SetText(objetivo);
		texto_objetivo->SetJustification(ETextJustify::Center);
		FSlateFontInfo fonte_objetivo = texto_objetivo->GetFont();
		fonte_objetivo.Size = 18;
		texto_objetivo->SetFont(fonte_objetivo);
		texto_objetivo->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	}

	// Nome do item equipado, centralizado próximo à parte inferior.
	texto_item_na_mao = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoItemNaMao"));
	if (texto_item_na_mao) {
		UCanvasPanelSlot *slot_item = canvas->AddChildToCanvas(texto_item_na_mao);
		if (slot_item) {
			slot_item->SetAnchors(FAnchors(0.5f, 1.0f, 0.5f, 1.0f));
			slot_item->SetAlignment(FVector2D(0.5f, 1.0f));
			slot_item->SetPosition(FVector2D(0.0f, -72.0f));
			slot_item->SetSize(FVector2D(360.0f, 40.0f));
		}
		texto_item_na_mao->SetText(FText::FromString(TEXT("Mão vazia")));
		texto_item_na_mao->SetJustification(ETextJustify::Center);
		FSlateFontInfo fonte_item = texto_item_na_mao->GetFont();
		fonte_item.Size = 20;
		texto_item_na_mao->SetFont(fonte_item);
		texto_item_na_mao->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	}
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
