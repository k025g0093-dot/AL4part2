#include "TitleScene.h"
#include <algorithm>
#include <cmath>

// UIの配置（画面は 1280x720、スプライトは左上が基準）
namespace {
	constexpr float kScreenW = 1280.0f;
	constexpr float kScreenH = 720.0f;
	constexpr float kLogoW = 1065.0f;   // ロゴ画像の大きさ
	constexpr float kLogoH = 224.0f;
	constexpr float kLogoY = 150.0f;   // ロゴの上端
	constexpr float kPromptW = 484.0f; // PRESS SPACE の画像の大きさ
	constexpr float kPromptH = 62.0f;
	constexpr float kPromptY = 480.0f;
	constexpr float kControlsW = 583.0f; // 操作説明の画像の大きさ
	constexpr float kControlsH = 57.0f;
	constexpr float kControlsY = 630.0f;
}

void TitleScene::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	//UIの画像読み込み（フェードより先に読み込み、フェードが一番上に描かれるようにする）
	mTexBackground = mEngine->LoadTexture("resources/ui/title_bg.png");
	mTexLogo = mEngine->LoadTexture("resources/ui/title_logo.png");
	mTexControls = mEngine->LoadTexture("resources/ui/title_controls.png");
	mTexPrompt = mEngine->LoadTexture("resources/ui/press_space_start.png");

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

}

void TitleScene::Update(float dt) {

	mUiTime += dt;

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		if (mEngine->GetInput().GetKeyDown(VK_SPACE)) {
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese=Phese::kFadeOut;
		}

		break;
	case Phese::kFadeOut:

		if (mFade->IsFinished()) {
			isFinished = true;
		}

		break;
	default:
		break;
	}



}

void TitleScene::Draw() {

	// 背景
	mEngine->DrawSprite({ 0.0f, 0.0f }, 0.0f, kScreenW, kScreenH, { 1.0f, 1.0f, 1.0f, 1.0f }, mTexBackground);

	// ロゴ：最初の0.8秒でふわっと現れ、そのあとはゆっくり上下に揺れる
	const float logoAlpha = std::clamp(mUiTime / 0.8f, 0.0f, 1.0f);
	const float logoY = kLogoY + std::sin(mUiTime * 2.0f) * 6.0f;
	mEngine->DrawSprite({ (kScreenW - kLogoW) * 0.5f, logoY }, 0.0f, kLogoW, kLogoH, { 1.0f, 1.0f, 1.0f, logoAlpha }, mTexLogo);

	// 操作説明
	mEngine->DrawSprite({ (kScreenW - kControlsW) * 0.5f, kControlsY }, 0.0f, kControlsW, kControlsH, { 1.0f, 1.0f, 1.0f, logoAlpha }, mTexControls);

	// PRESS SPACE：入力を受け付けている間だけ点滅させる
	if (mPhese == Phese::kMain) {
		const float blink = 0.35f + 0.65f * std::abs(std::sin(mUiTime * 3.0f));
		mEngine->DrawSprite({ (kScreenW - kPromptW) * 0.5f, kPromptY }, 0.0f, kPromptW, kPromptH, { 1.0f, 1.0f, 1.0f, blink }, mTexPrompt);
	}

	mFade->Draw();
}