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
public:
	APuzzlePiscina();
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void EncherPiscina();
};