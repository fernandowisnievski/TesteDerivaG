// Essa é a classe do puzzle da piscina.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzlePiscina.generated.h"

UCLASS()
class ADERIVA_API APuzzlePiscina : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bPiscinaCheia;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bPilhaLiberada;

	// Guarda as quatro peças acionadas na tentativa atual.
	TArray<FName> sequenciaAtual;
public:
	APuzzlePiscina();
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void EncherPiscina();

	// Retorna uma mensagem somente quando uma tentativa de quatro interações termina.
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	FText RegistrarInteracao(AActor* peca);

	UFUNCTION(BlueprintPure, Category = "Puzzle")
	bool EstaResolvido() const { return bResolvido; }
};
