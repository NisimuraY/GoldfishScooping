#pragma once
#include "Engine/Model.h"
#include "Engine/GameObject.h"

enum FISH_STATE
{
	FISH_IDLE,
	FISH_SWIMMING,
	FISH_STATE_MAX
};

class Fish :
	public GameObject
{
public:

	Fish(GameObject* parent);

	//初期化
	void Initialize() override;

	//更新
	void Update() override;

	//描画
	void Draw() override;

	//開放
	void Release() override;

	void OnCollision(GameObject* pTarget);

	int SetFishCount() { return fishCount; }

	void Swimming_Update();
	void Idle_Update();
private:
	int hModel_;
	int fishTexture_ = Model::Load("Goldfish.fbx");
	static int fishCount;
	XMFLOAT3 old_pos;
	float moveSpeed;
	float nextTime;
	float nextRotation_y;
	bool Hit;
	bool Hit2;
	bool FishHit;
	int DepthRank;
	FISH_STATE fstate;
};