// Implementação dos documentos e placas com texto renderizado em um widget 3D.
#include "Documento.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "InterfaceDocumento.h"
#include "TextoMundo.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"

ADocumento::ADocumento() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DocumentoMesh"));
	RootComponent = mesh;
	componente_texto = CreateDefaultSubobject<UWidgetComponent>(TEXT("TextoNaSuperficie"));
	componente_texto->SetupAttachment(RootComponent);
	componente_texto->SetWidgetSpace(EWidgetSpace::World);
	componente_texto->SetWidgetClass(UTextoMundo::StaticClass());
	componente_texto->SetDrawSize(tamanho_area_texto);
	componente_texto->SetPivot(FVector2D(0.5f, 0.5f));
	componente_texto->SetTwoSided(true);
	componente_texto->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	componente_texto->SetBlendMode(EWidgetBlendMode::Transparent);
	interface_aberta = nullptr;
	bPodeEquiparNaMao = false;
}

// Executado também no Editor quando a instância ou suas propriedades são alteradas.
void ADocumento::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	AtualizarTextoNoMundo();
}

void ADocumento::BeginPlay()
{
	Super::BeginPlay();
	AtualizarTextoNoMundo();
}

void ADocumento::AtualizarTextoNoMundo()
{
	if (!componente_texto)
		return;

	componente_texto->SetRelativeLocation(deslocamento_texto);
	componente_texto->SetRelativeRotation(rotacao_texto);
	componente_texto->SetDrawSize(tamanho_area_texto);
	componente_texto->SetVisibility(!texto.IsEmpty(), true);
	componente_texto->InitWidget();

	if (UTextoMundo* widget_texto = Cast<UTextoMundo>(componente_texto->GetUserWidgetObject()))
		widget_texto->ConfigurarTexto(texto, fonte_escrita, tamanho_fonte, cor_escrita, bTextoCentralizado);
}

void ADocumento::UsarItem(AJogador *jogador, AActor *ator) {
	if (interface_aberta)
		interface_aberta->RemoveFromParent();

	UWorld *mundo = GetWorld();
	if (!mundo)
		return;

	APlayerController *controlador = mundo->GetFirstPlayerController();
	if (!controlador)
		return;

	UInterfaceDocumento *widget = CreateWidget<UInterfaceDocumento>(
		controlador, UInterfaceDocumento::StaticClass());
	if (!widget)
		return;

	interface_aberta = widget;
	widget->ConfigurarDocumento(titulo, texto, imagem);
	widget->AddToViewport();
}

void ADocumento::Fechar() {
	if (interface_aberta) {
		interface_aberta->RemoveFromParent();
		interface_aberta = nullptr;
	}
}
