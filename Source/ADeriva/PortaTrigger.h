// Essa classe serve para detectar se uma porta está ou não trancada e ativar a rotação.
// Eu basicamente copiei do pdf que o professor me mandou, depois a gente ajusta.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "porta.h"
#include "PortaTrigger.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
UCLASS()
class ADERIVA_API APortaTrigger : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent *porta_mesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Trigger")
	UBoxComponent *trigger_box;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta")
	APorta *porta;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta")
	FRotator porta_delta_rotation = FRotator(0.f, 90.f, 0.f);
	bool bPortaAberta;
	virtual void BeginPlay() override;
	UFUNCTION()
	void OnTriggerBeginOverlap(
		UPrimitiveComponent *overlapped_component,
		AActor *other_actor,
		UPrimitiveComponent *other_comp,
		int32 other_body_index,
		bool bFromSweep,
		const FHitResult& sweep_result);
public:
	APortaTrigger();
};