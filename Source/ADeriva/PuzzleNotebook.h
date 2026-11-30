// Essa é a classe do puzzle do notebook bloqueado por senha.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzleNotebook.generated.h"

UCLASS()
class ADERIVA_API APuzzleNotebook : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	FName senha;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Puzzle")
	bool bBloqueado;
public:
	APuzzleNotebook();
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	bool VerificarSenha(FName senha_digitada);
};