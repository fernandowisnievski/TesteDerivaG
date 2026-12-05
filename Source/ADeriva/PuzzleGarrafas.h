// Controla a resolução conjunta das seis mesas e garrafas.
#pragma once

#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzleGarrafas.generated.h"

class AMesaGarrafas;

UCLASS()
class ADERIVA_API APuzzleGarrafas : public APuzzles
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Puzzle|Mesas")
	TArray<AMesaGarrafas*> mesas;

	void LocalizarMesas();

public:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void RegistrarAlteracaoMesa();

	UFUNCTION(BlueprintPure, Category = "Puzzle")
	bool EstaResolvido() const { return bResolvido; }
};
