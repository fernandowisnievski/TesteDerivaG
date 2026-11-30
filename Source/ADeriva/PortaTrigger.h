// Área de proximidade que disponibiliza uma porta para interação.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PortaTrigger.generated.h"

class APorta;
class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class ADERIVA_API APortaTrigger : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Trigger")
	UBoxComponent* trigger_box;

	// Selecione no Details a instância de APorta correspondente.
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta")
	APorta* porta;

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnTriggerBeginOverlap(
		UPrimitiveComponent* overlapped_component,
		AActor* other_actor,
		UPrimitiveComponent* other_comp,
		int32 other_body_index,
		bool bFromSweep,
		const FHitResult& sweep_result);

	UFUNCTION()
	void OnTriggerEndOverlap(
		UPrimitiveComponent* overlapped_component,
		AActor* other_actor,
		UPrimitiveComponent* other_comp,
		int32 other_body_index);

public:
	APortaTrigger();
};