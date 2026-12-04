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

	// 突進の予測線（溜めに入った瞬間の位置から、決まった向きへ伸びる線）
	void DrawChargeLine(ShizukuEngine* engine);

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




	float mWaitTimer = 0.0f;
	float mWaitTime = 1.0f;

	float mChargeSpeed = 20.0f;
	float mChargeTimer = 0.0f;
	float mChargeTime = 3.0f;


	bool mIsAlive = true;
	bool mIsSpwan = true;
	static constexpr float kFieldHalf = 99.0f; // 壁の内側が ±100、自機の半径ぶん内側
	float mDt{};

	bool isAttack = false;
	bool mIsChargeDirectionLocked = false;

	/*予測線の見た目*/
	static constexpr float kChargeHalfWidth = 2.5f;   // 中心から線までの距離（体の幅）
	static constexpr int   kChargeLineCount = 5;      // 1本の線を何本重ねて太く見せるか
	static constexpr float kChargeLineSpacing = 0.04f; // 重ねる間隔

	State mState = State::kMove;

};

