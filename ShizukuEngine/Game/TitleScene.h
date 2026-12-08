#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"
#include "SkyDome.h"

class TitleScene : public IScene
{

public:

	~TitleScene() override;

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

private:

	// メニューの選択（GAME START / TUTORIAL）と、チュートリアルの表示・戻る操作
	void UpdateTitleUI();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	SkyDome mSkyDome; // 背景の空

	//素材（モデルど）int型で指定
	int selectUI = 0;   // 選んでいる項目の後ろに出す四角（white1x1）
	int titleUI = 0;    // タイトル画面の画像（タイトル名・GAME START・TUTORIAL・操作）
	int tutorialUI = 0; // チュートリアル（操作説明）の画像

	/*メニューの選択*/
	int mSelectIndex = 0;              // 0：GAME START、1：TUTORIAL
	const int mMaxSelectIndex = 1;
	Vector2 mSelectCursorPos = { 380,362 };   // 四角の左上（最初は GAME START の位置）
	Vector2 mSelectCursorScale = { 450,90 };  // 四角の大きさ
	float mSelectAlpha = 0.5f;
	float mAlphaSpeed = 0.012f;

	bool isTutorial = false; // チュートリアルを表示しているか

	/*BGM（TitleAndSelect.wav）*/
	SoundData mBgm{};
	IXAudio2SourceVoice* mBgmVoice = nullptr;



	//ゲームの状態
	bool isFinished = false;


};

