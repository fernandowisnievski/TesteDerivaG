// Ator auxiliar que renderiza a malha de um item para a tela do inventário.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VisualizadorItemInventario.generated.h"

class UPointLightComponent;
class USceneCaptureComponent2D;
class UStaticMeshComponent;
class UStaticMesh;
class UTextureRenderTarget2D;

UCLASS()
class ADERIVA_API AVisualizadorItemInventario : public AActor {
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, Category = "Visualização")
	USceneComponent *raiz;

	UPROPERTY(VisibleAnywhere, Category = "Visualização")
	UStaticMeshComponent *malha_visualizada;

	UPROPERTY(VisibleAnywhere, Category = "Visualização")
	USceneCaptureComponent2D *captura;

	UPROPERTY(VisibleAnywhere, Category = "Visualização")
	UPointLightComponent *luz;

public:
	AVisualizadorItemInventario();

	virtual void Tick(float DeltaSeconds) override;

	void Configurar(UStaticMeshComponent *malha_origem, UTextureRenderTarget2D *destino);
};
