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

	XMFLOAT3 GetPosition()
	{
		return XMFLOAT3{ transform_Owan.position_.x - 2.5f,
						 transform_Owan.position_.y ,
						 transform_Owan.position_.z + 3.0f };
	}
	XMFLOAT3 GetOwanPosition()
	{
		return XMFLOAT3{ transform_Owan.position_.x ,
						 transform_Owan.position_.y + 1.0f,
						 transform_Owan.position_.z };
	}
private:
	int hModel_;
	int hModel_Owan;
	int camType_;
	void SetFixedCam();//固定カメラの処理
	Transform transform_Owan;
};