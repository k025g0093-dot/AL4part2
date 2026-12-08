#pragma once
#include "IScene.h"
#include <vector>
#include "../ShizukuEngine/ShizukuEngine.h"
#include "Fade.h"
/*プレイヤー関係*/
#include "Player/Player.h"
#include "Player/PlayerBullet.h"
#include "Player/PlayerInputMapper.h"

/*敵関係*/
#include "Enemy/Enemy.h"
#include "Enemy/MiniBoss.h"
#include "Enemy/BigBoss.h"

/*カメラ*/
#include "FollowCamera.h"

/*UI*/
#include "UI/GameHud.h"

class GameScene : public IScene
{

public:

	~GameScene() override;

	void Initialize(ShizukuEngine* engine)override;
	void Update(float dt)override;
	void Draw()override;

	bool IsFinished()const { return isFinished; }

	bool IsClear()const { return mIsClear; }

private:

	void AddAllyBullet(PlayerBullet* bullet);
	void Run(float dt);
	void SpwanEnemy();
	void SpwanMiniBoss();
	void AllCollision();
	void PlaySe(const SoundData& se); // 効果音を鳴らす
	void UpdateSe();                   // 鳴り終わった効果音を片付ける


private:

	ShizukuEngine* mEngine = nullptr;
	
	Phese mPhese = Phese::kFadeIn;

	Fade* mFade = nullptr;

	Player mPlayer;
	std::list<PlayerBullet*>allyBullets;
	PlayerInputMapper mInputMapper;

	Enemy mEnemy;
	std::list<Enemy*>allyEnemys;

	MiniBoss mMiniBoss;
	std::list<MiniBoss*>allyMiniBoss;

	BigBoss mBigBoss;

	FollowCamera mFollowCamera;

	/*HUD（体力バー・照準の向き）*/
	GameHud mHud;
	Vector3 mAimDirection{ 0.0f, 0.0f, 1.0f };



	//素材（モデルど）int型で指定

	int field = 0;
	int player = 0;
	int dancce = 0;
	int bulletModel = 0;
	int enemyMode = 0;
	int chargeWarningModel = 0;
	int explosionModel = 0;
	int explosionRing = -1;
	int mAttackEffect = -1;

	/*音*/
	SoundData mBgm{};                             // ゲーム中のBGM（GamePlaye.wav）
	IXAudio2SourceVoice* mBgmVoice = nullptr;
	SoundData mEnemyDeathSe{};                    // 敵が倒れたときの音（EnemyDeth.wav）
	std::vector<IXAudio2SourceVoice*> mSeVoices;  // 鳴らしている効果音（鳴り終わったら破棄する）
	int fenceModel = 0;         // ステージ外周の電気柵（自機の移動範囲 ±50 に合わせてある）

	//ゲームの状態
	bool isFinished = false;
	bool mIsClear = false;

	/*エネミーの出現カウント*/
	int mSpawnCount = 0;
	float mSpawnTimer = 0.0f;
	float mSpawnInterval = 2.0f;


	float mMiniBossSpawnTimer = 0.0f;
	float mMiniBossSpawnInterval = 5.0f;


	int mEnemiesDefeated = 0;
	const int mMaxEnemyCount = 30;
	const int mMaxMiniBoss = 10;
	float intervalMarkupRate = 0.01f;
};

