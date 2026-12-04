// Implementação dos documentos.
#include "Documento.h"
#include "Components/StaticMeshComponent.h"
#include "InterfaceDocumento.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

ADocumento::ADocumento() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DocumentoMesh"));
	RootComponent = mesh;
	interface_aberta = nullptr;
	bPodeEquiparNaMao = false;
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