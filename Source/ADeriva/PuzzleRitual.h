// Essa é a classe do puzzle final do ritual no quarto do andar inferior.
#pragma once
#include "CoreMinimal.h"
#include "Puzzles.h"
#include "PuzzleRitual.generated.h"

class AVelaRitual;
class UBoxComponent;
class UPrimitiveComponent;

UCLASS()
class ADERIVA_API APuzzleRitual : public APuzzles {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 cont_velas_molhadas;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 cont_velas_acesas;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Puzzle")
	bool bJogadorNoCentro;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Puzzle")
	UBoxComponent* trigger_centro;
	UPROPERTY()
	TArray<AVelaRitual*> ListaVelasMolhadas;
	UPROPERTY()
	TArray<AVelaRitual*> ListaVelasAcesas;
	UPROPERTY()
	TArray<AVelaRitual*> VelasDoRitual;

	UFUNCTION()
	void AoEntrarNoCentro(UPrimitiveComponent* ComponenteSobreposto, AActor* OutroAtor, UPrimitiveComponent* ComponenteOutroAtor, int32 IndiceOutro, bool bSweep, const FHitResult& Resultado);
	UFUNCTION()
	void AoSairDoCentro(UPrimitiveComponent* ComponenteSobreposto, AActor* OutroAtor, UPrimitiveComponent* ComponenteOutroAtor, int32 IndiceOutro);

	void AtualizarContagem();

public:
	APuzzleRitual();
	void BeginPlay() override;

	UFUNCTION()
	void AoEstadoDaVelaAlterar(AVelaRitual* vela_alterada, bool bMolhada, bool bAcesa);

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void PosicionarNoCentro();

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void SairDoCentro();

	UFUNCTION(BlueprintPure, Category = "Puzzle")
	bool PodeAcenderAgora() const;

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	bool TentarAcenderVela(AVelaRitual* vela);
};
