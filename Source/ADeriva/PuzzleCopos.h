// Essa é a classe do puzzle dos dois copos transparentes e da fenolftaleína.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "Item.h"
#include "PuzzleCopos.generated.h"

class ACopo;
UCLASS()
class ADERIVA_API APuzzleCopos : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bAguaNormalBebida;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bBaseRevelada;
public:
	APuzzleCopos();
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void RevelarBase(AItem *copo);
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void BeberAgua(AItem *copo);
};