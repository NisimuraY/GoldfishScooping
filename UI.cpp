#include "UI.h"
#include "Player.h"
#include "Fish.h"

#include "PlayScene.h"

#include "Engine/Image.h"
#include "Engine/Input.h"

namespace
{
	int number_height;
	
	const float FullHP = 2048.0f;
	float consumptionHP;
	float restHP;

	float Time;
}

UI::UI(GameObject* parent)
{
}

void UI::Initialize()
{
	hNumberPic_OncePlace = Image::Load("hankaku.png");
	hNumberPic_TensPlace = Image::Load("hankaku.png");
	hNumberPic_HundredsPlace = Image::Load("hankaku.png");

	hNumberPic_OncePlace2 = Image::Load("hankaku.png");
	hNumberPic_TensPlace2 = Image::Load("hankaku.png");
	hNumberPic_HundredsPlace2 = Image::Load("hankaku.png");

	hPic_FishSilhouettte = Image::Load("FishSilhouette.png");
	hPic_Poi = Image::Load("Poi.png");
	hPic_HPBar = Image::Load("HPBar.png");
	hPic_Clock = Image::Load("Clock.png");

	assert(hNumberPic_OncePlace >= 0);

	number_height = 0;
	restHP = 0.0f;

	image_OncePlaceTransform.position_ = { -0.67f,0.87f,0.0f };
	image_TensPlaceTransform.position_ = { -0.72f,0.87f,0.0f };
	image_HundredsPlaceTransform.position_ = { -0.77f,0.87f,0.0f };

	image_OncePlaceTransform2.position_ = { 0.65f,0.87f,0.0f };
	image_TensPlaceTransform2.position_ = { 0.60f,0.87f,0.0f };
	image_HundredsPlaceTransform2.position_ = { 0.55f,0.87f,0.0f };

	image_FishSilhouettte.position_ = { -0.90f,0.87f,0.0f };
	image_FishSilhouettte.scale_ = { 0.07f,0.07f,0.00f };

	image_Poi.position_ = { -0.45f,0.85f,0.0f };
	image_Poi.scale_ = { 0.07f,0.07f,0.00f };

	image_HPBar.position_ = { -0.15f,0.85f,0.0f };
	image_HPBar.scale_ = { 0.2f,0.2f,0.00f };

	image_Clock.position_ = { 0.45f,0.86f,0.0f };
	image_Clock.scale_ = { 0.2f,0.2f,0.00f };
}

void UI::Update()
{
	Player* player = dynamic_cast<Player*>(FindObject("Player"));
	Fish* fish = dynamic_cast<Fish*>(FindObject("Fish"));
	PlayScene* playScene = dynamic_cast<PlayScene*>(FindObject("PlayScene"));

	number_height = fish->GetFishCount();

	consumptionHP = player->GetHitPoint();
	restHP = FullHP * (consumptionHP / 100);

	Time = playScene->GetPlayTime();

	static float a = 0.0f;
	a = 100.0f - consumptionHP;

	int ones = number_height % 10;
	int tens = (number_height / 10) % 10;
	int hundreds = (number_height / 100) % 10;

	int ones2 = (int)Time % 10;
	int tens2 = ((int)Time / 10) % 10;
	int hundreds2 = ((int)Time / 100) % 10;

	Image::SetRect(hNumberPic_OncePlace, 0, 64 * ones, 32, 64);
	Image::SetRect(hNumberPic_TensPlace, 0, 64 * tens, 32, 64);
	Image::SetRect(hNumberPic_HundredsPlace, 0, 64 * hundreds, 32, 64);

	Image::SetRect(hNumberPic_OncePlace2, 0, 64 * ones2, 32, 64);
	Image::SetRect(hNumberPic_TensPlace2, 0, 64 * tens2, 32, 64);
	Image::SetRect(hNumberPic_HundredsPlace2, 0, 64 * hundreds2, 32, 64);

	Image::SetRect(hPic_HPBar, 0, 0 , (int)restHP, 1024);
	image_HPBar.position_.x = -0.05f - a/314.0f;
}

void UI::Draw()
{
	Image::SetTransform(hNumberPic_OncePlace, image_OncePlaceTransform);
	Image::Draw(hNumberPic_OncePlace);

	Image::SetTransform(hNumberPic_TensPlace, image_TensPlaceTransform);
	Image::Draw(hNumberPic_TensPlace);

	Image::SetTransform(hNumberPic_HundredsPlace, image_HundredsPlaceTransform);
	Image::Draw(hNumberPic_HundredsPlace);


	Image::SetTransform(hNumberPic_OncePlace2, image_OncePlaceTransform2);
	Image::Draw(hNumberPic_OncePlace2);

	Image::SetTransform(hNumberPic_TensPlace2, image_TensPlaceTransform2);
	Image::Draw(hNumberPic_TensPlace2);

	Image::SetTransform(hNumberPic_HundredsPlace2, image_HundredsPlaceTransform2);
	Image::Draw(hNumberPic_HundredsPlace2);


	Image::SetTransform(hPic_FishSilhouettte, image_FishSilhouettte);
	Image::Draw(hPic_FishSilhouettte);

	Image::SetTransform(hPic_Poi, image_Poi);
	Image::Draw(hPic_Poi);

	Image::SetTransform(hPic_HPBar, image_HPBar);
	Image::Draw(hPic_HPBar);

	Image::SetTransform(hPic_Clock, image_Clock);
	Image::Draw(hPic_Clock);

}

void UI::Release()
{
}