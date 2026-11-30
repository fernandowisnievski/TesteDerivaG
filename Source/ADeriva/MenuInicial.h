// Essa é a classe do menu inicial do jogo.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MenuInicial.generated.h"

UCLASS()
class ADERIVA_API UMenuInicial : public UUserWidget {
	GENERATED_BODY()
protected:
UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Dados do Jogo")
	bool bPodeContinuar;
public:
	UMenuInicial(const FObjectInitializer& object_initializer);
	UFUNCTION(BlueprintCallable, Category = "Menu Inicial")
	void IniciarJogo();
	UFUNCTION(BlueprintCallable, Category = "Menu Inicial")
	void ContinuarJogo();
	UFUNCTION(BlueprintCallable, Category = "Menu Inicial")
	void AbrirMenuOpcoes(); // Deixei como possibilidade, mas não sei se vai ser viavel implementar.
	UFUNCTION(BlueprintCallable, Category = "Menu Inicial")
	void SairDoJogo();
};