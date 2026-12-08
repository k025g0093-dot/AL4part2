#pragma once
#include "IScene.h"
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"
#include "SkyDome.h"

class GameOver : public IScene
{

public:

	~GameOver() override;

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsTitle()const { return isTitle; }


private:
	void UpdateGameOverUI();

private:

	ShizukuEngine* mEngine = nullptr;

	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	SkyDome mSkyDome; // 背景の空

	//BGM（シーンに入ったらループ再生し、シーンを抜けるとき（デストラクタ）で止める）
	SoundData mBgm{};
	IXAudio2SourceVoice* mBgmVoice = nullptr;

	//素材（モデルど）int型で指定


	int selectUi = -1;
	int gameOverUI = 0;

	//ゲームの状態
	bool isFinished = false;

	/*各シーンへの移動*/

	bool isTitle = false;

	Vector2 mPauseCursorPos = { 440,307 };
	Vector2 mPauseCursorScale = { 370,100 };
	int mSelectIndex = 0;
	int mMaxSelectIndex = 1; // 選択肢は「コンティニュー(0)」「タイトル(1)」の2つ
	float mSelectAlpha = 0.7f;
	float mAlphaSpeed = 0.012f;


};

