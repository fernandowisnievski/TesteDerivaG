// Essa é só a classe de gatilho pro boneco falar.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Boneco.h"
#include "BonecoTrigger.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class ADERIVA_API ABonecoTrigger : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BonecoTrigger")
	UBoxComponent *trigger_box;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BonecoTrigger")
	UStaticMeshComponent *mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BonecoTrigger")
	ABoneco *boneco;
	bool bJaFalou;
public:
	ABonecoTrigger();
	UFUNCTION(BlueprintCallable, Category = "BonecoTrigger")
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "BonecoTrigger")
	void OnOverlapBegin(UPrimitiveComponent *overlapped_comp, AActor *other_actor, UPrimitiveComponent *other_comp, int32 other_body_index, bool bFromSweep, const FHitResult &sweep_result);
};