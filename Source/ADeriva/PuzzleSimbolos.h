// Essa é a classe do puzzle dos cinco símbolos na parede do quinto quarto.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzleSimbolos.generated.h"

class ASimbolo;
UCLASS()
class ADERIVA_API APuzzleSimbolos : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Puzzle")
	TArray<AActor*> ordem_correta;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Puzzle")
	TArray<AActor*> ordem_selecionada;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Puzzle")
	bool bJaResolvido;
public:
	APuzzleSimbolos();
	void BeginPlay() override;
	UFUNCTION()
	void AoSimboloSelecionado(ASimbolo *simbolo);
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void ReiniciarSelecao();
};