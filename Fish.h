#pragma once

#include "Engine/Model.h"
#include "Engine/GameObject.h"

enum FISH_STATE
{
    FISH_IDLE,
    FISH_SWIMMING,
    FISH_STATE_MAX
};

class Fish : public GameObject
{
public:

    Fish(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* pTarget) override;

    int GetFishCount() { return fishCount; }

private:

    // 状態別更新
    void UpdateSwimming();
    void UpdateIdle();

private:

    int hModel_;
    int fishTexture_ = Model::Load("Goldfish.fbx");

    static int fishCount;

    XMFLOAT3 old_pos = { 0.0f, 0.0f, 0.0f };

    //XMVECTOR vPos;
    //XMMATRIX matRot;
    //XMVECTOR vMove;

    //float deltaTime;

    float moveSpeed;
    float nextTime;
    float nextRotation_y;

    bool isCaught;       // プレイヤーに捕まったか
    bool isCatchKey;     // 捕獲キーが押されているか
    bool isFishCollided; // 魚同士が衝突したか

    int DepthRank;

    FISH_STATE fstate;
};