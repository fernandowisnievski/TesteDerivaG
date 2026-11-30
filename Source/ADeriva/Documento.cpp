<<<<<<< HEAD:Source/ADeriva/Documento.cpp
// Essa é a implementação dos documentos.
#include "Documento.h"
#include "CoreMinimal.h"
=======
﻿// Essa é a implementação dos Documentos.
#include "CoreMinimal.h"
#include "documento.h"
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/Documento.cpp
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
}

void ADocumento::UsarItem(AJogador *jogador, AActor *ator) {
	if (interface_aberta)
		interface_aberta->RemoveFromParent();
	UWorld *mundo = GetWorld();
	if (!mundo) return;
	APlayerController *controlador = mundo->GetFirstPlayerController();
	if (!controlador) return;
	UInterfaceDocumento *widget = CreateWidget<UInterfaceDocumento>(controlador, UInterfaceDocumento::StaticClass());
	if (!widget) return;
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