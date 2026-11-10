#include "Aquariumtank.h"
#include "Engine/Model.h"

Aquariumtank::Aquariumtank(GameObject* parent)
	:GameObject(parent), hModel_(-1)
{
}

void Aquariumtank::Initialize()
{
	//hModel_ = Model::Load("Aquariumtank.fbx");
	//transform_.position_ = { 0.0f,0.0f,0.0f };
	//transform_.scale_ = { 0.5f,0.5f,0.5f };
}

void Aquariumtank::Update()
{
}

void Aquariumtank::Draw()
{
	//Model::SetTransform(hModel_, transform_);
	//Model::Draw(hModel_);
}

void Aquariumtank::Release()
{
}
