// Essa é a classe da interface dos Documentos.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InterfaceDocumento.generated.h"

class UTextBlock;
class UImage;
class UTexture2D;
UCLASS()
class ADERIVA_API UInterfaceDocumento : public UUserWidget {
	GENERATED_BODY()
protected:
	UPROPERTY()
	UTextBlock *titulo_documento;
	UPROPERTY()
	UTextBlock *texto_documento;
	UPROPERTY()
	UImage *imagem_documento;
public:
	void NativeOnInitialized() override;
	void ConfigurarDocumento(FText titulo, FText texto, UTexture2D *imagem);
	UFUNCTION(BlueprintCallable, Category = "Documento")
	void Fechar();
};