// Essa é a classe do puzzle do chão quadriculado do quarto trancado.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzleChaoQuadriculado.generated.h"

class AQuadradoQuadriculado;
UCLASS()
class ADERIVA_API APuzzleChaoQuadriculado : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	TArray<FIntPoint> sequencia_correta;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	TArray<FIntPoint> sequencia_pisada;
public:
	APuzzleChaoQuadriculado();
	void BeginPlay() override;
	UFUNCTION()
	void AoQuadradoPisado(AQuadradoQuadriculado *quadrado, int32 linha, int32 coluna);
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void ReiniciarSequencia();
};