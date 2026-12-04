// Implementação do widget que é renderizado na superfície de documentos e placas.
#include "TextoMundo.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Engine/Font.h"
#include "Fonts/SlateFontInfo.h"

void UTextoMundo::NativeConstruct()
{
	Super::NativeConstruct();

	if (!painel)
	{
		painel = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("PainelTexto"));
		WidgetTree->RootWidget = painel;
	}

	if (painel && !bloco_texto)
	{
		bloco_texto = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoDocumento"));
		UCanvasPanelSlot* slot = painel->AddChildToCanvas(bloco_texto);
		if (slot)
		{
			slot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
			slot->SetOffsets(FMargin(18.0f, 18.0f, 18.0f, 18.0f));
		}
		bloco_texto->SetAutoWrapText(true);
		bloco_texto->SetJustification(ETextJustify::Left);
	}
}

void UTextoMundo::ConfigurarTexto(const FText& novo_texto, UFont* fonte, int32 tamanho_fonte, const FLinearColor& cor, bool centralizar)
{
	if (!bloco_texto)
		NativeConstruct();

	if (!bloco_texto)
		return;

	bloco_texto->SetText(novo_texto);
	bloco_texto->SetColorAndOpacity(FSlateColor(cor));
	bloco_texto->SetJustification(centralizar ? ETextJustify::Center : ETextJustify::Left);

	if (fonte)
		bloco_texto->SetFont(FSlateFontInfo(fonte, FMath::Max(8, tamanho_fonte)));
}
