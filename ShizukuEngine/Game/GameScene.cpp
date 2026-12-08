#include "GameScene.h"
#include <algorithm>

GameScene::~GameScene() {
	// 鳴らしっぱなしにならないよう、止めてからデータを解放する
	// （先にデータを解放すると、鳴っている途中の音が消えたデータを読みにいって壊れる）
	if (mEngine) {
		mEngine->SoundStop(mBgmVoice);
		mBgmVoice = nullptr;
		for (IXAudio2SourceVoice* voice : mSeVoices) {
			mEngine->SoundStop(voice);
		}
		mSeVoices.clear();
		mEngine->UnloadSound(&mBgm);
		mEngine->UnloadSound(&mEnemyDeathSe);
	}
}

void GameScene::Initialize(ShizukuEngine* engine) {
	mEngine = engine;

	//モデル読み込み
	field = mEngine->LoadModel("resources/field/field.obj");
	// 自機のモデル（player.obj / player.mtl / playerMaterial.png）
	player = mEngine->LoadModel("resources/player/player.obj");

	bulletModel = mEngine->LoadModel("resources/bullet/bullet.fbx");
	enemyMode = mEngine->LoadModel("resources/enemy/enemy.fbx");
	chargeWarningModel = mEngine->LoadModel("resources/enemy/charge_warning.fbx");
	fenceModel = mEngine->LoadModel("resources/electric_fence/electric_fence.fbx");
	explosionModel = mEngine->LoadModel("resources/Explosion.fbx");
	explosionRing = mEngine->LoadModel("resources/ExplosionRing.fbx");
	mAttackEffect = mEngine->LoadModel("resources/BigBossAttackEffect.fbx");

	allyEnemys.clear();

	mSpawnCount = 0;

	//音（BGM はループ）
	mBgm = mEngine->LoadSound("resources/sound/GamePlaye.wav");
	mEnemyDeathSe = mEngine->LoadSound("resources/sound/EnemyDeth.wav");
	mBgmVoice = mEngine->SoundPlay(mBgm, true);

	mPlayer.Initialize(player, -1, Vector3{ 0.0f,0.0f,0.0f });
	mFollowCamera.Initialize(mPlayer.GetPosition());

	mBigBoss.Initialize(enemyMode, -1, Vector3{ 0.0f,0.0f,20.0f });
	mBigBoss.SetExplosionModel(explosionModel);
	mBigBoss.SetExplosionRingMode(explosionRing);
	mBigBoss.AttackEffect(mAttackEffect);

	// HUDの画像・モデル読み込み
	mHud.Initialize(mEngine);

	// フェードはHUDより後に読み込む（テクスチャ番号が大きいほど上に描かれるため）
	mFade = new Fade();
	mFade->Initialize(mEngine);
	mFade->Start(Fade::Status::FadeIn, 1.0f);

	/*カメラの初期化*/
	mFollowCamera.Initialize(mPlayer.GetPosition());
	mEngine->GetCamera().SetCameraPos(
		mFollowCamera.Update(mPlayer.GetPosition())
	);

}

void GameScene::Update(float dt) {

	mFade->Update();

	switch (mPhese)
	{
	case Phese::kFadeIn:

		if (mFade->IsFinished()) {
			mPhese = Phese::kMain;
		}

		break;
	case Phese::kMain:

		Run(dt);

		if (!mPlayer.IsAlive()) {
			mIsClear = false;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese = Phese::kFadeOut;
		}

		if (!mBigBoss.IsAlive()) {
			mIsClear = true;
			mFade->Start(Fade::Status::FadeOut, 1.0f);
			mPhese = Phese::kFadeOut;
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

void GameScene::Draw() {

	mFade->Draw();

	mEngine->DrawModel(field, {}, {}, { 1,1,1 }, { 1,1,1,1 });

	mEngine->DrawModel(fenceModel, {}, {}, { 1,1,1 }, { 1,1,1,1 });

	mPlayer.Draw(mEngine);

	mBigBoss.Draw(mEngine);

	for (PlayerBullet* bullet : allyBullets) {
		mEngine->DrawModel(
			bulletModel, bullet->GetPosition(),
			{ 0.0f, bullet->GetRotationY(), 0.0f },
			{ 1,1,1 }, { 1,1,1,1 });
	}

	for (Enemy* enemy : allyEnemys) {
		enemy->Draw(mEngine);
	}
	for (MiniBoss* miniBoss : allyMiniBoss) {
		miniBoss->Draw(mEngine);
	}

	// HUD（照準の向き表示と体力バー）
	mHud.Draw(mPlayer.GetPosition(), mAimDirection);
}

void GameScene::Run(float dt) {

	// 鳴り終わった効果音を片付ける
	UpdateSe();

	PlayerCommand cmd = mInputMapper.Make(mEngine->GetInput());
	mPlayer.Update(cmd, dt);

	// HUD用に照準の向きと体力を渡す
	mAimDirection = cmd.aim;
	mHud.Update(mPlayer.GetHp(), mPlayer.GetMaxHp(), dt);
	mHud.UpdateBoss(mBigBoss.GetHp(), mBigBoss.GetMaxHp(), dt);

	mBigBoss.Update(mPlayer.GetPosition(), dt);


	if (mPlayer.IsShotThisFrame()) {
		PlayerBullet* newBullet = new PlayerBullet();
		newBullet->Initialize(bulletModel, mPlayer.GetPosition(), cmd.aim);
		AddAllyBullet(newBullet);
	}

	mEngine->GetCamera().SetCameraPos(
		mFollowCamera.Update(mPlayer.GetPosition())
	);


	allyBullets.remove_if([](PlayerBullet* bullet) {
		if (!bullet->IsAcctiveFrame()) {
			delete bullet;
			return true;
		}
		return false;
		});

	allyEnemys.remove_if([this](Enemy* enemy) {
		if (!enemy->IsAlive()) {

			PlaySe(mEnemyDeathSe); // 敵が倒れたときの音
			delete enemy;
			mEnemiesDefeated++;
			return true;
		}
		return false;
		});

	allyMiniBoss.remove_if([this](MiniBoss* miniBoss) {
		if (!miniBoss->IsAlive()) {

			PlaySe(mEnemyDeathSe); // 敵が倒れたときの音
			delete miniBoss;
			mEnemiesDefeated++;
			return true;
		}
		return false;
		});


	intervalMarkupRate = 1.0f - (mEnemiesDefeated - 10) * 0.05f;
	if (intervalMarkupRate < 0.1f) {
		intervalMarkupRate = 0.1f;
	}

	mPlayer.SetFireInterval(intervalMarkupRate);

	for (PlayerBullet* bullet : allyBullets) {
		bullet->Update(dt);
	}

	for (Enemy* enemy : allyEnemys) {
		enemy->Update(mPlayer.GetPosition(), dt);
	}

	for (MiniBoss* miniBoss : allyMiniBoss) {
		miniBoss->Update(mPlayer.GetPosition(), dt);
	}

	mSpawnTimer += dt;
	if (mSpawnTimer >= mSpawnInterval) {
		mSpawnTimer = 0.0f;
		if (allyEnemys.size() < mMaxEnemyCount) {
			SpwanEnemy();
		}
	}

	mMiniBossSpawnTimer += dt;
	if (mMiniBossSpawnTimer >= mMiniBossSpawnInterval) {
		mMiniBossSpawnTimer = 0.0f;
		if (allyMiniBoss.size() < mMaxMiniBoss) {
			SpwanMiniBoss();
		}
	}

	AllCollision();

}




void GameScene::PlaySe(const SoundData& se) {
	IXAudio2SourceVoice* voice = mEngine->SoundPlay(se);
	if (voice) {
		mSeVoices.push_back(voice);
	}
}

void GameScene::UpdateSe() {
	// 再生が終わった（残りのデータがない）ボイスを破棄する
	// （SoundPlay は鳴らすたびにボイスを1つ作るので、片付けないと敵を倒すたびに増え続ける）
	mSeVoices.erase(
		std::remove_if(mSeVoices.begin(), mSeVoices.end(),
			[this](IXAudio2SourceVoice* voice) {
				XAUDIO2_VOICE_STATE state{};
				voice->GetState(&state);
				if (state.BuffersQueued == 0) {
					mEngine->SoundStop(voice);
					return true;
				}
				return false;
			}),
		mSeVoices.end());
}

void GameScene::AddAllyBullet(PlayerBullet* bullet) {
	allyBullets.push_back(bullet);
}

void GameScene::SpwanEnemy() {
	Vector3 spawnPosition{};
	Enemy::Type type = Enemy::Type::kChase;
	switch (mSpawnCount % 4)
	{
	case 0:
		spawnPosition = { 25.0f,0.0f,25.0f };
		break;
	case 1:
		spawnPosition = { -25.0f,0.0f,25.0f };
		break;
	case 2:
		spawnPosition = { 25.0f,0.0f,-25.0f };
		break;
	case 3:
		spawnPosition = { -25.0f,0.0f,-25.0f };
		break;
	default:
		break;
	}
	if (mSpawnCount % 5 == 1) {
		type = Enemy::Type::kRanged;
	}
	// ザコ敵生成
	Enemy* newEnemy = new Enemy();
	newEnemy->Initialize(
		enemyMode, -1,
		spawnPosition,
		type
	);
	allyEnemys.push_back(newEnemy);
	mSpawnCount++;
}


void GameScene::SpwanMiniBoss() {

	Vector3 spawnPosition{};

	spawnPosition.x = mEngine->RandomFloat(mPlayer.GetPosition().x - 20, mPlayer.GetPosition().x + 20);
	spawnPosition.y = 0.0f;
	spawnPosition.z = mEngine->RandomFloat(mPlayer.GetPosition().z - 20, mPlayer.GetPosition().z + 20);

	MiniBoss* newMiniBoss = new MiniBoss();
	newMiniBoss->Initialize(
		enemyMode, -1,
		spawnPosition
	);
	newMiniBoss->SetWarningModel(chargeWarningModel);
	allyMiniBoss.push_back(newMiniBoss);
	mSpawnCount++;

}

/*当たり判定*/

void GameScene::AllCollision() {

	/*敵とプレイヤーの当たり判定*/
	for (Enemy* enemy : allyEnemys) {
		OBB enemyObb{};
		enemyObb.center = enemy->GetPosition();
		enemyObb.orientations[0] = { 1,0,0 };
		enemyObb.orientations[1] = { 0,1,1 };
		enemyObb.orientations[2] = { 0,0,1 };
		enemyObb.size = { 1.0f,1.0f,1.0f };

		OBB playerObb{};
		playerObb.center = mPlayer.GetPosition();
		playerObb.orientations[0] = { 1,0,0 };
		playerObb.orientations[1] = { 0,1,1 };
		playerObb.orientations[2] = { 0,0,1 };
		playerObb.size = { 1.0f,1.0f,1.0f };

		if (mEngine->IsOBBToOBB(playerObb, enemyObb)) {
			mPlayer.UpDateDamage();
		}
	}

	/*敵とプレイヤーの弾の当たり判定*/
	for (Enemy* enemy : allyEnemys) {
		OBB enemyObb{};
		enemyObb.center = enemy->GetPosition();
		enemyObb.orientations[0] = { 1,0,0 };
		enemyObb.orientations[1] = { 0,1,1 };
		enemyObb.orientations[2] = { 0,0,1 };
		enemyObb.size = { 1.0f,1.0f,1.0f };
		for (PlayerBullet* bullet : allyBullets) {

			OBB playerBulletObb{};
			playerBulletObb.center = bullet->GetPosition();
			playerBulletObb.orientations[0] = { 1,0,0 };
			playerBulletObb.orientations[1] = { 0,1,1 };
			playerBulletObb.orientations[2] = { 0,0,1 };
			playerBulletObb.size = { 1.0f,1.0f,1.0f };

			if (mEngine->IsOBBToOBB(playerBulletObb, enemyObb)) {
				enemy->UpDateDamage();
			}
		}
	}

	/*ミニボスとの当たり判定、攻撃中のみ有効*/
	for (MiniBoss* miniBoss : allyMiniBoss) {
		OBB miniBossObb{};
		miniBossObb.center = miniBoss->GetPosition();
		miniBossObb.orientations[0] = { 1,0,0 };
		miniBossObb.orientations[1] = { 0,1,1 };
		miniBossObb.orientations[2] = { 0,0,1 };
		miniBossObb.size = { 2.5f,2.5f,2.5f };

		OBB playerObb{};
		playerObb.center = mPlayer.GetPosition();
		playerObb.orientations[0] = { 1,0,0 };
		playerObb.orientations[1] = { 0,1,1 };
		playerObb.orientations[2] = { 0,0,1 };
		playerObb.size = { 1.0f,1.0f,1.0f };

		if (!miniBoss->IsAttack()) { continue; }

		if (mEngine->IsOBBToOBB(playerObb, miniBossObb)) {
			mPlayer.UpDateDamage();
		}
	}

	/*敵とプレイヤーの弾の当たり判定*/
	for (MiniBoss* miniBoss : allyMiniBoss) {
		OBB miniBossObb{};
		miniBossObb.center = miniBoss->GetPosition();
		miniBossObb.orientations[0] = { 1,0,0 };
		miniBossObb.orientations[1] = { 0,1,1 };
		miniBossObb.orientations[2] = { 0,0,1 };
		miniBossObb.size = { 2.5f,2.5f,2.5f };
		for (PlayerBullet* bullet : allyBullets) {

			OBB playerBulletObb{};
			playerBulletObb.center = bullet->GetPosition();
			playerBulletObb.orientations[0] = { 1,0,0 };
			playerBulletObb.orientations[1] = { 0,1,1 };
			playerBulletObb.orientations[2] = { 0,0,1 };
			playerBulletObb.size = { 1.0f,1.0f,1.0f };

			if (mEngine->IsOBBToOBB(playerBulletObb, miniBossObb)) {
				miniBoss->UpDateDamage();
			}
		}
	}

	{/*ボスの攻撃とプレイヤーの当たり判定*/
		OBB bigBossObb{};
		bigBossObb.center = mBigBoss.GetPosition();
		bigBossObb.orientations[0] = { 1,0,0 };
		bigBossObb.orientations[1] = { 0,1,1 };
		bigBossObb.orientations[2] = { 0,0,1 };
		bigBossObb.size = { 2.5f,2.5f,2.5f };

		OBB playerObb{};
		playerObb.center = mPlayer.GetPosition();
		playerObb.orientations[0] = { 1,0,0 };
		playerObb.orientations[1] = { 0,1,1 };
		playerObb.orientations[2] = { 0,0,1 };
		playerObb.size = { 1.0f,1.0f,1.0f };

		if (mBigBoss.IsAttack()) {
			if (mEngine->IsOBBToOBB(playerObb, bigBossObb)) {
				mPlayer.UpDateDamage();
			}
		}

	}

	{
		OBB bigBossObb{};
		bigBossObb.center = mBigBoss.GetPosition();
		bigBossObb.orientations[0] = { 1,0,0 };
		bigBossObb.orientations[1] = { 0,1,1 };
		bigBossObb.orientations[2] = { 0,0,1 };
		bigBossObb.size = { 2.5f,2.5f,2.5f };
		for (PlayerBullet* bullet : allyBullets) {

			OBB playerBulletObb{};
			playerBulletObb.center = bullet->GetPosition();
			playerBulletObb.orientations[0] = { 1,0,0 };
			playerBulletObb.orientations[1] = { 0,1,1 };
			playerBulletObb.orientations[2] = { 0,0,1 };
			playerBulletObb.size = { 1.0f,1.0f,1.0f };

			if (mEngine->IsOBBToOBB(playerBulletObb, bigBossObb)) {
				mBigBoss.UpDateDamage();
			}
		}
	}

	/*ビッグボスの爆発当たり判定*/
	{
		if (mBigBoss.IsBomber()) {

			float distance = Length(SubtractVector3(mPlayer.GetPosition(), mBigBoss.GetPosition()));

			if (distance <= mPlayer.GetRadius() 
				+ mBigBoss.GetExplosionRadius()) {
				mPlayer.UpDateDamage();
			}
		}
	}
}