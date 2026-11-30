// Essa classe representa a mobília do navio.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Moveis.generated.h"

class UStaticMeshComponent;
UCLASS()
class ADERIVA_API AMoveis : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Moveis")
	UStaticMeshComponent *mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Moveis")
	bool bEscondeJogador;
public:
	AMoveis();
	UFUNCTION(BlueprintCallable, Category = "Moveis")
	virtual void BeginPlay() override;
	bool PodeEsconderJogador() const;
};