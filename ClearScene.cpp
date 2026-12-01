#include "ClearScene.h"
#include "Engine/Image.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"

ClearScene::ClearScene(GameObject* parent)
{
}

void ClearScene::Initialize()
{
	hClearPic_ = Image::Load("Clear.png");
	assert(hClearPic_ >= 0);

	transform_.position_ = { 0.0f,0.0f,0.0f };
	transform_.rotate_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 1.3f, 1.2f, 1.0f };
}

void ClearScene::Update()
{
	if (Input::IsKeyDown(DIK_SPACE))
	{
		SceneManager* scene = dynamic_cast<SceneManager*>(FindObject("SceneManager"));
		scene->ChangeScene(SCENE_ID_TITLE);
	}
}

void ClearScene::Draw()
{
	Image::SetTransform(hClearPic_, transform_);
	Image::Draw(hClearPic_);
}

void ClearScene::Release()
{

}