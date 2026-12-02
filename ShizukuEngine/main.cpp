#include "ShizukuEngine/ShizukuEngine.h"
#include "Game/GameScene.h"
#include "Game/TitleScene.h"
#include "Game/GameOver.h"
#include "Game/GameClear.h"

#include <Windows.h>
#include <memory>

const int32_t kClineWidth = 1280;
const int32_t kClineHeight = 720;

GameScene* gameScene = nullptr;
TitleScene* title = nullptr;
GameClear* clear = nullptr;
GameOver* gameOver = nullptr;


void ChangeScene();
void UpdateScene();
void DrawScene();

enum class Scene { kUnknown = 0, kTitle, kGame, kGameClear, kGameOver };

Scene scene = Scene::kTitle;
ShizukuEngine* engine = nullptr;


int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	engine = new ShizukuEngine(kClineWidth, kClineHeight, L"ShizukuEngine");
	title = new TitleScene();
	title->Initialize(engine);

	MSG msg{};
	while (msg.message != WM_QUIT) {
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
		else {

			engine->Update();

			ChangeScene();
			UpdateScene();


			engine->PreDraw();

			DrawScene();

			engine->PostDraw();

			if (engine->GetInput().GetKeyDown(VK_ESCAPE)) {
				break;
			}
		}
	}

	delete engine;

	return 0;
}



void ChangeScene() {

	switch (scene) {
	case Scene::kTitle:
		if (title->IsFinished()) {
			scene = Scene::kGame;
			delete title;
			title = nullptr;

			gameScene = new GameScene;
			gameScene->Initialize(engine);
		}
		break;
	case Scene::kGame:

		if (gameScene->IsClear()) {
			/*ゲームクリア時の処理*/
			if (gameScene->IsFinished()) {
				scene = Scene::kGameClear;
				delete gameScene;
				gameScene = nullptr;

				clear = new GameClear;
				clear->Initialize(engine);
			}

		}
		else {
			/*ゲームオーバー時の処理*/
			if (gameScene->IsFinished()) {
				scene = Scene::kGameOver;
				delete gameScene;
				gameScene = nullptr;

				gameOver = new GameOver;
				gameOver->Initialize(engine);
			}
		}
		break;

	case Scene::kGameOver:

		if (gameOver->IsFinished()) {
			scene = Scene::kTitle;
			delete gameOver;
			gameOver = nullptr;

			title = new TitleScene;
			title->Initialize(engine);
		}
		break;
	case Scene::kGameClear:
		if (clear->IsFinished()) {
			scene = Scene::kTitle;
			delete clear;
			clear = nullptr;
			title = new TitleScene;
			title->Initialize(engine);
		}
		break;

	default:
		break;
	}
}


#pragma region ゲームの更新処理
void UpdateScene() {
	switch (scene) {
	case Scene::kTitle: // タイトル

		title->Update(1.0f / 60.0f);
		break;
	case Scene::kGame: // ゲーム中

		gameScene->Update(1.0f / 60.0f);
		break;

	case Scene::kGameClear: // ゲームクリア
		clear->Update(1.0f / 60.0f);
		break;

	case Scene::kGameOver: // ゲームオーバー
		gameOver->Update(1.0f / 60.0f);
		break;

	default:
		break;
	}
}
#pragma endregion

#pragma region ゲームの描画
void DrawScene() {
	switch (scene) {
	case Scene::kTitle: // タイトル

		title->Draw();
		break;
	case Scene::kGame: // ゲーム中

		gameScene->Draw();
		break;
	case Scene::kGameClear: // ゲームクリア
		clear->Draw();
		break;

	case Scene::kGameOver: // ゲームオーバー
		gameOver->Draw();

		break;

	default:
		break;
	}
}
#pragma endregion

