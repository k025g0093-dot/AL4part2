#include "TitleScene.h"

TitleScene::~TitleScene() {
	// 鳴らしっぱなしにならないよう、止めてからデータを解放する
	if (mEngine) {
		mEngine->SoundStop(mBgmVoice);
		mBgmVoice = nullptr;
		mEngine->UnloadSound(&mBgm);
	}
}

void TitleScene::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	// スプライトはテクスチャ番号の小さい順に描かれるので、
	//  選択の四角 → タイトル → チュートリアル → フェード の順に読み込んで重なり順を決めている
	selectUI = mEngine->LoadTexture("resources/white1x1.png");
	titleUI = mEngine->LoadTexture("resources/TITLE.png");
	tutorialUI = mEngine->LoadTexture("resources/TUTORIAL.png");

	// 背景の空
	mSkyDome.Initialize(mEngine, false); // 空のライティングを切る

	//BGM（ループ）
	mBgm = mEngine->LoadSound("resources/sound/TitleAndSelect.wav");
	mBgmVoice = mEngine->SoundPlay(mBgm, true);

	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

}

void TitleScene::Update(float dt) {

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		UpdateTitleUI();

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

	// 背景の空
	mSkyDome.Draw();

	if (isTutorial) {
		// チュートリアル（操作説明）。画面と同じ 1280x720 の画像なので、左上に合わせて全体に描く
		mEngine->DrawSprite(
			{ 0,0 }, 0, 1280, 720,
			{ 1,1,1,1 },
			tutorialUI
		);
	}
	else {
		// 選んでいる項目の後ろの四角（点滅）
		mEngine->DrawSprite(
			mSelectCursorPos, 0, mSelectCursorScale.x, mSelectCursorScale.y,
			{ 0.3f, 0.3f, 0.3f, mSelectAlpha },
			selectUI
		);

		// タイトル画面（画面と同じ 1280x720 の画像なので、左上に合わせて全体に描く）
		mEngine->DrawSprite(
			{ 0,0 }, 0, 1280, 720,
			{ 1,1,1,1 },
			titleUI
		);
	}

	mFade->Draw();
}

void TitleScene::UpdateTitleUI() {

	/*チュートリアル表示中は、SPACE / A / B でタイトルのメニューに戻る*/
	if (isTutorial) {
		if (mEngine->GetInput().GetKeyDown(VK_SPACE) ||
			mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_A) ||
			mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_B)) {
			isTutorial = false;
		}
		return;
	}

	int nextIndex = mSelectIndex;

	if (mEngine->GetInput().GetKeyDown('W')
		|| mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_DPAD_UP)) {

		nextIndex = mSelectIndex - 1;
		if (nextIndex < 0) {
			nextIndex = mMaxSelectIndex;
		}
	}
	if (mEngine->GetInput().GetKeyDown('S')
		|| mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_DPAD_DOWN)) {

		nextIndex = mSelectIndex + 1;
		if (nextIndex > mMaxSelectIndex) {
			nextIndex = 0;
		}
	}

	/*選んでいる項目が変わったら、四角を移動する（大きさは画像の文字に合わせてある）*/
	if (nextIndex != mSelectIndex) {
		mSelectIndex = nextIndex;
		mSelectAlpha = 0.5f;
		if (mSelectIndex == 0) {
			// GAME START
			mSelectCursorPos = { 380,362 };
			mSelectCursorScale = { 450,90 };
		}
		else if (mSelectIndex == 1) {
			// TUTORIAL
			mSelectCursorPos = { 380,468 };
			mSelectCursorScale = { 375,90 };
		}
	}

	/*SPACE / A で決定*/
	if (mEngine->GetInput().GetKeyDown(VK_SPACE) ||
		mEngine->GetInput().GetPadButtonDown(XINPUT_GAMEPAD_A)) {
		switch (mSelectIndex)
		{
		case 0:
			// ゲーム開始
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese = Phese::kFadeOut;
			break;
		case 1:
			// チュートリアルを表示（同じ押した瞬間で戻らないよう、戻る判定は次のフレームから）
			isTutorial = true;
			break;
		default:
			break;
		}
	}

	/*四角を点滅させる*/
	mSelectAlpha -= mAlphaSpeed;
	if (mSelectAlpha < 0.2f) {
		mAlphaSpeed *= -1;
	}
	else if (mSelectAlpha > 0.8f) {
		mAlphaSpeed *= -1;
	}
}
