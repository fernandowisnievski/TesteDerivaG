// Essa é a classe do puzzle final do ritual no quarto do andar inferior.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "Item.h"
#include "PuzzleRitual.generated.h"

class AVela;
UCLASS()
class ADERIVA_API APuzzleRitual : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 cont_velas_molhadas;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 cont_velas_acesas;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	bool bJogadorNoCentro;
	UPROPERTY()
	TArray<AVela *> ListaVelasMolhadas;
	UPROPERTY()
	TArray<AVela *> ListaVelasAcesas;
public:
	APuzzleRitual();
	void BeginPlay() override;
	UFUNCTION()
	void AoEstadoDaVelaAlterar(AVela *vela_alterada, bool bMolhada, bool bAcesa);
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void PosicionarNoCentro();
};