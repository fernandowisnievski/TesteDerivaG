// Essa é a classe do menu de pausa.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MenuPausa.generated.h"

class UMenuInicial;
UCLASS()
class ADERIVA_API UMenuPausa : public UUserWidget {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MenuPausa")
	TSubclassOf<UMenuInicial> classe_menu_inicial;
public:
	UMenuPausa(const FObjectInitializer& object_initializer);
	UFUNCTION(BlueprintCallable, Category = "MenuPausa")
	void RetomarJogo();
	UFUNCTION(BlueprintCallable, Category = "MenuPausa")
	void AbrirOpcoes();
	UFUNCTION(BlueprintCallable, Category = "MenuPausa")
	void VoltarMenuInicial();
UFUNCTION(BlueprintCallable, Category = "MenuPausa")
	void Sair();
};