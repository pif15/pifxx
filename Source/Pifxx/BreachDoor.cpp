#include "BreachDoor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Curves/CurveFloat.h"

ABreachDoor::ABreachDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	RootComponent = DoorMesh;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);
	TriggerBox->SetBoxExtent(FVector(150.f, 150.f, 150.f));
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
}

void ABreachDoor::BeginPlay()
{
	Super::BeginPlay();

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ABreachDoor::OnTriggerBeginOverlap);

	StartRotation  = GetActorRotation();
	TargetRotation = StartRotation + FRotator(0.f, 90.f, 0.f);

	if (RotationCurve)
	{
		FOnTimelineFloat TickCallback;
		TickCallback.BindUFunction(this, FName("OnTimelineTick"));
		RotationTimeline.AddInterpFloat(RotationCurve, TickCallback);

		FOnTimelineEvent FinishedCallback;
		FinishedCallback.BindUFunction(this, FName("OnTimelineFinished"));
		RotationTimeline.SetTimelineFinishedFunc(FinishedCallback);

		RotationTimeline.SetTimelineLength(RotationDuration);
		RotationTimeline.SetLooping(false);
	}
}

void ABreachDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RotationTimeline.TickTimeline(DeltaTime);
}

void ABreachDoor::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherActor->IsA<ACharacter>())
	{
		return;
	}

	// Only open once — unbind so the door can't be re-triggered mid-swing
	TriggerBox->OnComponentBeginOverlap.RemoveDynamic(this, &ABreachDoor::OnTriggerBeginOverlap);

	if (RotationCurve)
	{
		RotationTimeline.PlayFromStart();
	}
	else
	{
		// Fallback: instant snap when no curve is assigned
		SetActorRotation(TargetRotation);
	}
}

void ABreachDoor::OnTimelineTick(float Value)
{
	// Value is the normalized curve output [0..1]; lerp between start and target
	FRotator NewRotation = FMath::Lerp(StartRotation, TargetRotation, Value);
	SetActorRotation(NewRotation);
}

void ABreachDoor::OnTimelineFinished()
{
	SetActorRotation(TargetRotation);
}
