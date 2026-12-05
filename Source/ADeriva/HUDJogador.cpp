// Implementação do HUD do jogador.
#include "HUDJogador.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/Border.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "GameFramework/Pawn.h"
#include "Jogador.h"
#include "Engine/World.h"
#include "TimerManager.h"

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

	// Mira discreta no centro da tela, formada por quatro pequenos segmentos.
	const FVector2D posicoes_mira[4] = {
		FVector2D(0.0f, -7.0f), FVector2D(0.0f, 7.0f),
		FVector2D(-7.0f, 0.0f), FVector2D(7.0f, 0.0f)
	};
	const FVector2D tamanhos_mira[4] = {
		FVector2D(2.0f, 5.0f), FVector2D(2.0f, 5.0f),
		FVector2D(5.0f, 2.0f), FVector2D(5.0f, 2.0f)
	};
	for (int32 indice = 0; indice < 4; ++indice) {
		UBorder* segmento = WidgetTree->ConstructWidget<UBorder>(
			UBorder::StaticClass(), FName(*FString::Printf(TEXT("Mira_%d"), indice)));
		if (!segmento) continue;
		UCanvasPanelSlot* slot_mira = canvas->AddChildToCanvas(segmento);
		if (slot_mira) {
			slot_mira->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
			slot_mira->SetAlignment(FVector2D(0.5f, 0.5f));
			slot_mira->SetPosition(posicoes_mira[indice]);
			slot_mira->SetSize(tamanhos_mira[indice]);
		}
		segmento->SetBrushColor(FLinearColor(0.92f, 0.90f, 0.82f, 0.9f));
		segmento->SetVisibility(ESlateVisibility::HitTestInvisible);
		elementos_mira.Add(segmento);
	}

	BarraVida = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("BarraVida"));
	if (BarraVida) {
		UCanvasPanelSlot *slot_vida = canvas->AddChildToCanvas(BarraVida);
		if (slot_vida) {
			slot_vida->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
			slot_vida->SetPosition(FVector2D(30.0f, 30.0f));
			slot_vida->SetSize(FVector2D(190.0f, 12.0f));
		}
		BarraVida->SetPercent(1.0f);
		BarraVida->SetFillColorAndOpacity(FLinearColor(0.18f, 0.58f, 0.32f, 1.0f));
	}

	texto_bateria_lanterna = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoBateriaLanterna"));
	if (texto_bateria_lanterna) {
		UCanvasPanelSlot *slot = canvas->AddChildToCanvas(texto_bateria_lanterna);
		if (slot) { slot->SetAnchors(FAnchors(1.0f,1.0f,1.0f,1.0f)); slot->SetAlignment(FVector2D(1.0f,1.0f)); slot->SetPosition(FVector2D(-30.0f,-52.0f)); slot->SetSize(FVector2D(190.0f,24.0f)); }
		texto_bateria_lanterna->SetText(FText::FromString(TEXT("LANTERNA 100%")));
		texto_bateria_lanterna->SetJustification(ETextJustify::Right);
		texto_bateria_lanterna->SetColorAndOpacity(FSlateColor(FLinearColor(0.86f,0.86f,0.78f,1.0f)));
	}
	BarraBateriaLanterna = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("BarraBateriaLanterna"));
	if (BarraBateriaLanterna) {
		UCanvasPanelSlot *slot = canvas->AddChildToCanvas(BarraBateriaLanterna);
		if (slot) { slot->SetAnchors(FAnchors(1.0f,1.0f,1.0f,1.0f)); slot->SetAlignment(FVector2D(1.0f,1.0f)); slot->SetPosition(FVector2D(-30.0f,-28.0f)); slot->SetSize(FVector2D(190.0f,10.0f)); }
		BarraBateriaLanterna->SetPercent(1.0f);
		BarraBateriaLanterna->SetFillColorAndOpacity(FLinearColor(0.78f,0.68f,0.34f,1.0f));
	}

	texto_item_na_mao = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoItemNaMao"));
	if (texto_item_na_mao) {
		UCanvasPanelSlot *slot_item = canvas->AddChildToCanvas(texto_item_na_mao);
		if (slot_item) {
			slot_item->SetAnchors(FAnchors(0.5f, 1.0f, 0.5f, 1.0f));
			slot_item->SetAlignment(FVector2D(0.5f, 1.0f));
			slot_item->SetPosition(FVector2D(0.0f, -92.0f));
			slot_item->SetSize(FVector2D(420.0f, 28.0f));
		}
		texto_item_na_mao->SetJustification(ETextJustify::Center);
		texto_item_na_mao->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.88f, 0.82f, 1.0f)));
		texto_item_na_mao->SetVisibility(ESlateVisibility::Collapsed);
	}

	texto_descricao_item = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoDescricaoItem"));
	if (texto_descricao_item) {
		UCanvasPanelSlot *slot_descricao = canvas->AddChildToCanvas(texto_descricao_item);
		if (slot_descricao) {
			slot_descricao->SetAnchors(FAnchors(0.5f, 1.0f, 0.5f, 1.0f));
			slot_descricao->SetAlignment(FVector2D(0.5f, 1.0f));
			slot_descricao->SetPosition(FVector2D(0.0f, -66.0f));
			slot_descricao->SetSize(FVector2D(520.0f, 24.0f));
		}
		texto_descricao_item->SetJustification(ETextJustify::Center);
		texto_descricao_item->SetColorAndOpacity(FSlateColor(FLinearColor(0.72f, 0.72f, 0.68f, 1.0f)));
		texto_descricao_item->SetVisibility(ESlateVisibility::Collapsed);
	}

	texto_interacao = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoInteracao"));
	if (texto_interacao) {
		slot_interacao = canvas->AddChildToCanvas(texto_interacao);
		if (slot_interacao) {
			slot_interacao->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
			slot_interacao->SetSize(FVector2D(220.0f, 30.0f));
			slot_interacao->SetAlignment(FVector2D(0.5f, 1.0f));
		}
		texto_interacao->SetJustification(ETextJustify::Center);
		texto_interacao->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.9f, 0.82f, 1.0f)));
		texto_interacao->SetVisibility(ESlateVisibility::Collapsed);
	}

	texto_mensagem_temporaria = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoMensagemTemporaria"));
	if (texto_mensagem_temporaria) {
		UCanvasPanelSlot* slot_mensagem = canvas->AddChildToCanvas(texto_mensagem_temporaria);
		if (slot_mensagem) {
			slot_mensagem->SetAnchors(FAnchors(0.5f, 0.68f, 0.5f, 0.68f));
			slot_mensagem->SetAlignment(FVector2D(0.5f, 0.5f));
			slot_mensagem->SetPosition(FVector2D::ZeroVector);
			slot_mensagem->SetSize(FVector2D(700.0f, 44.0f));
		}
		texto_mensagem_temporaria->SetJustification(ETextJustify::Center);
		texto_mensagem_temporaria->SetColorAndOpacity(FSlateColor(FLinearColor(0.96f, 0.93f, 0.84f, 1.0f)));
		texto_mensagem_temporaria->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UHUDJogador::AtualizarBarraVida(APawn *jogador) {
	AJogador *jogador_cast = Cast<AJogador>(jogador);
	if (!BarraVida || !IsValid(jogador_cast)) return;
	const float vida_maxima = FMath::Max(1.0f, jogador_cast->ObterVidaMaxima());
	const float percentual = FMath::Clamp(jogador_cast->ObterVida() / vida_maxima, 0.0f, 1.0f);
	BarraVida->SetPercent(percentual);
}

void UHUDJogador::AtualizarBateriaLanterna(float bateria, float bateria_maxima, bool ligada) {
	const float percentual = FMath::Clamp(bateria / FMath::Max(1.0f,bateria_maxima),0.0f,1.0f);
	if (BarraBateriaLanterna) {
		BarraBateriaLanterna->SetPercent(percentual);
		BarraBateriaLanterna->SetFillColorAndOpacity(percentual <= 0.2f ? FLinearColor(0.75f,0.20f,0.16f,1.0f) : FLinearColor(0.78f,0.68f,0.34f,1.0f));
	}
	if (texto_bateria_lanterna) {
		texto_bateria_lanterna->SetText(FText::FromString(FString::Printf(TEXT("LANTERNA %d%%"),FMath::RoundToInt(percentual*100.0f))));
		texto_bateria_lanterna->SetColorAndOpacity(FSlateColor(ligada ? FLinearColor(0.94f,0.86f,0.62f,1.0f) : FLinearColor(0.72f,0.74f,0.70f,1.0f)));
	}
}

void UHUDJogador::AtualizarObjetivo(const FText &novo_objetivo) {
	objetivo = novo_objetivo;
}

void UHUDJogador::AtualizarAtalhos(const TArray<AItem *> &novos_atalhos) {
	atalhos = novos_atalhos;
}

void UHUDJogador::OcultarNomeItem() {
	if (texto_item_na_mao)
		texto_item_na_mao->SetVisibility(ESlateVisibility::Collapsed);
	if (texto_descricao_item)
		texto_descricao_item->SetVisibility(ESlateVisibility::Collapsed);
}

void UHUDJogador::AtualizarItemNaMao(AItem *item) {
	if (!texto_item_na_mao || !texto_descricao_item) return;
	if (GetWorld()) GetWorld()->GetTimerManager().ClearTimer(timer_nome_item);
	if (!IsValid(item)) {
		OcultarNomeItem();
		return;
	}
	texto_item_na_mao->SetText(item->ObterNomeItem());
	texto_item_na_mao->SetVisibility(ESlateVisibility::HitTestInvisible);
	texto_descricao_item->SetText(item->ObterDescricaoItem());
	texto_descricao_item->SetVisibility(item->ObterDescricaoItem().IsEmpty()
		? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	if (GetWorld())
		GetWorld()->GetTimerManager().SetTimer(timer_nome_item, this, &UHUDJogador::OcultarNomeItem, 2.0f, false);
}

void UHUDJogador::AtualizarInteracao(const FText &texto, const FVector2D &posicao_tela, bool visivel) {
	if (!texto_interacao || !slot_interacao) return;
	if (!visivel) {
		texto_interacao->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}
	texto_interacao->SetText(texto);
	slot_interacao->SetPosition(posicao_tela);
	texto_interacao->SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UHUDJogador::AtualizarMira(bool alvo_interativo, bool visivel) {
	const FLinearColor cor = alvo_interativo
		? FLinearColor(1.0f, 0.72f, 0.25f, 1.0f)
		: FLinearColor(0.92f, 0.90f, 0.82f, 0.9f);
	for (UBorder* segmento : elementos_mira) {
		if (!IsValid(segmento)) continue;
		segmento->SetBrushColor(cor);
		segmento->SetVisibility(visivel ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

void UHUDJogador::OcultarMensagemTemporaria() {
	if (texto_mensagem_temporaria)
		texto_mensagem_temporaria->SetVisibility(ESlateVisibility::Collapsed);
}

void UHUDJogador::MostrarMensagemTemporaria(const FText& mensagem, float duracao) {
	if (!texto_mensagem_temporaria || mensagem.IsEmpty())
		return;
	if (GetWorld())
		GetWorld()->GetTimerManager().ClearTimer(timer_mensagem_temporaria);
	texto_mensagem_temporaria->SetText(mensagem);
	texto_mensagem_temporaria->SetVisibility(ESlateVisibility::HitTestInvisible);
	if (GetWorld() && duracao > 0.0f)
		GetWorld()->GetTimerManager().SetTimer(timer_mensagem_temporaria, this, &UHUDJogador::OcultarMensagemTemporaria, duracao, false);
}
