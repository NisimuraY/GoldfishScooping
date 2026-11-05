#include "Player.h"
#include "Engine/Input.h"
#include "Engine/Model.h"

namespace
{
	float ScPosY = 0.0f;
	bool scoop = false;
}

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

	if (Input::IsKeyDown(DIK_S))
	{

		scoop = true;
	}
	
	if (scoop)
	{
		transform_.position_.y -= 0.2 * cosf(ScPosY);
		transform_.rotate_.x += cosf(ScPosY);
		ScPosY += 0.1f;
		if (ScPosY >= 3.0f)
		{
			ScPosY = 0.0f;
			transform_.position_.y = 0.2 * cosf(ScPosY) + 3.5f;
			transform_.rotate_.x = cosf(ScPosY);
			scoop = false;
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
