// Essa é a classe da lanterna.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Lanterna.generated.h"

class USpotLightComponent;
class AJogador;
UCLASS()
class ADERIVA_API ALanterna : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lanterna")
	bool bLigada;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lanterna")
	USpotLightComponent *spot_light;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lanterna")
	float energia;
public:
	ALanterna();
	virtual void BeginPlay() override;
	void Tick(float delta_time) override;
	virtual void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
	void Carregar();
};