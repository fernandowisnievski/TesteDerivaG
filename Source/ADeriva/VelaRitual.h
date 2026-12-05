// Classe que representa um conjunto de velas do ritual.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelaRitual.generated.h"

class AVelaRitual;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FEstadoDaVelaRitualAlterado, AVelaRitual*, vela_alterada, bool, bMolhada, bool, bAcesa);

UCLASS()
class ADERIVA_API AVelaRitual : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vela Ritual")
	bool bMolhada;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vela Ritual")
	bool bAcesa;

public:
	UPROPERTY(BlueprintAssignable, Category = "Vela Ritual")
	FEstadoDaVelaRitualAlterado ao_estado_alterar;

	AVelaRitual();

	UFUNCTION(BlueprintCallable, Category = "Vela Ritual")
	bool Molhar();

	UFUNCTION(BlueprintCallable, Category = "Vela Ritual")
	bool Acender();

	UFUNCTION(BlueprintPure, Category = "Vela Ritual")
	bool EstaMolhada() const;

	UFUNCTION(BlueprintPure, Category = "Vela Ritual")
	bool EstaAcesa() const;
};
