// Essa é a classe da tela do inventário do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item.h"
#include "TelaInventario.generated.h"

class ADocumento;
class UInventario;
UCLASS()
class ADERIVA_API UTelaInventario : public UUserWidget {
	GENERATED_BODY()
protected:
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventário")
	UInventario *inventario;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventário")
	ADocumento *documento_aberto;
public:
<<<<<<< HEAD:Source/ADeriva/TelaInventario.h
	UTelaInventario(const FObjectInitializer &ObjectInitializer);
	UFUNCTION(BlueprintCallable, Category = "Inventario")
	void AbrirInventario(UInventario* InventarioAtual);
	UFUNCTION(BlueprintCallable, Category = "Inventario")
=======
	UTelaInventario(const FObjectInitializer &object_initializer);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void AbrirInventario(UInventario *inventario);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/TelaInventario.h
	void FecharInventario();
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void AbrirDocumento(ADocumento *documento);
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void FecharDocumento();
	UFUNCTION(BlueprintCallable, Category = "Inventário")
	TArray<AItem *> ObterItens() const;
};