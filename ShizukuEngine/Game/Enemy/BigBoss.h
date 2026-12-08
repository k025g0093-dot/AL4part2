#pragma once
#include "EnemyCommand.h"
#include  "../../ShizukuEngine/Engine/Math/Vector4.h"

class ShizukuEngine;
class BigBoss
{
public:

	enum class State {
		kMove,
		kAttack,
		kBombo,
	};

	void Initialize(int model, int animationModel, const Vector3& position);

	void Update(const Vector3& playerPosition, float dt);

	void Draw(ShizukuEngine* engine);

	void LookPlyer(const Vector3& playerPosition);

	const Vector3& GetPosition() const { return mPosition; }
	const Vector3& GetExplosionScale()const { return mExplosionWarningScale; }

	float GetRotationY() const { return mRotationY; }
	float GetExplosionRadius() const { return ExplosionRadius; }
	int GetModel() const { return mModel; }
	bool IsAlive() const { return mIsAlive; }
	bool IsAttack()const { return isAttack; }
	bool IsBomber()const { return isBomber; }

	int GetHp()const { return mHp; }
	int GetMaxHp()const { return mMaxHp; }
	void UpDateDamage();


	void Attack(const Vector3& playerPosition, float dt);



	void SetExplosionModel(int model) { mExplosionModel = model;}

	void SetExplosionRingMode(int model) { mExplosionRing = model; }

	void AttackEffect(int model) { mAttackEffect = model; }
private:

	void UpdateChase(
		const Vector3& playerPosition,
		float dt
	);

	void UpdateRanged(
		const Vector3& playerPosition,
		float dt
	);

	void UpdateBomber(float dt);

private:

	int mModel = -1;
	int mBulletModel = -1;
	int mAnimation = -1;
	int mExplosionModel = -1;   
	int mExplosionRing = -1;
	int mAttackEffect = -1;

	Vector3 mPosition{};
	Vector3 mChargeDirection{};
	Vector3 mChargeStartPosition{}; // 突進を始めた位置（予測線の起点）
	Vector4 color{};
	float mRotationY = 0.0f;

	int damage = 3;
	int mHp = mMaxHp;
	int mMaxHp = 300;
	/*無敵時間*/
	float mInvincibilityTime = 5.0f;

	float mSpeed = {};
	float mFireInterval = 1.0f;
	float mFireTimer = 0.0f;

	float mAttackTimer = 0.0f;
	float mAttackInterval = 0.2f;




	float mWaitTimer = 0.0f;
	float mWaitTime = 1.0f;

	float mChargeSpeed = 20.0f;
	float mChargeTimer = 0.0f;
	float mChargeTime = 1.5f; // 突進する時間（距離は mChargeSpeed × これ ＝ 30）

	float mAlpha = 1.0f;
	float mAlphaSpeed = 0.012f;
	Vector4 mChargeLineColor = { 1.0f, 0.1f, 0.15f, 1.0f }; // 突進の予測線の色（赤）

	bool mIsAlive = true;
	static constexpr float kFieldHalf = 99.0f; // 壁の内側が ±100、自機の半径ぶん内側
	float mDt{};

	bool isAttack = false;
	bool mIsChargeDirectionLocked = false;


	/*爆破攻撃のフラグ*/
	bool isBomber = false;
	bool bomberDrawFlag = false;

	float mExplosionTimer = 0.0f;
	float mExplosionTime = 0.4f;

	Vector3 mExplosionPos{};
	Vector3 mExplosionRadius{10,10,10 };/*固定値*/
	Vector3 mExplosionWarningScale{}; /*表示用*/

	Vector3 ExplosionRingRot{};

	float ExplosionRadius = 0.0f;
	State mState = State::kMove;

};

