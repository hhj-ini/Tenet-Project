// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"

void UWTSelectCharacter::NativeConstruct()
{
	if (DescentButton) DescentButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnDescentButtonClicked);
	if (RicoButton) RicoButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnRicoButtonClicked);
	if (MadButton) MadButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnMadButtonClicked);
	if (SleyButton) SleyButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnSleyButtonClicked);
	if (SigButton) SigButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnSigButtonClicked);
	if (TabiButton) TabiButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnTabiButtonClicked);
	if (ForceButton) ForceButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnForceButtonClicked);
}

void UWTSelectCharacter::OnDescentButtonClicked()
{
	SelectedCharacter = ECharacterType::Descent;
}

void UWTSelectCharacter::OnRicoButtonClicked()
{
	SelectedCharacter = ECharacterType::Rico;
}

void UWTSelectCharacter::OnMadButtonClicked()
{
	SelectedCharacter = ECharacterType::Mad;
}

void UWTSelectCharacter::OnSleyButtonClicked()
{
	SelectedCharacter = ECharacterType::Sley;
}

void UWTSelectCharacter::OnSigButtonClicked()
{
	SelectedCharacter = ECharacterType::Sig;
}

void UWTSelectCharacter::OnTabiButtonClicked()
{
	SelectedCharacter = ECharacterType::Tabi;
}

void UWTSelectCharacter::OnForceButtonClicked()
{
	SelectedCharacter = ECharacterType::Force;
}
