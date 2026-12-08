#pragma once
#include "EnemyCommand.h"
#include "../../ShizukuEngine/Engine/Math/Vector4.h"


class ShizukuEngine;
class MiniBoss
{
public:

	enum class State {
		kMove,
		kAttack,
	};

	void Initialize(int model, int animationModel, const Vector3& position);

	void Update(const Vector3 &playerPosition, float dt);

	void Draw(ShizukuEngine* engine);

	void LookPlyer(const Vector3& playerPosition);

	const Vector3& GetPosition() const { return mPosition; }
	float GetRotationY() const { return mRotationY; }
	int GetModel() const { return mModel; }
	bool IsAlive() const { return mIsAlive; }
	bool IsSpwanEnemy()const { return mIsSpwan; }
	bool IsAttack()const { return isAttack; }

	int GetHp()const { return mHp; }
	void UpDateDamage();


	void Attack(const Vector3& playerPosition,float dt);


	// 突進の予告表示に使うモデルを設定する
	void SetWarningModel(int model) { mWarningModel = model; }

private:

	void UpdateChase(
		const Vector3& playerPosition,
		float dt
	);

	void UpdateRanged(
		const Vector3& playerPosition,
		float dt
	);


private:
	
	int mModel = -1;
	int mBulletModel = -1;
	int mAnimation = -1;
	int mWarningModel = -1; // 突進の予告表示

	Vector3 mPosition{};
	Vector3 mChargeDirection{};
	Vector3 mChargeStartPosition{}; // 突進を始めた位置（予測線の起点）
	Vector4 color{};

	float mRotationY = 0.0f;

	int damage = 3;
	int mHp = mMaxHp;
	int mMaxHp = 10;
	/*無敵時間*/
	float mInvincibilityTime = 10.0f;

	float mSpeed={};
	float mFireInterval = 1.0f;
	float mFireTimer = 0.0f;

	float mAttackTimer = 0.0f;
	float mAttackInterval = 0.2f;

	float mAlpha = 1.0f;
	float mAlphaSpeed = 0.012f;
	Vector4 mChargeLineColor = { 1.0f, 0.6f, 0.1f, 1.0f }; // 突進の予測線の色（オレンジ）

	float mWaitTimer = 0.0f;
	float mWaitTime = 1.0f;

	float mChargeSpeed = 20.0f;
	float mChargeTimer = 0.0f;
	float mChargeTime = 1.5f; // 突進する時間（距離は mChargeSpeed × これ ＝ 30）


	bool mIsAlive = true;
	bool mIsSpwan = true;
	static constexpr float kFieldHalf = 99.0f; // 壁の内側が ±100、自機の半径ぶん内側
	float mDt{};

	bool isAttack = false;
	bool mIsChargeDirectionLocked = false;

	State mState = State::kMove;

};

