#pragma once

#include "Engine/GameObject.h"
#include "Engine/Model.h"

enum PLAYER_STATE
{
    PLAYER_IDLE,
    PLAYER_BRAKE,
    PLAYER_SCOOP,
    PLAYER_SCOOP2,
    PLAYER_STATE_MAX
};

enum CAM_TYPE
{
    TPS_CAMROT,
    TPS_CAM,
    FIXED_CAM,
    CAM_TYPE_MAX
};

class Player : public GameObject
{
public:

    Player(GameObject* parent);

    void Initialize() override;
    void Update() override;
    void Draw() override;
    void Release() override;
    void OnCollision(GameObject* pTarget) override;

    // 状態別更新
    void UpdateIdle();
    void UpdateAction();

    // 座標取得
    XMFLOAT3 GetPosition() const
    {
        return {
            transform_.position_.x,
            transform_.position_.y + 0.1f,
            transform_.position_.z
        };
    }

    XMFLOAT3 GetOwanPosition() const
    {
        return {
            transform_Owan.position_.x,
            transform_Owan.position_.y + 1.0f,
            transform_Owan.position_.z
        };
    }

    // HP管理
    float GetHitPoint() const { return hitPoint_; }
    void AddHitPoint(float HP);

private:

    // 更新処理
    void UpdateMovement();
    void UpdateCamera();

    // すくい動作
    void UpdateScoop();
    void UpdateScoop2();

    // カメラ
    void SetFixedCam();

private:

    // モデル
    int hModel_;
    int hModel_Brake;
    int hModel_Owan;

    // カメラ
    CAM_TYPE camType_;

    // プレイヤー情報
    float hitPoint_;
    Transform transform_Owan;
  
    // プレイヤーの状態
    PLAYER_STATE pstate;

    // アクション管理
    float scoopPosition_Y;

    bool isWallHit_;
    XMFLOAT3 previousPosition_;

    // 前回の座標・回転
    XMFLOAT3 oldPosition_;
    float oldPositionY_;
    float oldRotationX_;
};