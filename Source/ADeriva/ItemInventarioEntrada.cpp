#include "ItemInventarioEntrada.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "TelaInventario.h"

void UItemInventarioEntrada::NativeOnInitialized() {
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget)
		return;

	botao = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("BotaoItem"));
	if (!botao)
		return;

	WidgetTree->RootWidget = botao;
	botao->SetBackgroundColor(FLinearColor(0.12f, 0.15f, 0.17f, 1.0f));
	botao->OnClicked.AddDynamic(this, &UItemInventarioEntrada::AoClicar);
}

void UItemInventarioEntrada::Configurar(AItem *item_atual, UTelaInventario *tela) {
	item = item_atual;
	tela_inventario = tela;

	if (!botao || !IsValid(item))
		return;

	UTexture2D *icone = item->ObterIconeInventario();
	if (icone) {
		UImage *imagem = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("ImagemItem"));
		imagem->SetBrushFromTexture(icone, true);
		USizeBox *tamanho = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("TamanhoIcone"));
		tamanho->SetWidthOverride(84.0f);
		tamanho->SetHeightOverride(84.0f);
		tamanho->SetContent(imagem);
		botao->SetContent(tamanho);
	} else {
		UTextBlock *alternativa = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("IconeAusente"));
		alternativa->SetText(FText::FromString(TEXT("?")));
		alternativa->SetColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.85f, 0.82f, 1.0f)));
		alternativa->SetJustification(ETextJustify::Center);
		botao->SetContent(alternativa);
	}
}

void UItemInventarioEntrada::AoClicar() {
	if (IsValid(tela_inventario) && IsValid(item))
		tela_inventario->SelecionarItem(item);
}