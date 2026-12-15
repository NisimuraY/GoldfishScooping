#include "Timer.h"
#include <time.h>

namespace
{

	clock_t ElapsedTime;
	float deltaTime;
}

void Timer::Initialize()
{
	ElapsedTime = clock();
	deltaTime = 0.0f;
}

void Timer::Update()
{
	clock_t currentTime = clock();
	// 前回のフレームからの経過時間（秒）を計算
	deltaTime = (float)(currentTime - ElapsedTime) / CLOCKS_PER_SEC;
	ElapsedTime = currentTime; // 毎フレーム時間を更新する

}

float Timer::GetDeltaTime()
{
	return deltaTime;
}
