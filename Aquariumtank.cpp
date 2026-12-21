#include "Aquariumtank.h"
#include "Engine/Model.h"

Aquariumtank::Aquariumtank(GameObject* parent)
	:GameObject(parent,"Aquariumtank"), hModel_(-1), hModel_Water(-1)
{
}

void Aquariumtank::Initialize()
{
	hModel_ = Model::Load("Aquariumtank.fbx");

	BoxCollider* collision1 = new BoxCollider(
		XMFLOAT3{ transform_.position_.x,  
				  transform_.position_.y + 3.0f,  
				  transform_.position_.z + 20.0f },
		XMFLOAT3{ 60.0f,5.0f,4.0f }
	);
	AddCollider(collision1);
	BoxCollider* collision2 = new BoxCollider(
		XMFLOAT3{ transform_.position_.x,
				  transform_.position_.y + 3.0f,
				  transform_.position_.z - 20.0f },
		XMFLOAT3{ 60.0f,5.0f,4.0f }
	);
	AddCollider(collision2);
	BoxCollider* collision3 = new BoxCollider(
		XMFLOAT3{ transform_.position_.x - 27.4f,
				  transform_.position_.y + 3.0f,
				  transform_.position_.z},
		XMFLOAT3{ 3.0f,5.0f,40.0f }
	);
	AddCollider(collision3);
	BoxCollider* collision4 = new BoxCollider(
		XMFLOAT3{ transform_.position_.x + 27.4f,
				  transform_.position_.y + 3.0f,
				  transform_.position_.z },
		XMFLOAT3{ 3.0f,5.0f,40.0f }
	);
	AddCollider(collision4);

	hModel_Water = Model::Load("water.fbx");
	transform_.position_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 60.0f,4.0f,45.0f };
	transform_water.position_ = { 0.0f,0.0f,0.0f };
	transform_water.scale_ = { 18.0f,6.0f,20.0f };

}

void Aquariumtank::Update()
{
}

void Aquariumtank::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	Model::SetTransform(hModel_Water, transform_water);
	//Model::Draw(hModel_Water);
}

void Aquariumtank::Release()
{
}