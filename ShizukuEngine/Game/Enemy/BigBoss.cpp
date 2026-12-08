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

	if (!isBomber) {
		mExplosionWarningScale.x += -(dt * 20);
		mExplosionWarningScale.y += -(dt * 20);
		mExplosionWarningScale.z += -(dt * 20);

		if (mExplosionWarningScale.x < 0 ||
			mExplosionWarningScale.y < 0 ||
			mExplosionWarningScale.z < 0
			)
		{
			mExplosionWarningScale = 0;
		}
	}

	switch (mState)
	{
	case BigBoss::State::kMove:
		UpdateChase(playerPosition, dt);
		break;
	case BigBoss::State::kAttack:
		Attack(playerPosition, dt);
		break;
	case BigBoss::State::kBombo:
		UpdateBomber(dt);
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

		// 突進の起点と向きを、溜めに入った瞬間に決めて固定する
		mChargeStartPosition = mPosition;
		mChargeDirection.x = std::sin(mRotationY);
		mChargeDirection.y = 0.0f;
		mChargeDirection.z = std::cos(mRotationY);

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
					{ mPosition.x + (i * 0.035f + mChargeDirection.z * 2.5f), mPosition.y + 0.1f , mPosition.z - mChargeDirection.x * 2.5f },
					{ mChargeStartPosition.x + (i * 0.035f + mChargeDirection.z * 2.5f) + mChargeDirection.x * attackLength, mChargeStartPosition.y + 0.1f, mChargeStartPosition.z - mChargeDirection.x * 2.5f + mChargeDirection.z * attackLength },
					{ mChargeLineColor.r * mAlpha, mChargeLineColor.g * mAlpha, mChargeLineColor.b * mAlpha, mAlpha }
				);
				engine->DrawLine(
					// 2本目（左側）
					{ mPosition.x - (i * 0.035f + mChargeDirection.z * 2.5f), mPosition.y + 0.1f, mPosition.z + mChargeDirection.x * 2.5f },
					{ mChargeStartPosition.x - (i * 0.035f + mChargeDirection.z * 2.5f) + mChargeDirection.x * attackLength, mChargeStartPosition.y + 0.1f, mChargeStartPosition.z + mChargeDirection.x * 2.5f + mChargeDirection.z * attackLength },
					{ mChargeLineColor.r * mAlpha, mChargeLineColor.g * mAlpha, mChargeLineColor.b * mAlpha, mAlpha }
				);
			}
		}

		engine->DrawModel(
			mModel,
			mPosition,
			{ 0.0f, mRotationY, 0.0f },
			{ 2.5f, 2.5f, 2.5f },
			{ color.r, color.g, color.b, color.a }
		);

		if (bomberDrawFlag) {
			engine->DrawModel(
				mAttackEffect,
				{ mExplosionPos.x,mExplosionPos.y+1.0f,mExplosionPos.z },
				{ 0.0f, 0.0f, 0.0f },
				mExplosionRadius,
				{ 1.0f, 0.0f, 0.0f, 0.7f }
			);
		}
		if (mExplosionWarningScale.x > 0.0f) {

			engine->DrawModel(
				mExplosionModel,
				mExplosionPos,
				{ 0.0f, 0.0f, 0.0f },
				mExplosionWarningScale,
				{ 1.0f, 1.0f, 1.0f, 0.7f }
			);
			ExplosionRingRot.x += 0.1;
			ExplosionRingRot.y -= 0.1;
			ExplosionRingRot.z += 0.1;

			engine->DrawModel(
				mExplosionRing,
				mExplosionPos,
				ExplosionRingRot,
				mExplosionWarningScale,
				{ 1.0f, 1.0f, 1.0f, 1.0f }
			);
		}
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
			mState = State::kBombo;
		}

	}
}

void BigBoss::UpdateBomber(float dt) {
	mExplosionTimer += dt;
	if (mExplosionTimer >= mExplosionTime) {
		mExplosionPos = mPosition;
		bomberDrawFlag = true;
		isBomber = true;
	}
	if (isBomber) {

		mExplosionWarningScale.x += dt * 10;
		mExplosionWarningScale.y += dt * 10;
		mExplosionWarningScale.z += dt * 10;

		ExplosionRadius = mExplosionWarningScale.x;

		if (mExplosionRadius.x <= mExplosionWarningScale.x ||
			mExplosionRadius.y <= mExplosionWarningScale.y ||
			mExplosionRadius.z <= mExplosionWarningScale.z
			)
		{
			mExplosionWarningScale = mExplosionRadius;
			ExplosionRadius = 0;
			mExplosionTimer = 0;
			isBomber = false;
			bomberDrawFlag = false;
			mState = State::kMove;
		}
	}
}