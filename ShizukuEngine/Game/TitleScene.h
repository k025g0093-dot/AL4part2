#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"

class TitleScene : public IScene
{

public:

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	//素材（モデルど）int型で指定
	//UI（スプライトは同じ描画順の中でテクスチャ番号の小さい順に描かれるので、
	//  背景 → ロゴ → 文字 → フェード の順に読み込んで重なり順を決めている）
	int mTexBackground = -1;
	int mTexLogo = -1;
	int mTexPrompt = -1;
	int mTexControls = -1;
	float mUiTime = 0.0f; // ロゴや点滅の演出用



	//ゲームの状態
	bool isFinished = false;


};

