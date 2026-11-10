#include "Fish.h"
#include "Engine/Model.h"

Fish::Fish(GameObject* parent)
	:GameObject(parent), hModel_(-1)
{
}

void Fish::Initialize()
{
	hModel_ = Model::Load("Fish.fbx");
	SphereCollider* collision = new SphereCollider(XMFLOAT3(0, 0.6, 0), 0.6f);
	AddCollider(collision);
	transform_.position_ = { 0.0f,2.0f,0.0f };
}

void Fish::Update()
{
	static float RotY = 0.0f;
	transform_.rotate_.y += 2*cosf(RotY);
	RotY += 0.1f;
}

void Fish::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Fish::Release()
{
}
