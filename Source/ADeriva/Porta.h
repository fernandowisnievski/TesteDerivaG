// Essa classe representa as Portas do jogo.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Porta.generated.h"

class UStaticMeshComponent;
class AChave;
UCLASS()
// Por enquanto a API do projeto vai ser ADERIVA_API, mas depois vou mudar bem certinho.
class ADERIVA_API APorta : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta")
	AChave *chave;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
	bool bTrancada;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta")
	UStaticMeshComponent *mesh;
public:
	APorta();
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void BeginPlay() override;
	// Não sei se vou implementar ainda. Vou deixar só por precaução.
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Abrir(AItem *item_segurado);
	UFUNCTION(BlueprintCallable, Category = "Porta")
	bool Destrancada();
};