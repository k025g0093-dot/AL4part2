#pragma once
#include "../../ShizukuEngine/ShizukuEngine.h"
#include <algorithm>
#include <cmath>

/*
 * ゲーム画面のHUD
 *  ・自機の体力バー（画面左上）
 *  ・ボスの体力バー（画面下中央。ボスが生きている間だけ表示）
 *  ・照準の向き表示（自機の足元から照準の方向へ伸びる矢印）
 *
 * スプライトは「描画順が同じなら テクスチャ番号の小さい順」に描かれるため、
 * 下地 → バー → 文字 の順でテクスチャを読み込んで重なり順を決めている。
 */
class GameHud
{
public:

	void Initialize(ShizukuEngine* engine) {
		mEngine = engine;

		// 読み込み順 ＝ 重なり順（下から）
		mTexBack = mEngine->LoadTexture("resources/ui/bar_back.png");       // バーの下地
		mTexFill = mEngine->LoadTexture("resources/ui/bar_fill.png");       // バー本体（色は描画時に指定）
		mTexLabelHp = mEngine->LoadTexture("resources/ui/label_hp.png");    // 「HP」
		mTexLabelBoss = mEngine->LoadTexture("resources/ui/label_boss.png");// 「BOSS」

		mAimModel = mEngine->LoadModel("resources/ui/aim_arrow.fbx");

		mPlayerHp = 0;
		mPlayerMaxHp = 1;
		mBossHp = 0;
		mBossMaxHp = 1;
	}

	// 毎フレーム、自機の体力を渡す
	void Update(int hp, int maxHp, float /*dt*/) {
		mPlayerHp = hp;
		mPlayerMaxHp = (std::max)(maxHp, 1);
	}

	// 毎フレーム、ボスの体力を渡す
	void UpdateBoss(int hp, int maxHp, float /*dt*/) {
		mBossHp = hp;
		mBossMaxHp = (std::max)(maxHp, 1);
	}

	// GameScene の Draw の最後で呼ぶ
	void Draw(const Vector3& playerPosition, const Vector3& aimDirection) {
		DrawAim(playerPosition, aimDirection);

		// 自機（左上）
		DrawBar(kPlayerBarX, kPlayerBarY, kPlayerBarWidth, mPlayerHp, mPlayerMaxHp, { 0.3f, 0.8f, 1.0f, 1.0f });
		mEngine->DrawSprite({ kPlayerBarX - kLabelHpWidth - 8.0f, kPlayerBarY - 1.0f }, 0.0f,
			kLabelHpWidth, kLabelHeight, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexLabelHp);

		// ボス（下中央）。倒したら表示しない
		if (mBossHp > 0) {
			const float x = (kScreenWidth - kBossBarWidth) * 0.5f;
			DrawBar(x, kBossBarY, kBossBarWidth, mBossHp, mBossMaxHp, { 0.95f, 0.3f, 0.3f, 1.0f });
			mEngine->DrawSprite({ x - kLabelBossWidth - 8.0f, kBossBarY - 1.0f }, 0.0f,
				kLabelBossWidth, kLabelHeight, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexLabelBoss);
		}
	}

private:

	// 下地と、残り体力の割合だけ伸ばしたバーを描く
	void DrawBar(float x, float y, float width, int hp, int maxHp, const Vector4& color) {
		const float rate = std::clamp(float(hp) / float(maxHp), 0.0f, 1.0f);

		mEngine->DrawSprite({ x, y }, 0.0f, width, kBarHeight, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexBack);
		if (rate > 0.0f) {
			mEngine->DrawSprite({ x, y }, 0.0f, width * rate, kBarHeight, color, mTexFill);
		}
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
	int mTexFill = -1;
	int mTexLabelHp = -1;
	int mTexLabelBoss = -1;
	int mAimModel = -1;

	// 体力
	int mPlayerHp = 0;
	int mPlayerMaxHp = 1;
	int mBossHp = 0;
	int mBossMaxHp = 1;

	// 照準
	float mAimAngle = 0.0f;

	// 配置（画面は 1280x720、左上が原点）
	static constexpr float kScreenWidth = 1280.0f;
	static constexpr float kBarHeight = 16.0f;

	static constexpr float kPlayerBarX = 64.0f;      // 自機のバーの左上（左に「HP」）
	static constexpr float kPlayerBarY = 28.0f;
	static constexpr float kPlayerBarWidth = 300.0f;

	static constexpr float kBossBarY = 680.0f;       // ボスのバーの上端（左に「BOSS」）
	static constexpr float kBossBarWidth = 600.0f;

	static constexpr float kLabelHpWidth = 32.0f;    // 文字の画像サイズ
	static constexpr float kLabelBossWidth = 58.0f;
	static constexpr float kLabelHeight = 17.0f;
};
