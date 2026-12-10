#include "PlayScene.h"

#include "Player.h"
#include "Fish.h"
#include "Aquariumtank.h"
#include "UI.h"
#include "Item.h"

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

	for (int i = 0; i < 108; i++)
	{
		Instantiate <Fish>(this);
	}
	Aquariumtank* pAquariumtank = Instantiate <Aquariumtank>(this);
	
	for (int i = 0; i < 3; i++)
	{
		Instantiate <Item>(this);
	}

	UI* pUi = Instantiate <UI>(this);

	Camera::SetPosition({ 0,20,-10 });
	Camera::SetTarget({ 0,0,0 });
}

//更新
void PlayScene::Update()
{
	if (Input::IsKeyDown(DIK_F))
	{
		Instantiate <Item>(this);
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