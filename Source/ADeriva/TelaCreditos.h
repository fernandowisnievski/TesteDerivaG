// Essa é a tela de créditos do jogo.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TelaCreditos.generated.h"

UCLASS()
class ADERIVA_API UTelaCreditos : public UUserWidget {
	GENERATED_BODY()
public:
	UTelaCreditos(const FObjectInitializer& object_initializer);
	UFUNCTION(BlueprintCallable, Category = "TelaCreditos")
	void MostrarCreditos();
	UFUNCTION(BlueprintCallable, Category = "TelaCreditos")
	void Pular();
};