// Classe das garrafas utilizadas no puzzle das mesas.
#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "Garrafa.generated.h"

class USkeletalMeshComponent;

UCLASS()
class ADERIVA_API AGarrafa : public AItem
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Garrafa|Componentes")
	USkeletalMeshComponent* malha_esqueletica;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Garrafa|Aparência")
	FLinearColor cor_garrafa = FLinearColor::White;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Garrafa|Aparência")
	FName parametro_cor = FName(TEXT("Param"));

	void AtualizarCorMateriais();

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

public:
	AGarrafa();

	UFUNCTION(BlueprintCallable, Category = "Garrafa|Aparência")
	void DefinirCorGarrafa(const FLinearColor& nova_cor);

	UFUNCTION(BlueprintPure, Category = "Garrafa|Aparência")
	FLinearColor ObterCorGarrafa() const { return cor_garrafa; }

	UFUNCTION(BlueprintPure, Category = "Garrafa|Componentes")
	USkeletalMeshComponent* ObterMalhaEsqueletica() const { return malha_esqueletica; }
};
