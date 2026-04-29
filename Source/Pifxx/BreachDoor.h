#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "BreachDoor.generated.h"

UCLASS()
class PIFXX_API ABreachDoor : public AActor
{
	GENERATED_BODY()

public:
	ABreachDoor();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "BreachDoor")
	UStaticMeshComponent* DoorMesh;

	UPROPERTY(VisibleAnywhere, Category = "BreachDoor")
	class UBoxComponent* TriggerBox;

	UPROPERTY(EditAnywhere, Category = "BreachDoor")
	UCurveFloat* RotationCurve;

	// How long (seconds) the rotation takes
	UPROPERTY(EditAnywhere, Category = "BreachDoor", meta = (ClampMin = "0.1"))
	float RotationDuration = 1.0f;

	FTimeline RotationTimeline;
	FRotator StartRotation;
	FRotator TargetRotation;

	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnTimelineTick(float Value);

	UFUNCTION()
	void OnTimelineFinished();
};
