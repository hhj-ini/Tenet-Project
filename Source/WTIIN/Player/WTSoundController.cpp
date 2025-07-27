// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTSoundController.h"
#include "Kismet/GameplayStatics.h"


AWTSoundController::AWTSoundController()
{
    static ConstructorHelpers::FObjectFinder<USoundBase> SelectLevelSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/SelectLevel.SelectLevel"));
    if (SelectLevelSoundRef.Succeeded())
    {
        SelectLevelSound = SelectLevelSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> MatchingCompleteSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/MatchingComplete.MatchingComplete"));
    if (MatchingCompleteSoundRef.Succeeded())
    {
        MatchingCompleteSound = MatchingCompleteSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> NextScriptSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/NextScript.NextScript"));
    if (NextScriptSoundRef.Succeeded())
    {
        NextScriptSound = NextScriptSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> ClickNextButtonSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/ClickNextButton.ClickNextButton"));
    if (ClickNextButtonSoundRef.Succeeded())
    {
        ClickNextButtonSound = ClickNextButtonSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SelectCharacterSoundRef(TEXT("/Game/WTIIN/Sound/UI/SelectCharacter/SelectCharacter.SelectCharacter"));
    if (SelectCharacterSoundRef.Succeeded())
    {
        SelectCharacterSound = SelectCharacterSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> FixCharacterSoundRef(TEXT("/Game/WTIIN/Sound/UI/SelectCharacter/FixCharacter.FixCharacter"));
    if (FixCharacterSoundRef.Succeeded())
    {
        FixCharacterSound = FixCharacterSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> AlreadySelectedSoundRef(TEXT("/Game/WTIIN/Sound/UI/SelectCharacter/AlreadySelected.AlreadySelected"));
    if (AlreadySelectedSoundRef.Succeeded())
    {
        AlreadySelectedSound = AlreadySelectedSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> KillLogSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/KillLog.KillLog"));
    if (KillLogSoundRef.Succeeded())
    {
        KillLogSound = KillLogSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> GameOverSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/GameOver.GameOver"));
    if (GameOverSoundRef.Succeeded())
    {
        GameOverSound = GameOverSoundRef.Object;
    }
}

void AWTSoundController::PlaySelectLevelSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, SelectLevelSound);
    }
}

void AWTSoundController::PlayMatchingCompleteSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, MatchingCompleteSound);
    }
}

void AWTSoundController::PlayNextScriptSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, NextScriptSound);
    }
}

void AWTSoundController::PlayClickNextButtonSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, ClickNextButtonSound);
    }
}

void AWTSoundController::PlaySelectCharacterSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, SelectCharacterSound);
    }
}

void AWTSoundController::PlayFixCharacterSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, FixCharacterSound);
    }
}

void AWTSoundController::PlayAlreadySelectedSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, AlreadySelectedSound);
    }
}

void AWTSoundController::PlayKillLogSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, KillLogSound);
    }
}

void AWTSoundController::PlayGameOverSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, GameOverSound);
    }
}
