// Entrada clicável de um item na grade do inventário.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item.h"
#include "ItemInventarioEntrada.generated.h"

class UButton;
class UTextBlock;
class UTextureRenderTarget2D;
class AVisualizadorItemInventario;
class UTelaInventario;

UCLASS()
class ADERIVA_API UItemInventarioEntrada : public UUserWidget {
	GENERATED_BODY()

protected:
	UPROPERTY(Transient)
	AItem *item = nullptr;

	UPROPERTY(Transient)
	UTelaInventario *tela_inventario = nullptr;

	UPROPERTY(Transient)
	UButton *botao = nullptr;

	UPROPERTY(Transient)
	UTextureRenderTarget2D *render_target_icone = nullptr;

	UPROPERTY(Transient)
	AVisualizadorItemInventario *visualizador_icone = nullptr;

	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION()
	void AoClicar();

public:
	void Configurar(AItem *item_atual, UTelaInventario *tela);
};
