// Fill out your copyright notice in the Description page of Project Settings.


#include "SBTService_CheckAttackRange.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "Engine/EngineTypes.h"
#include "Kismet/KismetSystemLibrary.h"
#include "CollisionQueryParams.h"


void USBTService_CheckAttackRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp,NodeMemory,DeltaSeconds);

	// Check distance between AI pawn and target actor
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (ensure(BlackboardComp))
	{
		// TargetActor is set to be PlayerPawn in SAIController.cpp
		AActor* TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject("TargetActor"));
		if (TargetActor)
		{
			AAIController* MyAIController = OwnerComp.GetAIOwner();
			if (ensure(MyAIController))
			{
				APawn* AIPawn = MyAIController->GetPawn();
				if (AIPawn)
				{
					float DistanceTo = FVector::Distance(TargetActor->GetActorLocation(),AIPawn->GetActorLocation());
					bool bWithinAttackRange = DistanceTo<1400.0f;
					BlackboardComp->SetValueAsBool(AttackRangeKey.SelectedKeyName,bWithinAttackRange);
					if (bWithinAttackRange == true)
					{
						if (CheckIfBlocked(AIPawn, TargetActor))
						{
							// sight being blocked
							BlackboardComp->SetValueAsObject("TargetActor",nullptr);
						}
					}
				}
			}
		}
	}
}

bool USBTService_CheckAttackRange::PerformLineTraceSphere(APawn* Pawn, AActor* TargetActor)
{
	float ConeAngle = 150.0f;
	float Radius = 500.0f;
	float MaxDistance = 500.0f;
	FVector StartTraceLocation = Pawn->GetActorLocation();
	FVector EndTraceLocation = StartTraceLocation + (MaxDistance*Pawn->GetActorForwardVector());
	TArray<FHitResult> HitResults;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(Pawn);
	CollisionParams.AddIgnoredActor(TargetActor);

	bool bHit = UKismetSystemLibrary::SphereTraceMulti(GetWorld(),StartTraceLocation,EndTraceLocation
		,Radius,UEngineTypes::ConvertToTraceType(ECC_Pawn),false,TArray<AActor*>(),EDrawDebugTrace::ForDuration,
		HitResults,true);
	if (bHit)
	{
		for (const FHitResult& result : HitResults)
		{
			AActor* PawnGetHit = result.GetActor();
			if (PawnGetHit)
			{
				FVector ToTarget = (PawnGetHit->GetActorLocation()-StartTraceLocation).GetSafeNormal();
				float DotProduct = FVector::DotProduct(ToTarget,Pawn->GetActorForwardVector());
				//弧度制转换为角度制
				float Angle = FMath::RadiansToDegrees(FMath::Acos(DotProduct));
				if (Angle < ConeAngle)
				{
					return true;
				}
			}
		}
	}
	return false;
}

bool USBTService_CheckAttackRange::CheckIfBlocked(APawn* AIPawn, AActor* TargetActor)
{
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(TargetActor);
	Params.AddIgnoredActor(AIPawn);

	FVector StartTrace = AIPawn->GetActorLocation();
	FVector EndTrace = TargetActor->GetActorLocation();

	// Perform Line Tracing
	bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult,StartTrace,EndTrace,ECC_Visibility,Params);
	// on hit: RED , hit nothing: Green
	FColor DebugTracingLines = bHit ? FColor::Red : FColor::Green;
	// debugging tool
	UKismetSystemLibrary::DrawDebugLine(AIPawn->GetWorld(),StartTrace,EndTrace,DebugTracingLines,1.0f,1.0f);
	if (bHit)
	{
		return true;	
	}
	else return false;
}
