// Essa é a classe do canivete.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Arma.h"
#include "Canivete.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API ACanivete : public AArma {
	GENERATED_BODY()
public:
	ACanivete();
<<<<<<< HEAD:Source/ADeriva/Canivete.h
	void UsarItem(AActor *ator = nullptr) override;
=======
	UFUNCTION(BlueprintCallable, Category = "Arma")
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/Canivete.h
};