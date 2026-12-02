#pragma once
#include "PlayerCommand.h"
#include "PlayerBullet.h"
#include <list>

class ShizukuEngine;
class Player
{
public:

	void Initialize(int model,int animationModel, const Vector3& position);

	void Update(const PlayerCommand& cmd, float dt);

	void Draw(ShizukuEngine* engine);

	const Vector3& GetPosition() const { return mPosition; }
	void SetPosition(const Vector3& pos) { mPosition = pos; }
	float GetRotationY() const { return mRotationY; }
	int GetModel() const { return mModel; }
	bool IsShotThisFrame() const { return mShotThisFrame; }

	bool IsAlive() const { return mIsAlive; }
	int GetHp()const { return mHp; }
	int GetMaxHp()const { return mMaxHp; }
	void UpDateDamage();

	void SetFireInterval(float interval) { mFireInterval = mFireInterval-interval; }

private:

	int mModel = -1;
	int mBulletModel = -1;
	int mAnimation = -1;

	Vector3 mPosition{};
	float mRotationY = 0.0f;

	bool mIsAlive = true;
	int damage = 1;
	int mHp = mMaxHp;
	int mMaxHp = 10;
	/*無敵時間*/
	float mInvincibilityTime = 30.0f;

	float mSpeed = 10.0f;
	float mFireInterval = 1.5f;
	float mFireTimer = 0.0f;
	bool mShotThisFrame = false;

	static constexpr float kFieldHalf = 50.0f; // 壁の内側が ±100、自機の半径ぶん内側

};

