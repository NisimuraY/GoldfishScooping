#include "Fish.h"
#include "Player.h"
#include "Engine/Input.h"
#include "Engine/Model.h"

namespace
{
	bool Hit = false;
	bool Hit2 = false;

	float fishCount = 0.0f;

    XMVECTOR vFront = { 0,0,1,0 };//金魚の前方向のベクトル
    const float moveSpeed = 0.10f;
}

Fish::Fish(GameObject* parent)
	:GameObject(parent), hModel_(-1)
{
}

void Fish::Initialize()
{
	hModel_ = Model::Load("Fish.fbx");
    //hModel_ = Model::Load("Goldfish.fbx");
	BoxCollider* collision = new BoxCollider(transform_.position_, XMFLOAT3{ 1.0f,0.2f,1.0f });
	AddCollider(collision);
	//transform_.position_ = { -3.0f,3.0f,0.0f };
	transform_.position_.x = (float)(rand() % 30 - 15);
	transform_.position_.y = (float)(3.0f);
	transform_.position_.z = (float)(rand() % 30 - 15);

    transform_.rotate_.y = (float)(rand() % 360 );

}

void Fish::Update()
{
    XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
    XMMATRIX matRot = XMMatrixRotationY(XMConvertToRadians(transform_.rotate_.y));
    XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

    vPos = vPos + moveSpeed * vMove;
    XMStoreFloat3(&transform_.position_, vPos);//ストア:書き込み(格納)

	static float RotY = 0.0f;
	transform_.rotate_.y += 2 * cosf(RotY);

	RotY += 0.001f;

}

void Fish::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Fish::Release()
{
}

void Fish::OnCollision(GameObject* pTarget)
{
	Player* player = dynamic_cast<Player*>(FindObject("Player"));
	static XMFLOAT3 fishposition = player->GetOwanPosition();
	if (Hit && !Hit2) transform_.position_ = player->GetPosition();

    if (pTarget->GetObjectName() == "Player")
    {
        if (!Hit)
        {
            Hit = true;

            // プレイヤーの位置を保存
            transform_.position_ = player->GetPosition();
        }
    }

    if (Hit && !Hit2)
    {
        transform_.position_ = player->GetPosition();
    }

    if (Input::IsKey(DIK_R))
    {
        Hit2 = true;
    }
    else
    {
        Hit2 = false;
    }

    if (Hit && Hit2)
    {
        fishCount += 1.0f;

        transform_.position_ = {
            fishposition.x + ((int)fishCount % 5) - 2.2f,
            fishposition.y,
            fishposition.z - ((int)fishCount / 5)
        };
    }

    if (pTarget->GetObjectName() == "Aquariumtank")
    {
        transform_.rotate_.y += 180.0f;
    }

}