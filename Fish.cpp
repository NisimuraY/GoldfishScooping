#include "Fish.h"
#include "Player.h"
#include "Timer.h"
#include "Engine/Input.h"
#include "Engine/SceneManager.h"

namespace
{
    XMVECTOR vFront = { 0,0,1,0 };//金魚の前方向のベクトル
    XMFLOAT3 fishposition;
    float deltaTime = 0.0f;
    XMVECTOR vPos;
    XMMATRIX matRot;
    XMVECTOR vMove;
}

int Fish::fishCount = 0;

Fish::Fish(GameObject* parent)
    :GameObject(parent, "Fish"), hModel_(-1), 
    moveSpeed((float)(rand() % 8 + 10) / 100.0f), 
    nextTime((float)(rand() % 300 + 100) / 100.0f),
    nextRotation_y((float)(rand() % 360)),
    old_pos({ 0.0f,0.0f,0.0f }), Hit(false), Hit2(false), FishHit(false), DepthRank(rand() % 4),
    fstate(FISH_STATE::FISH_SWIMMING)
{
}

void Fish::Initialize()
{
    //hModel_ = Model::Load("Fish.fbx");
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
    vPos = XMLoadFloat3(&transform_.position_);
    matRot = XMMatrixRotationY(XMConvertToRadians(transform_.rotate_.y));
    vMove = XMVector3TransformCoord(vFront, matRot);

    if (fstate == FISH_STATE::FISH_SWIMMING)
    {
        Swimming_Update();
    }
    if (fstate == FISH_STATE::FISH_IDLE)
    {
        Idle_Update();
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
    Player* player = dynamic_cast<Player*>(FindObject("Player"));

    if (pTarget->GetObjectName() == "Player")
    {
        if (!Hit)
        {
            fstate = FISH_STATE::FISH_IDLE;
            Hit = true;
            // プレイヤーの位置を保存
            transform_.position_ = player->GetPosition();
        }
    }

    if (pTarget->GetObjectName() == "Fish")
    {
        FishHit = true;
        DepthRank = rand() % 4;
        transform_.position_ = old_pos;
        nextRotation_y = transform_.rotate_.y + 180.0f;
        transform_.rotate_.y += 16.0f;
    }

    if (pTarget->GetObjectName() == "Aquariumtank")
    {
        nextRotation_y = transform_.rotate_.y + (float)(rand() % 161 + 100);
        transform_.rotate_.y += 16.0f;
        transform_.position_ = old_pos;
    }
}

void Fish::Swimming_Update()
{
    old_pos = transform_.position_;

    vPos = vPos + moveSpeed * vMove;
    XMStoreFloat3(&transform_.position_, vPos);//ストア:書き込み(格納)

    deltaTime = Timer::GetDeltaTime();

    if (nextRotation_y > transform_.rotate_.y) transform_.rotate_.y += (float)(rand() % 3 + 1);
    if (nextRotation_y < transform_.rotate_.y) transform_.rotate_.y -= (float)(rand() % 3 + 1);

    if (nextTime > 0.0f)
    {
        nextTime -= 1.0f * deltaTime;
    }
    if (nextTime <= 0.0f)
    {
        if (moveSpeed > 0.05f)
        {
            moveSpeed -= 0.05f * deltaTime;
        }
        if (moveSpeed <= 0.05f)
        {
            nextRotation_y = (float)(rand() % 360);
            nextTime = (float)(rand() % 300 + 100) / 100.0f;
            moveSpeed = (float)(rand() % 8 + 10) / 100.0f;
        }
    }

    float targetY = 1.5f + (0.6f * DepthRank);
    float diff = targetY - transform_.position_.y;

    if (fabsf(diff) <= 0.01f)
    {
        transform_.position_.y = targetY;
        FishHit = false;
    }
    else
    {
        transform_.position_.y += diff * 5.0f * deltaTime;
    }

}

void Fish::Idle_Update()
{
    Player* player = dynamic_cast<Player*>(FindObject("Player"));

    if (Hit && !Hit2)
    {
        transform_.position_ = player->GetPosition();
        transform_.rotate_.z = 90.0f;
    }

    if (Input::IsKey(DIK_D))
    {
        Hit2 = true;
    }
    else
    {
        Hit2 = false;
    }

    if (Hit && Hit2)
    {
        fishCount += 1;
        KillMe();
        //transform_.position_ = {
        //    fishposition.x/* + (fishCount % 5) - 3*/,
        //    fishposition.y + fishCount * 1+0.5f,
        //    fishposition.z /*- (fishCount / 5)*/
        //};
    }
}
