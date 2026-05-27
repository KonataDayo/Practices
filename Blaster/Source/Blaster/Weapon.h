// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class USwitchWeaponEntryWidget;
class ABulletShell;
class ABlasterCharacter;
class UWidgetComponent;
class USphereComponent;
class USkeletalMeshComponent;
class UParticleSystemComponent;

UENUM(BlueprintType)
enum class EWeaponState : uint8
{
	EWS_Initial UMETA(DisplayName = "Initial State"),
	EWS_Equipped UMETA(DisplayName = "Equipped"),
	EWS_Dropped UMETA(DisplayName = "Dropped"),
	EWS_EquippedSecondary UMETA(DisplayName = "Equipped   Secondary"),
	EWS_Max UMETA(DisplayName = "DefaultMax")
};

UCLASS()
class BLASTER_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeapon();
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite)
	UWidgetComponent* WeaponWidget;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnQuitOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void SetWeaponState(EWeaponState newState);

	FORCEINLINE USkeletalMeshComponent* GetWeaponMesh() const { return WeaponMesh;}

	FORCEINLINE UParticleSystem* GetParticle() const { return ParticleSystem;}

	virtual void Fire(const FVector& ImpactPoint);

	ABlasterCharacter* Player;

	FName GetWeaponID() const {return WeaponID;}

	USwitchWeaponEntryWidget* GetWeaponWidget() const {return SwitchPanelEntryWidget;}

	void CreateWeaponWidget();

	float GetInterpRate() { return InterpRate;}

	float GetRecoilDuration() {return RecoilDurationTime;}

	float GetRecoilMinPitch() const {return RecoilPitchMin;}

	float GetRecoilMaxPitch() const {return RecoilPitchMax;}

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnWeaponStateSet();

	UPROPERTY(EditAnywhere,Category="Attributes")
	FName WeaponID;

	UPROPERTY(EditAnywhere)
	TSubclassOf<USwitchWeaponEntryWidget> SwitchEntryWidgetType;

	UPROPERTY()
	USwitchWeaponEntryWidget* SwitchPanelEntryWidget;

	UPROPERTY(EditAnywhere)
	bool bShouldScatter;

	UPROPERTY(EditAnywhere,Category="Attributes")
	float RecoilPitchMin;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	float RecoilPitchMax;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	float RecoilYawPositive;

	UPROPERTY(EditAnywhere)
	float InterpRate;

	UPROPERTY(EditAnywhere)
	float RecoilDurationTime;

private:
	UPROPERTY(VisibleAnywhere)
	EWeaponState WeaponState;

	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(VisibleAnywhere)
	USphereComponent* AreaSphere;

	UPROPERTY(EditAnywhere)
	UParticleSystem* ParticleSystem;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ABulletShell> ShellType;

public:

	UPROPERTY(EditAnywhere,Category="Crosshair Attributes")
	UTexture2D* CrosshairTop;

	UPROPERTY(EditAnywhere, Category = "Crosshair Attributes")
	UTexture2D* CrosshairBottom;

	UPROPERTY(EditAnywhere, Category = "Crosshair Attributes")
	UTexture2D* CrosshairLeft;

	UPROPERTY(EditAnywhere, Category = "Crosshair Attributes")
	UTexture2D* CrosshairRight;

	UPROPERTY(EditAnywhere, Category = "Crosshair Attributes")
	float CrosshairSpreadFactor;

	UPROPERTY(EditAnywhere)
	float FireInterval;

	UPROPERTY(EditAnywhere)
	bool bAutomatic;
};
