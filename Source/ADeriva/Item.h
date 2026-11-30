// Essa classe representa os itens que o jogador pode coletar no inventário.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

class AJogador;
class UStaticMeshComponent;
UCLASS()
class ADERIVA_API AItem : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Chave")
	UStaticMeshComponent *mesh;
public:
	AItem() = default;
	UFUNCTION(BlueprintCallable, Category = "Item")
	virtual void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) {}
};