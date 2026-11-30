	// Essa classe é daquele boneco mentiroso do quarto da água e da base.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Boneco.generated.h"

class UStaticMeshComponent;
UCLASS()
class ADERIVA_API ABoneco : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Boneco")
	UStaticMeshComponent *mesh_component;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boneco")
	bool bComeu;
public:
	ABoneco();
	UFUNCTION(BlueprintCallable, Category = "Boneco")
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Boneco")
	void Falar();
	UFUNCTION(BlueprintCallable, Category = "Boneco")
	void ReceberComida();
	UFUNCTION(BlueprintImplementableEvent, Category = "Boneco")
	void ExibirDialogo(const FText &mensagem);
};