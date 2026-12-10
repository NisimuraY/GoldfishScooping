#include "Player.h"
#include "Fish.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"
#include "Engine/Model.h"
#include "Engine/SceneManager.h"

#include <time.h>

namespace
{
	enum PLAYER_STATE
	{
		PLAYER_IDLE,
		PLAYER_BRAKE,
		PLAYER_SCOOP,
		PLAYER_SCOOP2,
		PLAYER_STATE_MAX
	};

	XMVECTOR vFront = { 0,0,1,0 };//ポイの前方向のベクトル
	const float moveSpeed = 0.2f;
	const float CAM_HEIGHT_BIAS = 0.2f;//カメラの高さのバイアス
	const float TPS_CAM_HEIGHT_BIAS = 6.0f;//三人称カメラの高さのバイアス
	const float TPS_CAM_BACK_BIAS = 14.0;//三人称カメラの後方バイアス
	enum CAM_TYPE
	{
		TPS_CAMROT,
		TPS_CAM,
		FIXED_CAM,
		CAM_TYPE_MAX
	};


	clock_t ElapsedTime;

	float ScPosY;
	bool scoop = false;

	const float PI = 3.14159265f;

	XMFLOAT3 old_pos;

	float old_pos_y = 0.0f;
	float old_pos_z = 0.0f;
	float old_rot_x = 0.0f;

	bool isHit;

	float PlusTime;
}

PLAYER_STATE pstate = PLAYER_STATE::PLAYER_IDLE;

Player::Player(GameObject* parent)
	:GameObject(parent, "Player"), hModel_(-1), camType_(TPS_CAMROT)
{
}

void Player::Initialize()
{

	hModel_ = Model::Load("Poi.fbx");
	BoxCollider* collision = new BoxCollider{
		XMFLOAT3{transform_.position_},
		XMFLOAT3{2.2f,0.2f,2.2f}
	};
	AddCollider(collision);
	BoxCollider* collision2 = new BoxCollider{
		XMFLOAT3{transform_.position_.x ,
				 transform_.position_.y,
				 transform_.position_.z + 1.35f},
		XMFLOAT3{1.6f,0.2f,0.5f}
	};
	AddCollider(collision2);
	BoxCollider* collision3 = new BoxCollider{
		XMFLOAT3{transform_.position_.x ,	
				 transform_.position_.y,
				 transform_.position_.z - 1.35f},
		XMFLOAT3{1.6f,0.2f,0.5f}
	};
	AddCollider(collision3);
	BoxCollider* collision4 = new BoxCollider{
		XMFLOAT3{transform_.position_.x - 1.35f,
				 transform_.position_.y,
				 transform_.position_.z},
		XMFLOAT3{0.5f,0.2f,1.6f}
	};
	AddCollider(collision4);
	BoxCollider* collision5 = new BoxCollider{
		XMFLOAT3{transform_.position_.x + 1.35f ,
				 transform_.position_.y,
				 transform_.position_.z},
		XMFLOAT3{0.5f,0.2f,1.6f}
	};
	AddCollider(collision5);

	hModel_Brake = Model::Load("Poi_Brake.fbx");

	HitPoint = 100.0f;
	ElapsedTime = clock();

	PlayTime = 61.0f;

	pstate = PLAYER_STATE::PLAYER_IDLE;
	ScPosY = 0.0f;

	hModel_Owan = Model::Load("Owan.fbx");
	
	transform_.position_ = { 3.0f,4.1f,-10.0f };
	transform_.rotate_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 0.6f,0.6f,0.6f };
	
	transform_Owan.position_ = { 0.0f,3.8f,0.0f };
	transform_Owan.scale_ = { 4.0f,2.0f,2.0f };

	PlusTime = 0.0f;
}

void Player::Update()
{
	if (Input::IsKeyDown(DIK_R))
	{
		transform_.position_ = { 3.0f,3.8f,-10.0f };
		transform_.rotate_ = { 0.0f,0.0f,0.0f };
	}

	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMMATRIX matRot = XMMatrixRotationY(XMConvertToRadians(transform_.rotate_.y));
	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

	if (Input::IsKeyDown(DIK_C))
	{
		camType_ = (camType_ + 1) % CAM_TYPE_MAX;
	}

	switch (camType_)
	{
	case TPS_CAM:
	{
		////三人称視点カメラ
		//XMFLOAT3 camPos = { transform_.position_.x - 6.0f,
		//					transform_.position_.y + 7.0f,
		//					transform_.position_.z + 5.0f };//ポイの位置をカメラの位置にする

		//camPos.y = camPos.y + TPS_CAM_HEIGHT_BIAS;
		//camPos.z = camPos.z - TPS_CAM_BACK_BIAS;
		//Camera::SetPosition(camPos);//カメラの位置をポイの位置にする
		//Camera::SetTarget(XMFLOAT3{
		//					transform_.position_.x - 6.0f,
		//					transform_.position_.y,
		//					transform_.position_.z + 5.0f });//カメラの位置をポイの位置にする

		//三人称視点(回転)カメラ
		XMFLOAT3 camPos = { transform_.position_.x,
							transform_.position_.y,
							transform_.position_.z };//ポイの位置をカメラの位置にする

		XMVECTOR vCAM = { 0.0f,2.0f,-6.0f,0.0f };//カメラの位置をポイの位置より少し後ろにする

		vCAM = XMVector3TransformCoord(vCAM, matRot);//ポイの回転をカメラに反映させる
		XMStoreFloat3(&camPos, vPos + vCAM);//カメラの位置をポイの位置に反映させる
		Camera::SetPosition(camPos);//カメラの位置をポイの位置にする

		Camera::SetTarget(XMFLOAT3{
					transform_.position_.x - 0.0f,
					transform_.position_.y + 0.0f,
					transform_.position_.z + 0.0f });//カメラの位置をポイの位置にする
	}
	break;

	case TPS_CAMROT:
	{
		//三人称視点(回転)カメラ
		XMFLOAT3 camPos = { transform_.position_.x,
							transform_.position_.y,
							transform_.position_.z };//ポイの位置をカメラの位置にする

		XMVECTOR vCAM = { 0.0f,14.0f,-14.0f,0.0f };//カメラの位置をポイの位置より少し後ろにする

		vCAM = XMVector3TransformCoord(vCAM, matRot);//ポイの回転をカメラに反映させる
		XMStoreFloat3(&camPos, vPos + vCAM);//カメラの位置をポイの位置に反映させる
		Camera::SetPosition(camPos);//カメラの位置をポイの位置にする

		Camera::SetTarget(XMFLOAT3{
					transform_.position_.x - 0.0f,
					transform_.position_.y + 0.0f,
					transform_.position_.z + 0.0f });//カメラの位置をポイの位置にする
	}
	break;

	case FIXED_CAM:
		//固定カメラ
		SetFixedCam();
	}


	// すくい動作1のときだけ移動を制限する（SCOOP2中は水中で動かせる仕様）
	if (pstate != PLAYER_STATE::PLAYER_SCOOP)
	{
		old_pos = transform_.position_;

		if (Input::IsKey(DIK_LEFT))
		{
			transform_.rotate_.y -= 2.0f;
		}
		if (Input::IsKey(DIK_RIGHT))
		{
			transform_.rotate_.y += 2.0f;
		}
		if (Input::IsKey(DIK_UP))
		{
			vPos = vPos + moveSpeed * vMove;
			XMStoreFloat3(&transform_.position_, vPos);//ストア:書き込み(格納)
		}
		if (Input::IsKey(DIK_DOWN))
		{
			vPos = vPos - moveSpeed * vMove;
			XMStoreFloat3(&transform_.position_, vPos);//ストア:書き込み(格納)
		}
	}

	// 待機中（PLAYER_IDLE）のときだけアクションを開始できるようにする
	if (pstate == PLAYER_STATE::PLAYER_IDLE)
	{
		if (Input::IsKeyDown(DIK_S))
		{
			old_pos_y = transform_.position_.y;
			old_pos_z = transform_.position_.z;
			old_rot_x = transform_.rotate_.x;
			pstate = PLAYER_STATE::PLAYER_SCOOP;
		}
		else if (Input::IsKeyDown(DIK_A))
		{
			old_pos_y = transform_.position_.y;
			pstate = PLAYER_STATE::PLAYER_SCOOP2;
		}
	}

	if (pstate == PLAYER_STATE::PLAYER_SCOOP)
	{
		float scoopSpeed = 0.5f * cosf(ScPosY);
		XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
		vPos += vMove * scoopSpeed;

		// 計算した座標を書き戻す
		XMStoreFloat3(&transform_.position_, vPos);

		// 上下の動きと傾き（元のまま）
		transform_.position_.y -= 0.2f * cosf(ScPosY);
		transform_.rotate_.x += cosf(ScPosY);

		ScPosY += 0.1f;

		if (ScPosY >= PI) {
			ScPosY = 0.0f;
			transform_.position_ = old_pos;
			transform_.rotate_.x = old_rot_x;
			pstate = PLAYER_STATE::PLAYER_IDLE;
		}
	}

	if (pstate == PLAYER_STATE::PLAYER_SCOOP2)
	{
		if ((ScPosY <= PI / 2 && Input::IsKey(DIK_A))
			|| (ScPosY >= PI / 2 && !(Input::IsKey(DIK_A))))
		{
			transform_.position_.y -= 0.3f * cosf(ScPosY);
			ScPosY += 0.1f;
		}

		if (ScPosY <= PI / 2 && !(Input::IsKey(DIK_A)))
		{
			ScPosY += PI / 2;
		}

		if (ScPosY >= PI)
		{
			ScPosY = 0.0f;
			transform_.position_.y = old_pos_y;
			pstate = PLAYER_STATE::PLAYER_IDLE;
		}
	}

	clock_t currentTime = clock();
	// 前回のフレームからの経過時間（秒）を計算
	float deltaTime = (float)(currentTime - ElapsedTime) / CLOCKS_PER_SEC;
	ElapsedTime = currentTime; // 毎フレーム時間を更新する

	// PlayTimeは状態に関わらず毎秒1ずつ減らす
	if (PlayTime > 0.0f) {
		PlayTime -= 1.0f * deltaTime;
	}

	// 水中（SCOOP状態）のときだけHPを減らす
	if (pstate == PLAYER_STATE::PLAYER_SCOOP || pstate == PLAYER_STATE::PLAYER_SCOOP2) {
		if (HitPoint > 0) {
			HitPoint -= 10.0f * deltaTime;
		}
	}

	if (HitPoint <= 0.0f && pstate == PLAYER_STATE::PLAYER_IDLE) {
		pstate = PLAYER_STATE::PLAYER_BRAKE;
	}
	if (PlayTime <= 0.0f)
	{
		SceneManager* scene = dynamic_cast<SceneManager*>(FindObject("SceneManager"));
		scene->ChangeScene(SCENE_ID_CLEAR);
	}
	if (Input::IsKey(DIK_Q))
	{
		SceneManager* scene = dynamic_cast<SceneManager*>(FindObject("SceneManager"));
		scene->ChangeScene(SCENE_ID_CLEAR);
	}
}

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	if (pstate != PLAYER_STATE::PLAYER_BRAKE)Model::Draw(hModel_);

	Model::SetTransform(hModel_Brake, transform_);
	if (pstate == PLAYER_STATE::PLAYER_BRAKE)Model::Draw(hModel_Brake);

	Model::SetTransform(hModel_Owan, transform_Owan);
	Model::Draw(hModel_Owan);
}

void Player::Release()
{
}

void Player::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Aquariumtank")
	{
		if (!Input::IsKeyDown(DIK_A) && !Input::IsKeyDown(DIK_S))
		{
			transform_.position_ = old_pos;
		}
	}

}

void Player::AddHitPoint(float HP)
{
	if (HitPoint + HP > 100.0f) HitPoint = 100.0f;
	else HitPoint += HP;
}

void Player::AddPlayTime(float time)
{
	if (PlayTime + time > 61.0f) PlayTime = 61.0f;
	else PlayTime += time;
}

void Player::SetFixedCam()
{
	Camera::SetTarget(XMFLOAT3(0, 0, 0));
	Camera::SetPosition(XMFLOAT3(0, 30, -30));
}