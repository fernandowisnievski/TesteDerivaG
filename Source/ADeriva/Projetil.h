// Essa é a classe do projétil da espingarda.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projetil.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class ADERIVA_API AProjetil : public AActor {
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projetil", meta = (AllowPrivateAccess = "true"))
	float dano;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projetil", meta = (AllowPrivateAccess = "true"))
	float velocidade;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projetil", meta = (AllowPrivateAccess = "true"))
	USphereComponent *colisao;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projetil", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent *mesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projetil", meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent *movimento;
public:
	AProjetil();
	UFUNCTION(BlueprintCallable, Category = "Projetil")
	void Disparar(FVector direcao, float novo_dano);
	void NotifyActorBeginOverlap(AActor *ator) override;
};