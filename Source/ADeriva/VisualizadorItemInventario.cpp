#include "VisualizadorItemInventario.h"

#include "Components/PointLightComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"

AVisualizadorItemInventario::AVisualizadorItemInventario() {
	PrimaryActorTick.bCanEverTick = true;

	raiz = CreateDefaultSubobject<USceneComponent>(TEXT("RaizVisualizador"));
	RootComponent = raiz;

	malha_visualizada = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MalhaVisualizada"));
	malha_visualizada->SetupAttachment(raiz);
	malha_visualizada->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	malha_visualizada->SetCastShadow(false);

	malha_esqueletica_visualizada = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MalhaEsqueleticaVisualizada"));
	malha_esqueletica_visualizada->SetupAttachment(raiz);
	malha_esqueletica_visualizada->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	malha_esqueletica_visualizada->SetCastShadow(false);
	malha_esqueletica_visualizada->SetSimulatePhysics(false);

	luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("LuzVisualizador"));
	luz->SetupAttachment(raiz);
	luz->SetRelativeLocation(FVector(100.0f, 30.0f, 110.0f));
	luz->SetIntensity(12000.0f);
	luz->SetAttenuationRadius(700.0f);
	luz->SetLightColor(FLinearColor(1.0f, 0.90f, 0.76f));

	captura = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("CapturaVisualizador"));
	captura->SetupAttachment(raiz);
	captura->SetRelativeLocation(FVector(300.0f, 0.0f, 0.0f));
	captura->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	captura->ProjectionType = ECameraProjectionMode::Orthographic;
	captura->OrthoWidth = 240.0f;
	captura->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
	captura->bCaptureEveryFrame = true;
	captura->bCaptureOnMovement = true;
	captura->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
	captura->ShowOnlyComponent(malha_visualizada);
	captura->ShowOnlyComponent(malha_esqueletica_visualizada);
}

void AVisualizadorItemInventario::Configurar(UStaticMeshComponent *malha_origem, UTextureRenderTarget2D *destino, bool rotacionar) {
	if (!malha_origem || !malha_origem->GetStaticMesh() || !destino)
		return;

	bRotacionar = rotacionar;
	PrimaryActorTick.SetTickFunctionEnable(bRotacionar);
	captura->bCaptureEveryFrame = rotacionar;

	malha_esqueletica_visualizada->SetVisibility(false);
	malha_visualizada->SetVisibility(true);
	malha_visualizada->SetStaticMesh(malha_origem->GetStaticMesh());
	malha_visualizada->SetRelativeRotation(FRotator::ZeroRotator);
	malha_visualizada->SetRelativeScale3D(FVector(1.0f));
	malha_visualizada->SetRelativeLocation(FVector::ZeroVector);

	for (int32 indice = 0; indice < malha_origem->GetNumMaterials(); ++indice)
		malha_visualizada->SetMaterial(indice, malha_origem->GetMaterial(indice));

	const FBoxSphereBounds limites = malha_origem->GetStaticMesh()->GetBounds();
	const float maior_dimensao = limites.BoxExtent.GetAbsMax() * 2.0f;
	const float escala = maior_dimensao > KINDA_SMALL_NUMBER ? 110.0f / maior_dimensao : 1.0f;
	malha_visualizada->SetRelativeScale3D(FVector(escala));
	malha_visualizada->SetRelativeLocation(-limites.Origin * escala);

	captura->TextureTarget = destino;
	captura->CaptureScene();
}

void AVisualizadorItemInventario::Configurar(USkeletalMeshComponent *malha_origem, UTextureRenderTarget2D *destino, bool rotacionar) {
	if (!malha_origem || !malha_origem->GetSkeletalMesh() || !destino)
		return;

	bRotacionar = rotacionar;
	PrimaryActorTick.SetTickFunctionEnable(bRotacionar);
	captura->bCaptureEveryFrame = rotacionar;

	malha_visualizada->SetVisibility(false);
	malha_esqueletica_visualizada->SetVisibility(true);
	malha_esqueletica_visualizada->SetSkeletalMesh(malha_origem->GetSkeletalMesh());
	malha_esqueletica_visualizada->SetRelativeRotation(FRotator::ZeroRotator);
	malha_esqueletica_visualizada->SetRelativeScale3D(FVector(1.0f));
	malha_esqueletica_visualizada->SetRelativeLocation(FVector::ZeroVector);

	for (int32 indice = 0; indice < malha_origem->GetNumMaterials(); ++indice)
		malha_esqueletica_visualizada->SetMaterial(indice, malha_origem->GetMaterial(indice));

	const FBoxSphereBounds limites = malha_origem->GetSkeletalMesh()->GetBounds();
	const float maior_dimensao = limites.BoxExtent.GetAbsMax() * 2.0f;
	const float escala = maior_dimensao > KINDA_SMALL_NUMBER ? 110.0f / maior_dimensao : 1.0f;
	malha_esqueletica_visualizada->SetRelativeScale3D(FVector(escala));
	malha_esqueletica_visualizada->SetRelativeLocation(-limites.Origin * escala);

	captura->TextureTarget = destino;
	captura->CaptureScene();
}

void AVisualizadorItemInventario::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);
	if (!bRotacionar)
		return;

	const FRotator rotacao(0.0f, 18.0f * DeltaSeconds, 0.0f);
	if (malha_visualizada && malha_visualizada->IsVisible() && malha_visualizada->GetStaticMesh())
		malha_visualizada->AddLocalRotation(rotacao);
	else if (malha_esqueletica_visualizada && malha_esqueletica_visualizada->IsVisible() && malha_esqueletica_visualizada->GetSkeletalMesh())
		malha_esqueletica_visualizada->AddLocalRotation(rotacao);
}
