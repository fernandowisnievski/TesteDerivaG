// Essa classe representa os copos com água  e base.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Copo.generated.h"

class UMaterialInterface;
UCLASS()
class ADERIVA_API ACopo : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Copo")
	bool bEhBase;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Copo")
	bool bTemFenol;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Copo")
	UMaterialInterface *rosa;
public:
	ACopo();
	UFUNCTION(BlueprintCallable, Category = "Copo")
	void Misturar();
	UFUNCTION(BlueprintCallable, Category = "Copo")
	bool EhBase() const;
	UFUNCTION(BlueprintCallable, Category = "Copo")
	bool TemFenol() const;
};