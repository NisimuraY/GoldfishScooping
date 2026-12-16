#include "PlayScene.h"

#include "Player.h"
#include "Fish.h"
#include "Aquariumtank.h"
#include "UI.h"
#include "Item.h"
#include "Timer.h"

#include "Engine//Camera.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"

#include <time.h>

//コンストラクタ
PlayScene::PlayScene(GameObject * parent)
	: GameObject(parent, "PlayScene")
{
}

//初期化
void PlayScene::Initialize()
{
	Player* pPlayer = Instantiate<Player>(this);

	for (int i = 0; i < 80; i++)
	{
		Instantiate <Fish>(this);
	}
	Aquariumtank* pAquariumtank = Instantiate <Aquariumtank>(this);
	
	//for (int i = 0; i < 3; i++)
	//{
	//	Instantiate <Item>(this);
	//}

	UI* pUi = Instantiate <UI>(this);

	Camera::SetPosition({ 0,20,-10 });
	Camera::SetTarget({ 0,0,0 });
	
	Timer::Initialize();

	PlayTime = 161.0f;
}

//更新
void PlayScene::Update()
{
	Timer::Update();

	if (Input::IsKeyDown(DIK_F))
	{
		Instantiate <Item>(this);
	}

	// PlayTimeは毎秒1ずつ減らす
	if (PlayTime > 0.0f) {
		PlayTime -= 1.0f * Timer::GetDeltaTime();
	}

	if (PlayTime <= 0.0f)
	{
		SceneManager* scene = dynamic_cast<SceneManager*>(FindObject("SceneManager"));
		scene->ChangeScene(SCENE_ID_CLEAR);
	}
}

//描画
void PlayScene::Draw()
{

}

//開放
void PlayScene::Release()
{
}

void PlayScene::AddPlayTime(float time)
{
	if (PlayTime + time > 61.0f) PlayTime = 61.0f;
	else PlayTime += time;
}
