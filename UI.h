#pragma once
#include "Engine/GameObject.h"

class UI : public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	UI(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;
private:
	int hNumberPic_OncePlace;
	int hNumberPic_TensPlace;
	int hNumberPic_HundredsPlace;

	int hNumberPic_OncePlace2;
	int hNumberPic_TensPlace2;
	int hNumberPic_HundredsPlace2;

	int hNumberPic_FishSilhouettte;
	
	int hNumberPic_Poi;
	
	int hNumberPic_HPBar;

	Transform image_OncePlaceTransform;
	Transform image_TensPlaceTransform;
	Transform image_HundredsPlaceTransform;

	Transform image_OncePlaceTransform2;
	Transform image_TensPlaceTransform2;
	Transform image_HundredsPlaceTransform2;
	
	Transform image_FishSilhouettte;
	
	Transform image_Poi;
	
	Transform image_HPBar;
};