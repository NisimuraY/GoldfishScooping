#pragma once
#include "Engine/GameObject.h"

class Player :
	public GameObject
{
public:

	Player(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;
private:
	int hModel_;
	int hModel_Owan;
	int camType_;
	void SetFixedCam();//固定カメラの処理
	Transform transform_Owan;
};