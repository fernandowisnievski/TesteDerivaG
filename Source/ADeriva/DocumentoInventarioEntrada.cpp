#include "DocumentoInventarioEntrada.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Documento.h"
#include "TelaInventario.h"

void UDocumentoInventarioEntrada::NativeOnInitialized() {
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget)
		return;

	botao = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("BotaoDocumento"));
	if (!botao)
		return;

	WidgetTree->RootWidget = botao;
	botao->SetBackgroundColor(FLinearColor(0.12f, 0.15f, 0.17f, 1.0f));
	botao->OnClicked.AddDynamic(this, &UDocumentoInventarioEntrada::AoClicar);
}

void UDocumentoInventarioEntrada::Configurar(ADocumento *documento_atual, UTelaInventario *tela) {
	documento = documento_atual;
	tela_inventario = tela;

	if (!botao || !IsValid(documento))
		return;

	UTextBlock *texto = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TituloDocumento"));
	texto->SetText(documento->ObterTitulo());
	texto->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.86f, 0.78f, 1.0f)));
	texto->SetAutoWrapText(true);
	botao->SetContent(texto);
}

void UDocumentoInventarioEntrada::AoClicar() {
	if (IsValid(tela_inventario) && IsValid(documento))
		tela_inventario->SelecionarDocumento(documento);
}
