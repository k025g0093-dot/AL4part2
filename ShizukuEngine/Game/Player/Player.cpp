#include "Player.h"
#include "../../ShizukuEngine/ShizukuEngine.h"
#include <algorithm>
#include <cmath>

void Player::Initialize(int model, int animationModel,const Vector3& position) {

	mModel = model;
	mAnimation = animationModel;
	mPosition = position;
	mHp = mMaxHp;
}

void Player::Update(const PlayerCommand& cmd, float dt) {

	mShotThisFrame = false;

	mInvincibilityTime-=dt;
	if (mInvincibilityTime <= 0) {
		mInvincibilityTime = 0;
	}

	mPosition += cmd.move * (mSpeed * dt);

	mPosition.x = std::clamp(mPosition.x, -kFieldHalf, kFieldHalf);
	mPosition.z = std::clamp(mPosition.z, -kFieldHalf, kFieldHalf);

	mRotationY = std::atan2(cmd.move.x, cmd.move.z);
	mRotationY = std::atan2(cmd.aim.x, cmd.aim.z);

	if (mFireTimer > 0) {
		mFireTimer-=dt;
	}

	if (mFireTimer <= 0) {
		if (cmd.isFire) {
			mShotThisFrame = true;
			mFireTimer = mFireInterval;
		}
	}

}

void Player::UpDateDamage() {
	if (mInvincibilityTime > 0) { return; }
	mHp -= damage;
	mInvincibilityTime = 1.0f;
	if (mHp <= 0) {
		mIsAlive = false;
	}
}

void Player::Draw(ShizukuEngine* engine) {
		// 見た目だけ向きと高さを直す（当たり判定に使う mPosition は変えない）
		engine->DrawModel(
			mModel,
			{ mPosition.x, mPosition.y + kModelOffsetY, mPosition.z },
			{ 0.0f, mRotationY + kModelYawOffset, 0.0f },
			mScale,
			{ 1.0f, 1.0f, 1.0f, 1.0f }
		);
}
