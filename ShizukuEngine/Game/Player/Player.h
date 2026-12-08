#pragma once
#include "PlayerCommand.h"
#include "PlayerBullet.h"
#include <list>

class ShizukuEngine;
class Player
{
public:

	void Initialize(int model, int animationModel, const Vector3& position);

	void Update(const PlayerCommand& cmd, float dt);

	void Draw(ShizukuEngine* engine);

	const Vector3& GetPosition() const { return mPosition; }
	const Vector3& GetScale()const {return mScale;}
	void SetPosition(const Vector3& pos) { mPosition = pos; }
	float GetRotationY() const { return mRotationY; }
	float GetRadius() const { return radius; }
	int GetModel() const { return mModel; }
	bool IsShotThisFrame() const { return mShotThisFrame; }

	bool IsAlive() const { return mIsAlive; }
	int GetHp()const { return mHp; }
	int GetMaxHp()const { return mMaxHp; }
	void UpDateDamage();

	void SetFireInterval(float interval) { mFireInterval = interval; }

private:

	int mModel = -1;
	int mBulletModel = -1;
	int mAnimation = -1;

	Vector3 mPosition{};
	Vector3 mScale{1,1,1};
	float radius = 1.0f;
	float mRotationY = 0.0f;

	bool mIsAlive = true;
	int damage = 1;
	int mHp = mMaxHp;
	int mMaxHp = 10;
	/*無敵時間*/
	float mInvincibilityTime = 0.0f;

	float mSpeed = 10.0f;
	float mFireInterval = 1.5f;
	float mFireTimer = 0.0f;
	bool mShotThisFrame = false;

	// 自機のモデル（player.obj）は読み込むと機首が後ろ（-Z）を向くので、描くときに180度回す
	static constexpr float kModelYawOffset = 3.14159265f;
	// モデルの中心が機体の真ん中にあって下半分が床に埋まるので、描くときだけ持ち上げる
	static constexpr float kModelOffsetY = 0.5f;

	static constexpr float kFieldHalf = 50.0f; // 壁の内側が ±100、自機の半径ぶん内側

};

