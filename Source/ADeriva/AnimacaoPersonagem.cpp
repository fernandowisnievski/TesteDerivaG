// Implementação da classe base de animação do personagem.
#include "AnimacaoPersonagem.h"

#include "Jogador.h"
#include "GameFramework/CharacterMovementComponent.h"

void UAnimacaoPersonagem::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	Velocidade = 0.0f;
	Direcao = 0.0f;
	bTemMovimento = false;
	bEstaNoAr = false;
	bEstaAgachado = false;

	const AJogador* Jogador = Cast<AJogador>(TryGetPawnOwner());
	if (!IsValid(Jogador))
		return;

	const FVector VelocidadeAtual = Jogador->GetVelocity();
	const FVector VelocidadeHorizontal(VelocidadeAtual.X, VelocidadeAtual.Y, 0.0f);

	Velocidade = VelocidadeHorizontal.Size();
	bTemMovimento = Velocidade > 3.0f;
	Direcao = bTemMovimento
		? CalculateDirection(VelocidadeAtual, Jogador->GetActorRotation())
		: 0.0f;

	if (const UCharacterMovementComponent* Movimento = Jogador->GetCharacterMovement())
		bEstaNoAr = Movimento->IsFalling();

	bEstaAgachado = Jogador->bIsCrouched;
}
