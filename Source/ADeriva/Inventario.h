// Essa classe representa o inventário do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Item.h"
#include "inventario.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ADERIVA_API UInventario : public UActorComponent {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventário")
	AItem *item_na_mao;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventário")
	TArray<AItem *> itens; // A Unreal não aceita Array estático, aí vai ter que ficar assim mesmo.
// Podemos talvez colocar u limite, mas isso é discutível.
public:
	UInventario();
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void AdicionarItem(AItem *item);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void TrocarItemMao(AItem *item);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void DroparItem(AItem *item);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void RemoverItem(AItem *item);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	AItem *ObterItemNaMao() const;
	const TArray<AItem *> &ObterItens() const;
	template <typename TipoObjeto> TipoObjeto *ObterItemPorTipo() {
		for (AItem *item : itens) {
			TipoObjeto *objeto = Cast<TipoObjeto>(item);
			if (objeto)
				return objeto;
		}
		return nullptr;
	}
};