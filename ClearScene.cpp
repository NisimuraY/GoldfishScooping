#include "ClearScene.h"
#include "Engine/Image.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"

ClearScene::ClearScene(GameObject* parent)
{
}

void ClearScene::Initialize()
{
	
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

}

void ClearScene::Release()
{

}
