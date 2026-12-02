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

	mInvincibilityTime--;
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
	mInvincibilityTime = 10.0f;
	if (mHp <= 0) {
		mIsAlive = false;
	}
}

void Player::Draw(ShizukuEngine* engine) {
		engine->DrawModel(
			mModel,
			mPosition ,
			{ 0.0f, mRotationY, 0.0f },
			{ 1.0f, 1.0f, 1.0f },
			{ 1.0f, 1.0f, 1.0f, 1.0f }
		);
}
