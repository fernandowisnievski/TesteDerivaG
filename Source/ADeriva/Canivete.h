// Classe do canivete.
#pragma once
#include "CoreMinimal.h"
#include "Arma.h"
#include "Canivete.generated.h"

class AJogador;

UCLASS()
class ADERIVA_API ACanivete : public AArma {
	GENERATED_BODY()
public:
	ACanivete();

	UFUNCTION(BlueprintCallable, Category = "Arma")
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};