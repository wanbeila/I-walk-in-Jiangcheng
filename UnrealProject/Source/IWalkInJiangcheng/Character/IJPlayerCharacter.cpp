#include "IJPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Vehicle/IJVehicleEnterExitComponent.h"

AIJPlayerCharacter::AIJPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.2f;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	VehicleEnterExitComp = CreateDefaultSubobject<UVehicleEnterExitComponent>(TEXT("VehicleEnterExitComp"));
}

void AIJPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AIJPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AIJPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &AIJPlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AIJPlayerCharacter::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &AIJPlayerCharacter::TurnCamera);
	PlayerInputComponent->BindAxis("LookUp", this, &AIJPlayerCharacter::LookUpCamera);

	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AIJPlayerCharacter::StartSprint);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AIJPlayerCharacter::StopSprint);
	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AIJPlayerCharacter::Interact);
	PlayerInputComponent->BindAction("ExitVehicle", IE_Pressed, this, &AIJPlayerCharacter::ExitVehicle);
}

bool AIJPlayerCharacter::IsInVehicle() const
{
	return VehicleEnterExitComp ? VehicleEnterExitComp->IsPlayerInVehicle() : false;
}

void AIJPlayerCharacter::Interact()
{
	if (IsInVehicle())
	{
		return;
	}
	if (VehicleEnterExitComp)
	{
		VehicleEnterExitComp->TryEnterVehicle();
	}
}

void AIJPlayerCharacter::ExitVehicle()
{
	if (!IsInVehicle())
	{
		return;
	}
	if (VehicleEnterExitComp)
	{
		VehicleEnterExitComp->TryExitVehicle();
	}
}

void AIJPlayerCharacter::StartSprint()
{
	bIsSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AIJPlayerCharacter::StopSprint()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AIJPlayerCharacter::TurnCamera(float Value)
{
	AddControllerYawInput(Value * CameraSensitivity);
}

void AIJPlayerCharacter::LookUpCamera(float Value)
{
	AddControllerPitchInput(Value * CameraSensitivity);
}

void AIJPlayerCharacter::MoveForward(float Value)
{
	if (Controller && Value != 0.f)
	{
		const FRotator YawRotation(0, Controller->GetControlRotation().Yaw, 0);
		const FVector Direction(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X));
		AddMovementInput(Direction, Value);
	}
}

void AIJPlayerCharacter::MoveRight(float Value)
{
	if (Controller && Value != 0.f)
	{
		const FRotator YawRotation(0, Controller->GetControlRotation().Yaw, 0);
		const FVector Direction(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y));
		AddMovementInput(Direction, Value);
	}
}
