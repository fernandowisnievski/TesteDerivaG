// Essa é a classe que serve como gatilho para resolução de puzzles.
// Ela é responsável por ativar os eventos que fazem parte do puzzle e também para verificar se o puzzle foi resolvido ou não.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Puzzles.generated.h"

UCLASS()
class ADERIVA_API APuzzles : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Puzzle")
	bool bResolvido;
public:
	APuzzles();
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	virtual void BeginPlay() override;
};