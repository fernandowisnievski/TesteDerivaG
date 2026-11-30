// Essa é a tela da morte do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "tela_morte.generated.h"

class UMenuInicial;
UCLASS()
class ADERIVA_API UTelaMorte : public UUserWidget {
	GENERATED_BODY()
protected:
	FText mensagem;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TelaMorte")
	TSubclassOf<UMenuInicial> classe_menu_inicial;
public:
	UTelaMorte(const FObjectInitializer& object_initializer);
	UFUNCTION(BlueprintCallable, Category = "TelaMorte")
	void Renascer();
	UFUNCTION(BlueprintCallable, Category = "TelaMorte")
	void VoltarMenuInicial();
	UFUNCTION(BlueprintPure, Category = "TelaMorte")
	FText ObterMensagem() const;
};