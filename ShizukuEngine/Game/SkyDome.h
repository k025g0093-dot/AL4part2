#pragma once
#include "../ShizukuEngine/ShizukuEngine.h"

class SkyDome
{
public:

	// lightUse：ライティングするか
	void Initialize(ShizukuEngine* engine, bool lightUse = true) {
		mEngine = engine;
		mLightUse = lightUse;
		mModel = mEngine->LoadModel("resources/skyDome/skyDome.fbx");
		mTexture = mEngine->LoadTexture("resources/skyDome/sky_Dome1.png");
	}

	void Draw() {
		mEngine->DrawModel(
			mModel,
			{ 0.0f, 0.0f, 0.0f },
			{ 0.0f, 0.0f, 0.0f },
			{ kScale, kScale, kScale },
			{ 1.0f, 1.0f, 1.0f, 1.0f },
			mLightUse,
			mTexture);
	}

private:

	ShizukuEngine* mEngine = nullptr;
	int mModel = -1;
	int mTexture = -1;
	bool mLightUse = true;

	static constexpr float kScale = 1.00f;
};
