#include "Fish.h"
#include "Player.h"
#include "Timer.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"

namespace
{
    XMVECTOR vFront = { 0,0,1,0 };//金魚の前方向のベクトル

}

int Fish::fishCount = 0;

Fish::Fish(GameObject* parent)
    :GameObject(parent, "Fish"), hModel_(-1), 
    moveSpeed((float)(rand() % 8 + 10) / 100.0f), 
    nextTime((float)(rand() % 300 + 100) / 100.0f),
    nextRotation_y((float)(rand() % 360)),
    old_pos({ 0.0f,0.0f,0.0f }), isCaught(false), isCatchKey(false), isFishCollided(false), 
    DepthRank(rand() % 4),
    fstate(FISH_STATE::FISH_SWIMMING)
{
}

void Fish::Initialize()
{
    hModel_ = fishTexture_;
    BoxCollider* collision = new BoxCollider(transform_.position_, XMFLOAT3{ 0.6f, 0.6f, 0.6f});
    AddCollider(collision);

    //transform_.position_ = { -3.0f,3.0f,0.0f };
    transform_.position_.x = (float)(rand() % 30 - 15);
    transform_.position_.y = 2.0f + (1.1f * DepthRank);
    transform_.position_.z = (float)(rand() % 30 - 15);

    transform_.scale_ = { 0.5f, 0.5f, 0.5f };

    transform_.rotate_.y = (float)(rand() % 360);

    fishCount = 0;
}

void Fish::Update()
{
    switch (fstate)
    {
    case FISH_STATE::FISH_SWIMMING:
        UpdateSwimming();
        break;

    case FISH_STATE::FISH_IDLE:
        UpdateIdle();
        break;
    }
}

void Fish::Draw()
{
    Model::SetTransform(hModel_, transform_);
    Model::Draw(hModel_);
}

void Fish::Release()
{
}

void Fish::OnCollision(GameObject* pTarget)
{
    if (pTarget->GetObjectName() == "Player")
    {
        Player* player = dynamic_cast<Player*>(pTarget);

        if (player == nullptr) return;

        // 泳いでいる魚だけ捕獲状態にする
        if (fstate == FISH_STATE::FISH_SWIMMING)
        {
            fstate = FISH_STATE::FISH_IDLE;
            isCaught = true;

            transform_.position_ = player->GetPosition();
            transform_.rotate_.z = 90.0f;
        }
    }
    
    if (pTarget->GetObjectName() == "Fish")
    {
        if (fstate == FISH_STATE::FISH_SWIMMING)
        {
            isFishCollided = true;
            DepthRank = rand() % 4;
            transform_.position_ = old_pos;
            nextRotation_y = transform_.rotate_.y + 180.0f;
            transform_.rotate_.y += 16.0f;
        }
    }
    
    if (pTarget->GetObjectName() == "Aquariumtank")
    {
        nextRotation_y = transform_.rotate_.y + (float)(rand() % 161 + 100);

        transform_.rotate_.y += 16.0f;
        transform_.position_ = old_pos;
    }
}

void Fish::UpdateSwimming()
{
    float deltaTime = Timer::GetDeltaTime();

    old_pos = transform_.position_;

    // 移動方向の計算
    XMVECTOR vPos = XMLoadFloat3(&transform_.position_);
    XMMATRIX matRot = XMMatrixRotationY(
        XMConvertToRadians(transform_.rotate_.y));

    XMVECTOR vMove = XMVector3TransformCoord(vFront, matRot);

    // 移動
    vPos += moveSpeed * vMove;
    XMStoreFloat3(&transform_.position_, vPos);

    // 回転
    if (nextRotation_y > transform_.rotate_.y)
        transform_.rotate_.y += (float)(rand() % 3 + 1);
    else if (nextRotation_y < transform_.rotate_.y)
        transform_.rotate_.y -= (float)(rand() % 3 + 1);

    // 速度管理
    nextTime -= deltaTime;

    if (nextTime <= 0.0f)
    {
        moveSpeed -= 0.05f * deltaTime;

        if (moveSpeed <= 0.05f)
        {
            nextRotation_y = (float)(rand() % 360);
            nextTime = (float)(rand() % 300 + 100) / 100.0f;
            moveSpeed = (float)(rand() % 8 + 10) / 100.0f;
        }
    }

    // 高さ調整
    float targetY = 1.5f + (0.6f * DepthRank);
    float diff = targetY - transform_.position_.y;

    if (fabsf(diff) <= 0.01f)
    {
        transform_.position_.y = targetY;
        isFishCollided = false;
    }
    else
    {
        transform_.position_.y += diff * 5.0f * deltaTime;
    }
}

void Fish::UpdateIdle()
{
    Player* player = dynamic_cast<Player*>(FindObject("Player"));

    if (player == nullptr) return;

    // プレイヤーに追従
    transform_.position_ = player->GetPosition();
    transform_.rotate_.z = 90.0f;

    if (Input::IsKey(DIK_D))
    {
        fishCount++;
        KillMe();
    }
}
