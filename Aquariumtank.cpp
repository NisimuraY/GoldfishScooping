#include "Aquariumtank.h"
#include "Engine/Model.h"

Aquariumtank::Aquariumtank(GameObject* parent)
	:GameObject(parent), hModel_(-1), hModel_Water(-1)
{
}

void Aquariumtank::Initialize()
{
	hModel_ = Model::Load("Aquariumtank.fbx");
	hModel_Water = Model::Load("water.fbx");
	transform_.position_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 60.0f,3.0f,45.0f };
	transform_water.position_ = { 0.0f,0.0f,0.0f };
	transform_water.scale_ = { 20.0f,6.0f,20.0f };
}

void Aquariumtank::Update()
{
}

void Aquariumtank::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
	Model::SetTransform(hModel_Water, transform_water);
	Model::Draw(hModel_Water);
}

void Aquariumtank::Release()
{
}