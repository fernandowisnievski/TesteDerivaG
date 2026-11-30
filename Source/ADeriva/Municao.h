// Essa é a classe da munição.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Municao.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AMunicao : public AItem {
	GENERATED_BODY()
public:
	AMunicao();
	void BeginPlay() override;
<<<<<<< HEAD:Source/ADeriva/Municao.h
	void UsarItem(AActor *ator = nullptr) override;
=======
	UFUNCTION(BlueprintCallable, Category = "Municao")
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/Municao.h
};