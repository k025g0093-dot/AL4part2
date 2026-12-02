#pragma once
#include "../../ShizukuEngine/ShizukuEngine.h"
#include <algorithm>
#include <cmath>

/*
 * ゲーム画面のHUD
 *  ・自機の体力バー（画面左上に固定）
 *  ・照準の向き表示（自機の足元から照準の方向へ伸びる矢印）
 *
 * スプライトは「描画順が同じなら テクスチャ番号の小さい順」に描かれるため、
 * 体力バーの部品は 下に敷くもの → 上に重ねるもの の順でテクスチャを読み込んでいる。
 */
class GameHud
{
public:

	void Initialize(ShizukuEngine* engine) {
		mEngine = engine;

		// 読み込み順 ＝ 重なり順（下から）
		mTexBack = mEngine->LoadTexture("resources/ui/hp_back.png");   // バーの下地
		mTexLag = mEngine->LoadTexture("resources/ui/hp_lag.png");     // 減った分が遅れて縮む帯
		mTexFill = mEngine->LoadTexture("resources/ui/hp_fill.png");   // 現在の体力
		mTexTick = mEngine->LoadTexture("resources/ui/hp_tick.png");   // 1目盛りごとの区切り線
		mTexFrame = mEngine->LoadTexture("resources/ui/hp_frame.png"); // 枠と「HP」の文字

		mAimModel = mEngine->LoadModel("resources/ui/aim_arrow.fbx");

		mHp = -1;
		mLagRate = 1.0f;
	}

	// 毎フレーム、自機の体力を渡す
	void Update(int hp, int maxHp, float dt) {
		mMaxHp = (std::max)(maxHp, 1);
		const float rate = Rate(hp);

		// 体力が減った瞬間：バーを一瞬白く光らせ、遅れて縮む帯を少し待たせる
		if (mHp >= 0 && hp < mHp) {
			mFlashTimer = kFlashTime;
			mLagWait = kLagWaitTime;
		}
		mHp = hp;

		// 遅れて縮む帯：待ち時間のあとで現在値まで追いつく（回復したときはすぐ合わせる）
		if (mLagRate < rate) {
			mLagRate = rate;
		}
		else if (mLagWait > 0.0f) {
			mLagWait -= dt;
		}
		else {
			mLagRate = (std::max)(rate, mLagRate - kLagSpeed * dt);
		}

		mFlashTimer = (std::max)(0.0f, mFlashTimer - dt);
		mTime += dt;
	}

	// GameScene の Draw の最後で呼ぶ
	void Draw(const Vector3& playerPosition, const Vector3& aimDirection) {
		DrawAim(playerPosition, aimDirection);
		DrawHpBar();
	}

private:

	float Rate(int hp) const {
		return std::clamp(float(hp) / float(mMaxHp), 0.0f, 1.0f);
	}

	void DrawHpBar() {
		const float rate = Rate(mHp);
		const Vector2 barPos = { kHudX + kBarOffsetX, kHudY + kBarOffsetY };

		// 下地
		mEngine->DrawSprite(barPos, 0.0f, kBarWidth, kBarHeight, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexBack);

		// 減った分の帯（薄いオレンジ）
		if (mLagRate > rate) {
			mEngine->DrawSprite(barPos, 0.0f, kBarWidth * mLagRate, kBarHeight,
				{ 1.0f, 0.75f, 0.45f, 0.9f }, mTexLag);
		}

		// 現在の体力
		if (rate > 0.0f) {
			mEngine->DrawSprite(barPos, 0.0f, kBarWidth * rate, kBarHeight, FillColor(rate), mTexFill);
		}

		// 区切り線（最大体力が多すぎると線だらけになるので20まで）
		if (mMaxHp <= 20) {
			for (int i = 1; i < mMaxHp; ++i) {
				const float x = barPos.x + kBarWidth * float(i) / float(mMaxHp) - 1.0f;
				mEngine->DrawSprite({ x, barPos.y }, 0.0f, 2.0f, kBarHeight, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexTick);
			}
		}

		// 枠（バーの部分は透明なので、下のバーが見える）
		mEngine->DrawSprite({ kHudX, kHudY }, 0.0f, kFrameWidth, kFrameHeight, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexFrame);
	}

	Vector4 FillColor(float rate) const {
		// ダメージ直後は白く光らせる
		if (mFlashTimer > 0.0f) {
			return { 1.0f, 1.0f, 1.0f, 1.0f };
		}
		if (rate > 0.5f) {
			return { 0.25f, 0.85f, 1.0f, 1.0f };   // 水色
		}
		if (rate > 0.25f) {
			return { 1.0f, 0.8f, 0.2f, 1.0f };     // 黄
		}
		// 残りわずか：赤を明滅させて目立たせる
		const float pulse = 0.75f + 0.25f * std::sin(mTime * 10.0f);
		return { 1.0f * pulse, 0.28f * pulse, 0.28f * pulse, 1.0f };
	}

	void DrawAim(const Vector3& playerPosition, const Vector3& aimDirection) {
		// 照準の入力がない（長さ0）ときは前の向きを使う
		if (aimDirection.x * aimDirection.x + aimDirection.z * aimDirection.z > 0.0001f) {
			mAimAngle = std::atan2(aimDirection.x, aimDirection.z);
		}

		// 矢印のモデルは +Z 方向に伸びているので、Y軸回りに回すだけで照準の方向を指す
		mEngine->DrawModel(
			mAimModel,
			{ playerPosition.x, 0.0f, playerPosition.z },
			{ 0.0f, mAimAngle, 0.0f },
			{ 1.0f, 1.0f, 1.0f },
			{ 1.0f, 1.0f, 1.0f, 1.0f });
	}

private:

	ShizukuEngine* mEngine = nullptr;

	// テクスチャ・モデル
	int mTexBack = -1;
	int mTexLag = -1;
	int mTexFill = -1;
	int mTexTick = -1;
	int mTexFrame = -1;
	int mAimModel = -1;

	// 体力バーの状態
	int mHp = -1;
	int mMaxHp = 1;
	float mLagRate = 1.0f;
	float mLagWait = 0.0f;
	float mFlashTimer = 0.0f;
	float mTime = 0.0f;

	// 照準
	float mAimAngle = 0.0f;

	// 配置（画面は 1280x720、左上が原点）
	static constexpr float kHudX = 24.0f;        // 枠の左上
	static constexpr float kHudY = 24.0f;
	static constexpr float kFrameWidth = 384.0f; // 枠の画像サイズ
	static constexpr float kFrameHeight = 64.0f;
	static constexpr float kBarOffsetX = 64.0f;  // 枠の左上からバーの左上まで
	static constexpr float kBarOffsetY = 24.0f;
	static constexpr float kBarWidth = 300.0f;   // バーの大きさ
	static constexpr float kBarHeight = 20.0f;

	// 演出の時間
	static constexpr float kFlashTime = 0.12f;   // ダメージ時に白く光る時間
	static constexpr float kLagWaitTime = 0.4f;  // 減った分の帯が縮み始めるまで
	static constexpr float kLagSpeed = 0.8f;     // 減った分の帯が縮む速さ（1秒でバー全体の割合）
};
