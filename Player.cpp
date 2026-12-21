#include "Player.h"
#include "Fish.h"
#include "Timer.h"
#include "Engine/Camera.h"
#include "Engine/Input.h"
#include "Engine/Model.h"
#include "Engine/SceneManager.h"

namespace
{
	const XMVECTOR vFront = { 0,0,1,0 };//ポイの前方向のベクトル
	const float moveSpeed = 0.2f;
	const float PI = 3.14159265f;
}

Player::Player(GameObject* parent)
	: GameObject(parent, "Player"),
	hModel_(-1),
	camType_(TPS_CAMROT),
	hitPoint_(100.0f),
	pstate(PLAYER_IDLE),
	scoopPosition_Y(0.0f),
	isWallHit_(false),
	oldPosition_({ 0.0f, 0.0f, 0.0f }),
	oldPositionY_(0.0f),
	oldRotationX_(0.0f)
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
	hModel_Owan = Model::Load("Owan.fbx");

	transform_.position_ = { 3.0f,4.2f,-10.0f };
	transform_.rotate_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 0.6f,0.6f,0.6f };

	transform_Owan.position_ = { 0.0f,3.8f,0.0f };
	transform_Owan.scale_ = { 4.0f,2.0f,2.0f };

}

void Player::Update()
{
	UpdateIdle();
	UpdateAction();
	UpdateCamera();

	if (Input::IsKeyDown(DIK_R))
	{
		transform_.position_ = { 3.0f, 3.8f, -10.0f };
		transform_.rotate_ = { 0.0f, 0.0f, 0.0f };
	}

	if (hitPoint_ <= 0.0f &&
		pstate == PLAYER_STATE::PLAYER_IDLE)
	{
		pstate = PLAYER_STATE::PLAYER_BRAKE;
	}

	if (Input::IsKey(DIK_Q))
	{
		SceneManager* scene =
			dynamic_cast<SceneManager*>(FindObject("SceneManager"));

		if (scene != nullptr)
		{
			scene->ChangeScene(SCENE_ID_CLEAR);
		}
	}
}

void Player::Draw()
{
	Model::SetTransform(hModel_, transform_);
	if (pstate != PLAYER_STATE::PLAYER_BRAKE)Model::Draw(hModel_);

	Model::SetTransform(hModel_Brake, transform_);
	if (pstate == PLAYER_STATE::PLAYER_BRAKE)Model::Draw(hModel_Brake);

	Model::SetTransform(hModel_Owan, transform_Owan);
	//Model::Draw(hModel_Owan);
}

void Player::Release()
{
}

void Player::OnCollision(GameObject* pTarget)
{
	if (pTarget->GetObjectName() == "Aquariumtank")
	{
		isWallHit_ = true;
		if (pstate == PLAYER_SCOOP2)
		{
			// 高さは維持して、横方向だけ戻す
			transform_.position_.x = previousPosition_.x;
			transform_.position_.z = previousPosition_.z;
		}
		else if (pstate == PLAYER_IDLE)
		{
			transform_.position_ = previousPosition_;
		}
	}
}

void Player::UpdateIdle()
{
	if (pstate != PLAYER_IDLE)
		return;

	if (Input::IsKeyDown(DIK_S))
	{
		oldPosition_ = transform_.position_;
		oldRotationX_ = transform_.rotate_.x;

		pstate = PLAYER_SCOOP;
	}
	if (Input::IsKeyDown(DIK_A))
	{
		oldPositionY_ = transform_.position_.y;
		scoopPosition_Y = 0.0f;

		pstate = PLAYER_SCOOP2;
	}
}
void Player::UpdateAction()
{
	UpdateMovement();

	if (pstate == PLAYER_SCOOP)
	{
		UpdateScoop();
	}
	else if (pstate == PLAYER_SCOOP2)
	{
		UpdateScoop2();
	}

	// 水中にいる間HPを減らす
	if (pstate == PLAYER_SCOOP ||
		pstate == PLAYER_SCOOP2)
	{
		if (hitPoint_ > 0.0f)
		{
			hitPoint_ -= 10.1f * Timer::GetDeltaTime();
		}
	}
}

void Player::AddHitPoint(float HP)
{
	if (hitPoint_ + HP > 100.0f) hitPoint_ = 100.0f;
	else hitPoint_ += HP;
}

void Player::UpdateMovement()
{
	if (pstate == PLAYER_SCOOP)
		return;

	// 移動前の座標を保存（壁との衝突用）
	previousPosition_ = transform_.position_;

	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);

	XMMATRIX matRot = XMMatrixRotationY(
		XMConvertToRadians(transform_.rotate_.y));

	if (Input::IsKey(DIK_LEFT))
		transform_.rotate_.y -= 2.0f;

	if (Input::IsKey(DIK_RIGHT))
		transform_.rotate_.y += 2.0f;

	matRot = XMMatrixRotationY(
		XMConvertToRadians(transform_.rotate_.y));

	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

	if (Input::IsKey(DIK_UP))
		vPos += moveSpeed * vMove;

	if (Input::IsKey(DIK_DOWN))
		vPos -= moveSpeed * vMove;

	XMStoreFloat3(&transform_.position_, vPos);
}

void Player::UpdateCamera()
{
	if (Input::IsKeyDown(DIK_C))
	{
		camType_ = static_cast<CAM_TYPE>(
			(camType_ + 1) % CAM_TYPE_MAX
			);
	}

	if (camType_ == FIXED_CAM)
	{
		SetFixedCam();
		return;
	}

	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);

	XMMATRIX matRot = XMMatrixRotationY(
		XMConvertToRadians(transform_.rotate_.y));

	static XMVECTOR vCAM = { 0.0f, 14.0f, -14.0f, 0.0f };

	if (camType_ == TPS_CAM)
	{
		vCAM = { 0.0f, 1.0f, -5.0f, 0.0f };
	}
	else if (camType_ == TPS_CAMROT)
	{
		vCAM = { 0.0f, 14.0f, -14.0f, 0.0f };
	}

	vCAM = XMVector3TransformCoord(vCAM, matRot);

	XMFLOAT3 camPos;
	XMStoreFloat3(&camPos, vPos + vCAM);

	Camera::SetPosition(camPos);
	Camera::SetTarget(transform_.position_);
}

void Player::UpdateScoop()
{
	float scoopSpeed = 0.5f * cosf(scoopPosition_Y);

	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);

	XMMATRIX matRot = XMMatrixRotationY(
		XMConvertToRadians(transform_.rotate_.y));

	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

	// 前進するときだけ壁判定を行う
	if (scoopSpeed > 0.0f)
	{
		if (!isWallHit_)
		{
			vPos += vMove * scoopSpeed;
		}
	}
	else
	{
		// 帰りの動作は壁判定に関係なく戻す
		vPos += vMove * scoopSpeed;
	}

	XMStoreFloat3(&transform_.position_, vPos);

	// 高さと傾きは壁にぶつかっていても反映
	transform_.position_.y -= 0.2f * cosf(scoopPosition_Y);
	transform_.rotate_.x += cosf(scoopPosition_Y);

	scoopPosition_Y += 0.1f;

	if (scoopPosition_Y >= PI)
	{
		scoopPosition_Y = 0.0f;
		//transform_.position_.x = oldPosition_.x;
		//transform_.position_.z = oldPosition_.z;
		//transform_.position_.y = oldPosition_.y;
		transform_.rotate_.x = oldRotationX_;

		isWallHit_ = false;

		pstate = PLAYER_STATE::PLAYER_IDLE;
	}
}
void Player::UpdateScoop2()
{
	if ((scoopPosition_Y <= PI / 2 && Input::IsKey(DIK_A))
		|| (scoopPosition_Y >= PI / 2 && !Input::IsKey(DIK_A)))
	{
		transform_.position_.y -= 0.3f * cosf(scoopPosition_Y);
		scoopPosition_Y += 0.1f;
	}

	// Aキーを離したら戻り動作へ
	if (scoopPosition_Y <= PI / 2 && !Input::IsKey(DIK_A))
	{
		scoopPosition_Y = PI / 2;
	}

	if (scoopPosition_Y >= PI)
	{
		scoopPosition_Y = 0.0f;

		// 開始時の高さに戻す
		transform_.position_.y = 4.2;

		pstate = PLAYER_IDLE;
	}
}

void Player::SetFixedCam()
{
	Camera::SetTarget(XMFLOAT3(0, 0, 0));
	Camera::SetPosition(XMFLOAT3(0, 30, -30));
}