#include "BigBoss.h"
#include <algorithm>
#include <cmath>
#include "../../ShizukuEngine/ShizukuEngine.h"

void BigBoss::Initialize(
	int model, int animationModel,
	const Vector3& position
) {
	mModel = model;
	mAnimation = animationModel;
	mPosition = position;
	mHp = mMaxHp;
	mSpeed = 4;
	color = { 1.0f, 1.0f, 1.0f, 1.0f };
}

void BigBoss::Update(const Vector3& playerPosition, float dt) {
	mDt = dt;

	mInvincibilityTime--;
	if (mInvincibilityTime <= 0) {
		mInvincibilityTime = 0;
	}

	switch (mState)
	{
	case BigBoss::State::kMove:
		UpdateChase(playerPosition, dt);
		break;
	case BigBoss::State::kAttack:
		Attack(playerPosition, dt);
		break;
	default:
		break;
	}
	color = { 1.0f, 1.0f, 1.0f, 1.0f };
}

void BigBoss::UpdateChase(const Vector3& playerPosition, float dt) {

	float dx = playerPosition.x - mPosition.x;
	float dz = playerPosition.z - mPosition.z;

	float distance = std::sqrt(dx * dx + dz * dz);

	if (distance > 1.0f) {
		float dirX = dx / distance;
		float dirZ = dz / distance;

		mPosition.x += dirX * mSpeed * dt;
		mPosition.z += dirZ * mSpeed * dt;

		mRotationY = std::atan2(dirX, dirZ);
	}

	mAttackTimer += dt;
	if (mAttackTimer >= mAttackInterval) {
		isAttack = true;
		mIsChargeDirectionLocked = true;
		mState = State::kAttack;
		mAttackTimer = 0.0f;
	}

}

void BigBoss::UpDateDamage() {
	if (mInvincibilityTime > 0) { return; }
	color.r = 1.0f;
	color.g = 0.0f;
	color.b = 0.0f;
	color.a = 0.5f;
	mHp -= damage;
	mInvincibilityTime = 5.0f;
	if (mHp <= 0) {
		mIsAlive = false;
	}
}


void BigBoss::Draw(ShizukuEngine* engine) {
	if (mHp > 0) {

		Vector3 pos{};
		if (!mIsChargeDirectionLocked) {
			pos = mPosition;
		}

		if (isAttack) {


			engine->DrawLine(
				// 1本目（右側）
				{ pos.x + mChargeDirection.z * 2.5f, pos.y + 0.1f , pos.z - mChargeDirection.x * 2.5f },
				{ pos.x + mChargeDirection.z * 2.5f + mChargeDirection.x * 40.0f, pos.y + 0.1f, pos.z - mChargeDirection.x * 2.5f + mChargeDirection.z * 40.0f },
				{ 1.0f, 0.0f, 0.0f, 1.0f }
			);
			engine->DrawLine(
				// 2本目（左側）
				{ pos.x - mChargeDirection.z * 2.5f, pos.y + 0.1f, pos.z + mChargeDirection.x * 2.5f },
				{ pos.x - mChargeDirection.z * 2.5f + mChargeDirection.x * 40.0f, pos.y + 0.1f, pos.z + mChargeDirection.x * 2.5f + mChargeDirection.z * 40.0f },
				{ 1.0f, 0.0f, 0.0f, 1.0f }
			);
		}

		engine->DrawModel(
			mModel,
			mPosition,
			{ 0.0f, mRotationY, 0.0f },
			{ 2.5f, 2.5f, 2.5f },
			{ color.r, color.g, color.b, color.a }
		);
	}
}

void BigBoss::LookPlyer(const Vector3& playerPosition) {

	float dx = playerPosition.x - mPosition.x;
	float dz = playerPosition.z - mPosition.z;

	float distance = std::sqrt(dx * dx + dz * dz);

	if (distance > 0.0f) {
		float dirX = dx / distance;
		float dirZ = dz / distance;
		mRotationY = std::atan2(dirX, dirZ);
	}
}

void BigBoss::Attack(const Vector3& playerPosition, float dt) {
	mWaitTimer += dt;
	if (mWaitTimer >= mWaitTime) {

		mChargeDirection.x = std::sin(mRotationY);
		mChargeDirection.y = 0.0f;
		mChargeDirection.z = std::cos(mRotationY);

		mPosition.x +=
			mChargeDirection.x * mChargeSpeed * dt;

		mPosition.z +=
			mChargeDirection.z * mChargeSpeed * dt;

		mChargeTimer += dt;

		if (mChargeTimer >= mChargeTime) {
			mWaitTimer = 0.0f;
			mChargeTimer = 0.0f;
			isAttack = false;
			mIsChargeDirectionLocked = false;
			mState = State::kMove;
		}

	}
}
