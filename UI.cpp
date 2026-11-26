#include "UI.h"
#include "Fish.h"

#include "Engine/Image.h"
#include "Engine/Input.h"

namespace
{
	int number_height;
}

UI::UI(GameObject* parent)
{
}

void UI::Initialize()
{
	hNumberPic_OncePlace = Image::Load("hankaku.png");
	hNumberPic_TensPlace = Image::Load("hankaku.png");
	hNumberPic_HundredsPlace = Image::Load("hankaku.png");

	assert(hNumberPic_OncePlace >= 0);

	number_height = 0;

	image_OncePlaceTransform.position_ = { -0.80f,0.90f,0.0f };
	image_TensPlaceTransform.position_ = { -0.85f,0.90f,0.0f };
	image_HundredsPlaceTransform.position_ = { -0.90f,0.90f,0.0f };
}

void UI::Update()
{
	Fish* fish = dynamic_cast<Fish*>(FindObject("Fish"));
	if (Input::IsKeyDown(DIK_N))
	{
		number_height += 1;
	}

	number_height = fish->SetFishCount();
	
	int ones = number_height % 10;
	int tens = (number_height / 10) % 10;
	int hundreds = (number_height / 100) % 10;

	Image::SetRect(hNumberPic_OncePlace, 0, 64 * ones, 32, 64);
	Image::SetRect(hNumberPic_TensPlace, 0, 64 * tens, 32, 64);
	Image::SetRect(hNumberPic_HundredsPlace, 0, 64 * hundreds, 32, 64);
}

void UI::Draw()
{
	Image::SetTransform(hNumberPic_OncePlace, image_OncePlaceTransform);
	Image::Draw(hNumberPic_OncePlace);

	Image::SetTransform(hNumberPic_TensPlace, image_TensPlaceTransform);
	Image::Draw(hNumberPic_TensPlace);

	Image::SetTransform(hNumberPic_HundredsPlace, image_HundredsPlaceTransform);
	Image::Draw(hNumberPic_HundredsPlace);
}

void UI::Release()
{
}
