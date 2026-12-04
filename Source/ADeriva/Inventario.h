// Classe que representa o inventário do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Item.h"

class ADocumento;
#include "Inventario.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ADERIVA_API UInventario : public UActorComponent {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventário")
	AItem *item_na_mao;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventário")
	TArray<AItem *> itens;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventário|Documentos")
	TArray<ADocumento *> documentos;

public:
	UInventario();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void AdicionarItem(AItem *item);

	UFUNCTION(BlueprintCallable, Category = "Inventário|Documentos") void AdicionarDocumento(ADocumento *documento);
	UFUNCTION(BlueprintPure, Category = "Inventário|Documentos") const TArray<ADocumento *> &ObterDocumentos() const;
	UFUNCTION(BlueprintPure, Category = "Inventário|Documentos") bool PossuiDocumento(const ADocumento *documento) const;

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void TrocarItemMao(AItem *item);

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void DroparItem(AItem *item);

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void RemoverItem(AItem *item);

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	AItem *ObterItemNaMao() const;

	UFUNCTION(BlueprintPure, Category = "Inventário")
	bool PossuiItem(const AItem *item) const;

	const TArray<AItem *> &ObterItens() const;

	template <typename TipoObjeto>
	TipoObjeto *ObterItemPorTipo() {
		for (AItem *item : itens) {
			if (TipoObjeto *objeto = Cast<TipoObjeto>(item))
				return objeto;
		}
		return nullptr;
	}
};
