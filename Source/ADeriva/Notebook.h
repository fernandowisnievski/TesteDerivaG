// Essa é a classe do notebook.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Notebook.generated.h"

class UStaticMeshComponent;
UCLASS()
class ADERIVA_API ANotebook : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Notebook")
	FName senha;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Notebook")
	bool bBloqueado;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Notebook")
	UStaticMeshComponent *mesh;
public:
	ANotebook();
	UFUNCTION(BlueprintCallable, Category = "Notebook")
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Notebook")
	bool VerificarSenha(FName senha_digitada);
};