#pragma once
#include "Engine/GameObject.h"

enum ITEM_TYPE
{
	ITEM_CLOCK,
	ITEM_POI,
	ITEM_TYPE_MAX
};

enum ITEM_STATE
{
	ITEM_IDLE,
	ITEM_SWIMMING,
	ITEM_STATE_MAX
};

class Item :
	public GameObject
{
public:

	Item(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

	void OnCollision(GameObject* pTarget);

	void GetItem();

private:
	int hModel_Clock;
	int hModel_Poi;
	bool PlayerHit;
	ITEM_TYPE Item_Type;
	ITEM_STATE Item_State;
};

