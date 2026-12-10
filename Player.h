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

	void OnCollision(GameObject* pTarget);

	XMFLOAT3 GetPosition()
	{
		return XMFLOAT3{ transform_.position_.x ,
						 transform_.position_.y + 0.1f ,
						 transform_.position_.z };
	}
	XMFLOAT3 GetOwanPosition()
	{
		return XMFLOAT3{ transform_Owan.position_.x ,
						 transform_Owan.position_.y + 1.0f,
						 transform_Owan.position_.z };
	}

	float GetHitPoint() { return HitPoint; }
	float GetTimer() { return PlayTime; }
	void AddHitPoint(float HP);
	void AddPlayTime(float time);

private:
	int hModel_;
	int hModel_Brake;
	int hModel_Owan;
	int camType_;
	float HitPoint;
	float PlayTime;
	void SetFixedCam();//固定カメラの処理
	Transform transform_Owan;
};