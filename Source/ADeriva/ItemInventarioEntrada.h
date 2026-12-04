// Entrada clicável de um item na lista do inventário.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item.h"
#include "ItemInventarioEntrada.generated.h"

class UButton;
class UTextBlock;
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
	UTextBlock *texto_nome = nullptr;

	virtual void NativeOnInitialized() override;

	UFUNCTION()
	void AoClicar();

public:
	void Configurar(AItem *item_atual, UTelaInventario *tela);
};