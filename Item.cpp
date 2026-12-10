#include "Item.h"
#include "Player.h"
#include "Engine/Model.h"

namespace
{
	XMVECTOR vFront = { 0,0,1,0 };//前方向のベクトル
	float moveSpeed = 0.10f;
}

Item::Item(GameObject* parent)
	:GameObject(parent, "Clock"), hModel_Clock(-1), PlayerHit(false)
{
}

void Item::Initialize()
{
	hModel_Clock = Model::Load("Clock.fbx");
	
	BoxCollider* collision = new BoxCollider(
		XMFLOAT3{ transform_.position_.x,
				  transform_.position_.y,
				  transform_.position_.z },
		XMFLOAT3{ 2.0f,2.0f,2.0f }
	);
	AddCollider(collision);

	transform_.position_.x = (float)(rand() % 30 - 15);
	transform_.position_.y = (float)(3.0f);
	transform_.position_.z = (float)(rand() % 30 - 15);

	transform_.scale_ = { 1.0f,1.0f,1.0f };
	transform_.rotate_ = { 0.0f,180.0f,0.0f };

	PlayerHit = false;
}

void Item::Update()
{
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMMATRIX matRot = XMMatrixRotationY(XMConvertToRadians(transform_.rotate_.y));
	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

	//vPos = vPos + moveSpeed * vMove;
	//XMStoreFloat3(&transform_.position_, vPos);//ストア:書き込み(格納)

	static float RotY = 0.0f;
	transform_.rotate_.y += 2 * cosf(RotY);
	RotY += 0.001f;
}

void Item::Draw()
{
	Model::SetTransform(hModel_Clock, transform_);
	Model::Draw(hModel_Clock);
}

void Item::Release()
{
}

void Item::OnCollision(GameObject* pTarget)
{
	Player* player = dynamic_cast<Player*>(FindObject("Player"));

	if (pTarget->GetObjectName() == "Player")
	{		
		if (!PlayerHit)
		{
			player->AddPlayTime(10.0f);
			PlayerHit = true;
		}
		KillMe();
	}
}
