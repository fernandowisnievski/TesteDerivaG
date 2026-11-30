// Essa é a classe do puzzle de lavar os pratos sujos da sala de refeições.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzleLavagemPratos.generated.h"

class APrato;
UCLASS()
class ADERIVA_API APuzzleLavagemPratos : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 pratos_lavados;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 quantidade_pratos;
public:
	APuzzleLavagemPratos();
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void LavarPrato(APrato *prato);
};