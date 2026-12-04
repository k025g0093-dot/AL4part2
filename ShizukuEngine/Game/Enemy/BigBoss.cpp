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

		if (isAttack) {
			DrawChargeLine(engine);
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

void BigBoss::DrawChargeLine(ShizukuEngine* engine) {

	const Vector3& start = mChargeStartPosition;
	const Vector3& forward = mChargeDirection;                       // 進む向き
	const Vector3 side = { mChargeDirection.z, 0.0f, -mChargeDirection.x }; // 進む向きに垂直な横向き
	const float length = mChargeSpeed * mChargeTime;                  // 実際に突進する距離
	const float y = start.y + 0.1f;                                   // 床とのちらつき防止

	// 溜めの間は点滅（突進が近いほど速く）、突進中は点灯
	float brightness = 1.0f;
	if (mWaitTimer < mWaitTime) {
		const float t = std::clamp(mWaitTimer / mWaitTime, 0.0f, 1.0f);
		brightness = 0.35f + 0.65f * std::abs(std::sin(mWaitTimer * (8.0f + 24.0f * t)));
	}
	const Vector4 lineColor = { brightness, 0.1f * brightness, 0.1f * brightness, 1.0f };

	// 左右の縁：縁の位置から内側へ少しずつずらして重ね、太く見せる
	for (int edge = -1; edge <= 1; edge += 2) {
		for (int i = 0; i < kChargeLineCount; ++i) {
			const float offset = edge * (kChargeHalfWidth - i * kChargeLineSpacing);
			const Vector3 lineStart = { start.x + side.x * offset, y, start.z + side.z * offset };
			const Vector3 lineEnd = { lineStart.x + forward.x * length, y, lineStart.z + forward.z * length };
			engine->DrawLine(lineStart, lineEnd, lineColor);
		}
	}

	// 終点の横線：どこまで突っ込んでくるかを示す
	for (int i = 0; i < kChargeLineCount; ++i) {
		const float distance = length - i * kChargeLineSpacing;
		const Vector3 center = { start.x + forward.x * distance, y, start.z + forward.z * distance };
		engine->DrawLine(
			{ center.x + side.x * kChargeHalfWidth, y, center.z + side.z * kChargeHalfWidth },
			{ center.x - side.x * kChargeHalfWidth, y, center.z - side.z * kChargeHalfWidth },
			lineColor);
	}
}
