#include "ItemInventarioEntrada.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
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

	texto_nome = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("NomeItem"));
	if (texto_nome) {
		texto_nome->SetText(FText::FromString(TEXT("Item")));
		texto_nome->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.92f, 0.88f, 1.0f)));
		texto_nome->SetJustification(ETextJustify::Left);
		botao->AddChild(texto_nome);
	}
}

void UItemInventarioEntrada::Configurar(AItem *item_atual, UTelaInventario *tela) {
	item = item_atual;
	tela_inventario = tela;

	if (texto_nome)
		texto_nome->SetText(IsValid(item) ? item->ObterNomeItem() : FText::FromString(TEXT("Item inválido")));
}

void UItemInventarioEntrada::AoClicar() {
	if (IsValid(tela_inventario) && IsValid(item))
		tela_inventario->SelecionarItem(item);
}