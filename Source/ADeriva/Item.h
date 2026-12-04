// Essa classe representa os itens que o jogador pode coletar no inventário.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

class AJogador;
class UStaticMeshComponent;
class UTexture2D;

UCLASS()
class ADERIVA_API AItem : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Apresentação")
	UStaticMeshComponent *mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Apresentação")
	UTexture2D *icone_inventario = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Inventário")
	bool bPodeEquiparNaMao = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Apresentação")
	FText nome_item;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Apresentação", meta = (MultiLine = "true"))
	FText descricao_item;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item|Apresentação")
	FTransform transform_na_mao = FTransform::Identity;

public:
	AItem() = default;

	UFUNCTION(BlueprintCallable, Category = "Item")
	virtual void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) {}

	UFUNCTION(BlueprintPure, Category = "Item")
	UTexture2D *ObterIconeInventario() const { return icone_inventario; }

	UFUNCTION(BlueprintPure, Category = "Item|Apresentação")
	UStaticMeshComponent *ObterMalhaItem() const { return mesh; }

	UFUNCTION(BlueprintPure, Category = "Item|Inventário")
	bool PodeEquiparNaMao() const { return bPodeEquiparNaMao; }

	UFUNCTION(BlueprintPure, Category = "Item")
	FText ObterNomeItem() const {
		return nome_item.IsEmpty() ? GetClass()->GetDisplayNameText() : nome_item;
	}

	UFUNCTION(BlueprintPure, Category = "Item")
	FText ObterDescricaoItem() const {
		return descricao_item;
	}

	UFUNCTION(BlueprintPure, Category = "Item")
	FTransform ObterTransformNaMao() const {
		return transform_na_mao;
	}
};
