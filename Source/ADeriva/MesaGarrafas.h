// Mesa interativa do puzzle das seis garrafas.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MesaGarrafas.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USceneComponent;
class UInventario;
class AGarrafa;

UCLASS()
class ADERIVA_API AMesaGarrafas : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesa|Componentes")
	USceneComponent* raiz;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesa|Componentes")
	UStaticMeshComponent* malha_mesa;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesa|Componentes")
	UBoxComponent* area_interacao;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesa|Componentes")
	USceneComponent* ponto_garrafa;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mesa|Puzzle")
	FLinearColor cor_toalha = FLinearColor::White;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Mesa|Puzzle")
	AGarrafa* garrafa_colocada;

	bool bInteracaoBloqueada;

public:
	AMesaGarrafas();

	UFUNCTION(BlueprintCallable, Category = "Mesa")
	bool Interagir(UInventario* inventario);

	UFUNCTION(BlueprintPure, Category = "Mesa")
	bool EstaOcupada() const { return IsValid(garrafa_colocada); }

	UFUNCTION(BlueprintPure, Category = "Mesa")
	bool EstaBloqueada() const { return bInteracaoBloqueada; }

	UFUNCTION(BlueprintPure, Category = "Mesa")
	bool PodeColocarGarrafa(UInventario* inventario) const;

	UFUNCTION(BlueprintPure, Category = "Mesa")
	FLinearColor ObterCorToalha() const { return cor_toalha; }

	UFUNCTION(BlueprintPure, Category = "Mesa")
	AGarrafa* ObterGarrafaColocada() const { return garrafa_colocada; }

	void BloquearInteracao();
};
