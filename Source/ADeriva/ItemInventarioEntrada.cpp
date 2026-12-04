#include "ItemInventarioEntrada.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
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

	UTextBlock *nome = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("NomeItem"));
	nome->SetText(item->ObterNomeItem());
	nome->SetColorAndOpacity(FSlateColor(FLinearColor(0.90f, 0.88f, 0.80f, 1.0f)));
	nome->SetJustification(ETextJustify::Center);
	nome->SetAutoWrapText(true);

	USizeBox *tamanho = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("TamanhoEntrada"));
	tamanho->SetWidthOverride(84.0f);
	tamanho->SetHeightOverride(84.0f);
	tamanho->SetContent(nome);
	botao->SetContent(tamanho);
}

void UItemInventarioEntrada::AoClicar() {
	if (IsValid(tela_inventario) && IsValid(item))
		tela_inventario->SelecionarItem(item);
}
