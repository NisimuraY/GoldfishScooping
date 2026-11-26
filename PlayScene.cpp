#include "PlayScene.h"

#include "Player.h"
#include "Fish.h"
#include "Aquariumtank.h"
#include "UI.h"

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
	//Fish* pFish = Instantiate <Fish>(this);
	for (int i = 0; i < 101; i++)
	{
		Instantiate <Fish>(this);
	}
	Aquariumtank* pAquariumtank = Instantiate <Aquariumtank>(this);
	UI* pUi = Instantiate <UI>(this);

	Camera::SetPosition({ 0,20,-10 });
	Camera::SetTarget({ 0,0,0 });
}

//更新
void PlayScene::Update()
{
	
}

//描画
void PlayScene::Draw()
{

}

//開放
void PlayScene::Release()
{
}