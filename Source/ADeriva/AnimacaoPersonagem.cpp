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
	VelocidadeVertical = 0.0f;
	bEstaSubindo = false;
	bEstaAterrissando = false;
	bEstaAgachado = false;

	const AJogador* Jogador = Cast<AJogador>(TryGetPawnOwner());
	if (!IsValid(Jogador))
	{
		bEstavaNoAr = false;
		TempoAterrissagemRestante = 0.0f;
		return;
	}

	const FVector VelocidadeAtual = Jogador->GetVelocity();
	const FVector VelocidadeHorizontal(VelocidadeAtual.X, VelocidadeAtual.Y, 0.0f);

	Velocidade = VelocidadeHorizontal.Size();
	bTemMovimento = Velocidade > 3.0f;
	Direcao = bTemMovimento
		? CalculateDirection(VelocidadeAtual, Jogador->GetActorRotation())
		: 0.0f;

	if (const UCharacterMovementComponent* Movimento = Jogador->GetCharacterMovement())
	{
		bEstaNoAr = Movimento->IsFalling();
		VelocidadeVertical = VelocidadeAtual.Z;
		bEstaSubindo = bEstaNoAr && VelocidadeVertical > 0.0f;
	}

	// Detecta o primeiro instante após o personagem tocar o chão.
	if (bEstavaNoAr && !bEstaNoAr)
		TempoAterrissagemRestante = 0.35f;

	if (bEstaNoAr)
		TempoAterrissagemRestante = 0.0f;
	else
		TempoAterrissagemRestante = FMath::Max(0.0f, TempoAterrissagemRestante - DeltaSeconds);

	bEstaAterrissando = !bEstaNoAr && TempoAterrissagemRestante > 0.0f;
	bEstavaNoAr = bEstaNoAr;

	bEstaAgachado = Jogador->bIsCrouched;
}
