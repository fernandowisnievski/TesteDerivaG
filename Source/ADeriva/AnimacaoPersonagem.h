// Classe base de animação do personagem.
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "AnimacaoPersonagem.generated.h"

UCLASS(Transient, Blueprintable)
class ADERIVA_API UAnimacaoPersonagem : public UAnimInstance
{
	GENERATED_BODY()

public:
	// Velocidade horizontal do personagem, em unidades por segundo.
	UPROPERTY(BlueprintReadOnly, Category = "Animação|Movimento")
	float Velocidade = 0.0f;

	// Direção do movimento em relação à rotação do personagem (-180 a 180).
	UPROPERTY(BlueprintReadOnly, Category = "Animação|Movimento")
	float Direcao = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Animação|Movimento")
	bool bTemMovimento = false;

	UPROPERTY(BlueprintReadOnly, Category = "Animação|Estado")
	bool bEstaNoAr = false;

	// Velocidade vertical: positiva na subida e negativa na descida.
	UPROPERTY(BlueprintReadOnly, Category = "Animação|Movimento")
	float VelocidadeVertical = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Animação|Estado")
	bool bEstaSubindo = false;

	UPROPERTY(BlueprintReadOnly, Category = "Animação|Estado")
	bool bEstaAterrissando = false;

	UPROPERTY(BlueprintReadOnly, Category = "Animação|Estado")
	bool bEstaAgachado = false;

	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

private:
	bool bEstavaNoAr = false;
	float TempoAterrissagemRestante = 0.0f;
};
