#include "Player.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"
#include "Engine/Model.h"

namespace
{
	enum PLAYER_STATE
	{
		PLAYER_IDLE,
		PLAYER_SCOOP,
		PLAYER_SCOOP2,
		PLAYER_STATE_MAX
	};

	XMVECTOR vFront = { 0,0,1,0 };//タンクの前方向のベクトル
	const float moveSpeed = 0.2f;
	const float CAM_HEIGHT_BIAS = 0.2f;//カメラの高さのバイアス
	const float TPS_CAM_HEIGHT_BIAS = 6.0f;//三人称カメラの高さのバイアス
	const float TPS_CAM_BACK_BIAS = 14.0;//三人称カメラの後方バイアス
	enum CAM_TYPE
	{
		FIXED_CAM,
		TPS_CAM,
		TPS_CAMROT,
		CAM_TYPE_MAX
	};

	float ScPosY = 0.0f;
	bool scoop = false;

	const float PI = 3.14159265f;

	float old_pos_y = 0.0f;
	float old_pos_z = 0.0f;
	float old_rot_x = 0.0f;
}

PLAYER_STATE pstate = PLAYER_STATE::PLAYER_IDLE;

Player::Player(GameObject* parent)
	:GameObject(parent), hModel_(-1), camType_(TPS_CAM)
{
}

void Player::Initialize()
{
	hModel_ = Model::Load("Poi.fbx");
	transform_.position_ = { 2.0f,3.8f,-2.0f };
	transform_.rotate_ = { 0.0f,-45.0f,0.0f };
}

void Player::Update()
{
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMMATRIX matRot = XMMatrixRotationY(XMConvertToRadians(transform_.rotate_.y));
	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

	if (Input::IsKeyDown(DIK_C))
	{
		camType_ = (camType_ + 1) % CAM_TYPE_MAX;
	}

	switch (camType_)
	{
<<<<<<< HEAD

		transform_.position_.y -= 0.2 * cosf(ScPosY);
		transform_.rotate_.x += cosf(ScPosY);
		ScPosY += 0.1f;
		if (ScPosY >= 3.0f)
		{
			ScPosY = 0.0f;
			transform_.position_.y = 0.2 * cosf(ScPosY) + 3.5f;
			transform_.rotate_.x = cosf(ScPosY);

=======
	case TPS_CAM:
	{
		//三人称視点カメラ
		XMFLOAT3 camPos = { transform_.position_.x - 6.0f,
							transform_.position_.y + 3.0f,
							transform_.position_.z + 5.0f };//ポイの位置をカメラの位置にする

		camPos.y = camPos.y + TPS_CAM_HEIGHT_BIAS;
		camPos.z = camPos.z - TPS_CAM_BACK_BIAS;
		Camera::SetPosition(camPos);//カメラの位置をポイの位置にする
		Camera::SetTarget(XMFLOAT3{
							transform_.position_.x - 6.0f,
							transform_.position_.y,
							transform_.position_.z + 5.0f });//カメラの位置をポイの位置にする
	}
	break;

	case TPS_CAMROT:
	{
		//三人称視点(回転)カメラ
		XMFLOAT3 camPos = { transform_.position_.x,
							transform_.position_.y,
							transform_.position_.z};//ポイの位置をカメラの位置にする

		XMVECTOR vCAM = { -6.0f,3.0f,5.0f,0.0f };//カメラの位置をタンクの位置より少し後ろにする

		vCAM = XMVector3TransformCoord(vCAM, matRot);//タンクの回転をカメラに反映させる
		XMStoreFloat3(&camPos, vPos + vCAM);//カメラの位置をタンクの位置に反映させる
		Camera::SetPosition(camPos);//カメラの位置をタンクの位置にする

		Camera::SetTarget(XMFLOAT3{
					transform_.position_.x -6.0f,
					transform_.position_.y +3.0f,
					transform_.position_.z +5.0f  });//カメラの位置をポイの位置にする
	}
	break;

	case FIXED_CAM:
		//固定カメラ
		SetFixedCam();
	}


	// すくい動作1のときだけ移動を制限する（SCOOP2中は水中で動かせる仕様）
	if (pstate != PLAYER_STATE::PLAYER_SCOOP)
	{
		if (Input::IsKey(DIK_LEFT))
		{
			transform_.position_.x -= 0.2f;
		}
		if (Input::IsKey(DIK_RIGHT))
		{
			transform_.position_.x += 0.2f;
		}
		if (Input::IsKey(DIK_UP))
		{
			transform_.position_.z += 0.2f;
		}
		if (Input::IsKey(DIK_DOWN))
		{
			transform_.position_.z -= 0.2f;
		}
	}

	if (Input::IsKey(DIK_Z))transform_.rotate_.y -= 2.0f;
	if (Input::IsKey(DIK_X))transform_.rotate_.y += 2.0f;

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
		transform_.position_.z += 0.5f * cosf(ScPosY);
		transform_.position_.y -= 0.2f * cosf(ScPosY);
		transform_.rotate_.x += cosf(ScPosY);
		ScPosY += 0.1f;

		if (ScPosY >= PI)
		{
			ScPosY = 0.0f;
			transform_.position_.y = old_pos_y;
			transform_.position_.z = old_pos_z;
			transform_.rotate_.x = old_rot_x;
			pstate = PLAYER_STATE::PLAYER_IDLE;
		}
	}

	if (pstate == PLAYER_STATE::PLAYER_SCOOP2)
	{
		if ((ScPosY <= PI / 2 && Input::IsKey(DIK_A))
			|| (ScPosY >= PI / 2 && !(Input::IsKey(DIK_A))))
		{
			transform_.position_.y -= 0.2f * cosf(ScPosY);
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
>>>>>>> b72d7400dd0bc3e9f849b924c2dae43650cdb2fb
		}

	}
}

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Player::Release()
{
}

void Player::SetFixedCam()
{
	Camera::SetTarget(XMFLOAT3(0, 0, 0));
	Camera::SetPosition(XMFLOAT3(0, 25, -20));
}
