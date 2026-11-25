#include "TitleScene.h"
#include "Engine/Image.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"

TitleScene::TitleScene(GameObject* parent)
{
}

void TitleScene::Initialize()
{
	hTitlePic_ = Image::Load("Title.png");
	assert(hTitlePic_ >= 0);

	transform_.position_ = { 0.0f,0.0f,0.0f };
	transform_.rotate_ = { 0.0f,0.0f,0.0f };
	transform_.scale_ = { 1.5f, 1.1f, 1.0f };
}

void TitleScene::Update()
{
	if (Input::IsKeyDown(DIK_SPACE))
	{
		SceneManager* scene = dynamic_cast<SceneManager*>(FindObject("SceneManager"));
		scene->ChangeScene(SCENE_ID_PLAY);
	}
}

void TitleScene::Draw()
{
	Image::SetTransform(hTitlePic_, transform_);
	Image::Draw(hTitlePic_);
}

void TitleScene::Release()
{
}
