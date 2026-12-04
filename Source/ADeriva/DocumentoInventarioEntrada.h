// Entrada clicável de um documento na aba de documentos.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DocumentoInventarioEntrada.generated.h"

class ADocumento;
class UTelaInventario;
class UButton;

UCLASS()
class ADERIVA_API UDocumentoInventarioEntrada : public UUserWidget {
	GENERATED_BODY()

protected:
	UPROPERTY(Transient)
	ADocumento *documento = nullptr;

	UPROPERTY(Transient)
	UTelaInventario *tela_inventario = nullptr;

	UPROPERTY(Transient)
	UButton *botao = nullptr;

	virtual void NativeOnInitialized() override;

	UFUNCTION()
	void AoClicar();

public:
	void Configurar(ADocumento *documento_atual, UTelaInventario *tela);
};
