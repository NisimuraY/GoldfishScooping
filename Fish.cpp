#include "Fish.h"
#include "Player.h"
#include "Engine/Model.h"

namespace
{
	bool Hit = false;
	bool Release = false;
}

Fish::Fish(GameObject* parent)
	:GameObject(parent), hModel_(-1)
{
}

void Fish::Initialize()
{
	hModel_ = Model::Load("Fish.fbx");
	BoxCollider* collision = new BoxCollider(transform_.position_, XMFLOAT3{ 1.0f,0.2f,1.0f });
	AddCollider(collision);
	transform_.position_ = { 0.0f,3.0f,0.0f };
}

void Fish::Update()
{
	Player* player = dynamic_cast<Player*>(FindObject("Player"));

	static float RotY = 0.0f;
	transform_.rotate_.y += 2 * cosf(RotY);
	RotY += 0.1f;

	if(Hit) transform_.position_ = player->GetOwanPosition();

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
	if (pTarget->GetObjectName() == "Player")
	{
		Hit = true;
	}
}
