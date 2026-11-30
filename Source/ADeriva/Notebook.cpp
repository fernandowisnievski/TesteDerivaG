#include "Notebook.h"
#include "Components/StaticMeshComponent.h"

ANotebook::ANotebook() {
	PrimaryActorTick.bCanEverTick = false;
	senha = NAME_None;
	bBloqueado = true;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NotebookMesh"));
	RootComponent = mesh;
}

void ANotebook::BeginPlay() {
	Super::BeginPlay();
}

bool ANotebook::VerificarSenha(FName senha_digitada) {
	if (!bBloqueado || senha.IsNone() || senha_digitada != senha)
		return false;

	bBloqueado = false;
	return true;
}
