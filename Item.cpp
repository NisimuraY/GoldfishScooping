#include "Item.h"
#include "Player.h"
#include "PlayScene.h"
#include "Engine/Model.h"

namespace
{
	XMVECTOR vFront = { 0,0,1,0 };//前方向のベクトル
	float moveSpeed = 0.10f;
}

Item::Item(GameObject* parent)
	:GameObject(parent, "Clock"), hModel_Clock(-1), hModel_Poi(-1), PlayerHit(false),
	Item_Type(static_cast<ITEM_TYPE>(rand() % ITEM_TYPE_MAX)), Item_State(ITEM_STATE::ITEM_SWIMMING)
{
}

void Item::Initialize()
{
	hModel_Clock = Model::Load("Clock.fbx");
	hModel_Poi = Model::Load("Poi_Item.fbx");

	if (Item_Type == ITEM_TYPE::ITEM_CLOCK)
	{
		BoxCollider* collision = new BoxCollider(
			XMFLOAT3{ transform_.position_.x,
					  transform_.position_.y,
					  transform_.position_.z },
			XMFLOAT3{ 2.0f,2.0f,2.0f }
		);
		AddCollider(collision);
	}

	if (Item_Type == ITEM_TYPE::ITEM_POI)
	{
		BoxCollider* collision = new BoxCollider(
			XMFLOAT3{ transform_.position_.x,
					  transform_.position_.y,
					  transform_.position_.z },
			XMFLOAT3{ 1.0f, 2.0f,1.0f }
		);
		AddCollider(collision);
	}

	transform_.position_.x = (float)(rand() % 30 - 15);
	transform_.position_.y = (float)(2.7f);
	transform_.position_.z = (float)(rand() % 30 - 15);

	transform_.scale_ = { 0.8f,0.8f,0.8f };

	transform_.rotate_.y = (float)(rand() % 360);

	PlayerHit = false;
}

void Item::Update()
{
	XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
	XMMATRIX matRot = XMMatrixRotationY(XMConvertToRadians(transform_.rotate_.y));
	XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

	if (Item_State == ITEM_STATE::ITEM_SWIMMING) {
		vPos = vPos + moveSpeed * vMove;
		XMStoreFloat3(&transform_.position_, vPos);//ストア:書き込み(格納)

		static float RotY = 0.0f;
		transform_.rotate_.y += 2 * cosf(RotY);
		RotY += 0.001f;
	}

	if (PlayerHit)GetItem();
	if (transform_.position_.y > 15.0f)KillMe();
}

void Item::Draw()
{
	Model::SetTransform(hModel_Clock, transform_);
	if (Item_Type == ITEM_TYPE::ITEM_CLOCK)
	{
		Model::Draw(hModel_Clock);
		Model::SetTransform(hModel_Clock, transform_);
	}
	else if (Item_Type == ITEM_TYPE::ITEM_POI)
	{
		Model::Draw(hModel_Poi);
		Model::SetTransform(hModel_Poi, transform_);
	}
}

void Item::Release()
{
}

void Item::OnCollision(GameObject* pTarget)
{
	Player* player = dynamic_cast<Player*>(FindObject("Player"));
	PlayScene* playScene = dynamic_cast<PlayScene*>(FindObject("PlayScene"));

	if (pTarget->GetObjectName() == "Player")
	{		
		if (Item_Type == ITEM_TYPE::ITEM_CLOCK && !PlayerHit)
		{
			playScene->AddPlayTime(10.0f);
			PlayerHit = true;
			transform_.rotate_.y = 0;
		}

		if (Item_Type == ITEM_TYPE::ITEM_POI && !PlayerHit)
		{
			player->AddHitPoint(25.0f);
			PlayerHit = true;
			transform_.rotate_.y = 0;
		}
		//KillMe();
	}

	if (pTarget->GetObjectName() == "Aquariumtank")
	{
		transform_.rotate_.y += 180.0f;
	}
}

void Item::GetItem()
{
	static float posY = 0.0f;
	static float rotY = 0.0f;
	static float timer = 3.0f;

	transform_.position_.y += 0.3f;
	transform_.rotate_.y += 45.0f;
}