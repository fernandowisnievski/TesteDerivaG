// Essa é a implementação da interface dos Documentos.
#include "InterfaceDocumento.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/VerticalBox.h"
#include "Blueprint/WidgetTree.h"

void UInterfaceDocumento::NativeOnInitialized() {
	Super::NativeOnInitialized();
	if (!WidgetTree)
		return;

	UVerticalBox *layout = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	WidgetTree->RootWidget = layout;
	titulo_documento = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	texto_documento = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	imagem_documento = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass());
	layout->AddChildToVerticalBox(titulo_documento);
	layout->AddChildToVerticalBox(texto_documento);
	layout->AddChildToVerticalBox(imagem_documento);
}

void UInterfaceDocumento::ConfigurarDocumento(FText titulo, FText texto, UTexture2D *imagem) {
	if (titulo_documento)
		titulo_documento->SetText(titulo);
	if (texto_documento)
		texto_documento->SetText(texto);
	if (imagem_documento)
		imagem_documento->SetBrushFromTexture(imagem);
}

void UInterfaceDocumento::Fechar() {
	RemoveFromParent();
}