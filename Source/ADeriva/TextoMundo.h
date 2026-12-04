// Widget simples usado como textura dinâmica para textos em documentos e placas.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TextoMundo.generated.h"

class UCanvasPanel;
class UTextBlock;
class UFont;

UCLASS()
class ADERIVA_API UTextoMundo : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	UCanvasPanel* painel;

	UPROPERTY()
	UTextBlock* bloco_texto;

	virtual void NativeConstruct() override;

public:
	UFUNCTION(BlueprintCallable, Category = "Texto no Mundo")
	void ConfigurarTexto(const FText& novo_texto, UFont* fonte, int32 tamanho_fonte, const FLinearColor& cor, bool centralizar);
};
