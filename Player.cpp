#include "Player.h"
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


	float ScPosY = 0.0f;
	bool scoop = false;

	const float PI = 3.14159265f;

	float old_pos_y = 0.0f;
	float old_pos_z = 0.0f;
	float old_rot_x = 0.0f;
}

PLAYER_STATE pstate = PLAYER_STATE::PLAYER_IDLE;

Player::Player(GameObject* parent)
	:GameObject(parent), hModel_(-1)
{
}

void Player::Initialize()
{
	hModel_ = Model::Load("Poi.fbx");
	transform_.position_ = { 2.0f,3.5f,-2.0f };
	transform_.rotate_ = { 0.0f,-45.0f,0.0f };
}

void Player::Update()
{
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
