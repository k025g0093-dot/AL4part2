#include "MiniBoss.h"
#include <algorithm>
#include <cmath>
#include "../../ShizukuEngine/ShizukuEngine.h"

void MiniBoss::Initialize(
	int model, int animationModel,
	const Vector3& position
) {
	mModel = model;
	mAnimation = animationModel;
	mPosition = position;
	mHp = mMaxHp;
	mSpeed = 4;
}

void MiniBoss::Update(const Vector3& playerPosition, float dt) {
	mDt = dt;

	mInvincibilityTime--;
	if (mInvincibilityTime <= 0) {
		mInvincibilityTime = 0;
	}

	switch (mState)
	{
	case MiniBoss::State::kMove:
		UpdateChase(playerPosition, dt);
		break;
	case MiniBoss::State::kAttack:
		Attack(playerPosition, dt);
		break;
	default:
		break;
	}
	color = { 1.0f, 1.0f, 1.0f, 1.0f };
}

void MiniBoss::UpdateChase(const Vector3& playerPosition, float dt) {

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

		// 突進の起点と向きを、溜めに入った瞬間に決めて固定する
		mChargeStartPosition = mPosition;
		mChargeDirection.x = std::sin(mRotationY);
		mChargeDirection.y = 0.0f;
		mChargeDirection.z = std::cos(mRotationY);

		mState = State::kAttack;
		mAttackTimer = 0.0f;
	}

}

void MiniBoss::UpDateDamage() {
	if (mInvincibilityTime > 0) { return; }
	color = { 1.0f, 1.0f, 1.0f, 0.50f };
	mHp -= damage;
	if (mHp <=0) {
		mIsAlive = false;
	}
	mInvincibilityTime = 10.0f;
}


void MiniBoss::Draw(ShizukuEngine* engine) {
	if (mHp > 0) {

		Vector3 pos{};
		if (!mIsChargeDirectionLocked) {
			pos = mPosition;
		}

		float attackLength = mChargeSpeed * mChargeTime;

		if (isAttack) {

			mAlpha -= mAlphaSpeed;
			if (mAlpha < 0.4f) {
				mAlphaSpeed *= -1;
			}
			else if (mAlpha > 1.0f) {
				mAlphaSpeed *= -1;
			}

			for (int i = 0; i < 5; i++) {
				engine->DrawLine(
					// 1本目（右側）
					{ mPosition.x + (i * 0.035f + mChargeDirection.z * 1.5f), mPosition.y + 0.1f , mPosition.z - mChargeDirection.x * 1.5f },
					{ mChargeStartPosition.x + (i * 0.035f + mChargeDirection.z * 1.5f) + mChargeDirection.x * attackLength, mChargeStartPosition.y + 0.1f, mChargeStartPosition.z - mChargeDirection.x * 1.5f + mChargeDirection.z * attackLength },
					{ mChargeLineColor.r * mAlpha, mChargeLineColor.g * mAlpha, mChargeLineColor.b * mAlpha, mAlpha }
				);
				engine->DrawLine(
					// 2本目（左側）
					{ mPosition.x - (i * 0.035f + mChargeDirection.z * 1.5f), mPosition.y + 0.1f, mPosition.z + mChargeDirection.x * 1.5f },
					{ mChargeStartPosition.x - (i * 0.035f + mChargeDirection.z * 1.5f) + mChargeDirection.x * attackLength, mChargeStartPosition.y + 0.1f, mChargeStartPosition.z + mChargeDirection.x * 1.5f + mChargeDirection.z * attackLength },
					{ mChargeLineColor.r * mAlpha, mChargeLineColor.g * mAlpha, mChargeLineColor.b * mAlpha, mAlpha }
				);
			}
		}

		engine->DrawModel(
			mModel,
			mPosition,
			{ 0.0f, mRotationY, 0.0f },
			{ 1.5f, 1.5f, 1.5f },
			color
		);
	}
}

void MiniBoss::LookPlyer(const Vector3& playerPosition) {

	float dx = playerPosition.x - mPosition.x;
	float dz = playerPosition.z - mPosition.z;

	float distance = std::sqrt(dx * dx + dz * dz);

	if (distance > 0.0f) {
		float dirX = dx / distance;
		float dirZ = dz / distance;
		mRotationY = std::atan2(dirX, dirZ);
	}
}

void MiniBoss::Attack(const Vector3& playerPosition, float dt) {
	mWaitTimer += dt;
	if (mWaitTimer >= mWaitTime) {

		// 向きは溜めに入った瞬間に決めたものを使う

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
