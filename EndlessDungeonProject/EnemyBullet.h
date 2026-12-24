#pragma once
#include "Vector2d.h"   // 位置、方向
#include "CollisionBox.h"   // 碰撞箱（圓形，打玩家用）
// =============================================================================
/**
@file EnemyBullet.h
@brief 怪物射出的子彈（彈幕）

@verbatim
改自範例專案 SampleProject 的 Monster.h：StanderdBullet / WaveBullet / TrackingBullet
和範例不一樣的地方：
  1. 改名：StanderdBullet → StandardBullet、UpDate → Update、R → Radius（照命名規範寫完整）
  2. 畫圖加上 offset（螢幕座標 = 世界座標 + offset），子彈會跟著地圖捲動
  3. 範例的視窗很小，我們的房間大很多、角色放大 3 倍，所以速度、半徑、波浪振幅都乘上倍率
     （怪物程式裡還是寫範例原本的數字，比較好對照說明文件；倍率統一在建構子乘）
  4. Update 改成 virtual：三種子彈放在同一個列表裡，GameController 直接呼叫 Update，
     會自動跑到各自的版本（範例是用 dynamic_cast 判斷是哪一種）
  5. 新增碰撞箱 Box（半徑 Radius 的圓）：GameController 用它判斷有沒有打到玩家

單位：位置、半徑是像素；速度是「每次 Tick（15ms）移動幾像素」；時間是 Tick 數
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;

	// ==================== 一般子彈：直線前進 ====================
	/// @brief 怪物的子彈（基底類別）：往固定方向直線飛行
	public ref class StandardBullet
	{
	// ==================== public 變數 ====================
	public:
		static const float SpeedScale = 4.0f;    ///< 速度倍率：範例 0.5 → 每 Tick 2 像素
		static const float RadiusScale = 1.5f;   ///< 半徑倍率：範例 10 → 15 像素

		Vector2d^ Position;        ///< 子彈中心（世界座標）
		float Radius;              ///< 半徑
		Vector2d^ MoveDirection;   ///< 移動方向（長度 1 的向量）
		float MoveSpeed;           ///< 每次 Tick 移動多遠
		int ExistTime;             ///< 還剩幾次 Tick 消失
		CollisionBox^ Box;         ///< 碰撞箱：半徑 Radius 的圓，圓心 = Position

	// ==================== 建構子 ====================
	/// @brief 參數都用範例原本的數字，這裡乘上倍率
	///
	/// position 會複製一份：範例直接用怪物的 Position，怪物移動時子彈的起點也會被改到
	public: StandardBullet(Vector2d^ position, float radius, Vector2d^ moveDirection, float moveSpeed, int existTime)
	{
		Position = gcnew Vector2d(position->X, position->Y);
		Radius = radius * RadiusScale;
		MoveDirection = moveDirection;
		MoveSpeed = moveSpeed * SpeedScale;
		ExistTime = existTime;
		Box = gcnew CollisionBox(Radius);
	}

	// ==================== public 方法 ====================
	/// @brief 每次 Tick 更新：往前移動、壽命 -1
	///
	/// playerTarget = 玩家身體中心（一般子彈用不到，追蹤子彈會用）
	public: virtual void Update(Vector2d^ playerTarget)
	{
		Position += MoveSpeed * MoveDirection;
		ExistTime -= 1;
	}

	/// @brief 壽命到了沒
	public: bool IsExpired()
	{
		return ExistTime <= 0;
	}

	/// @brief 畫出來：紅色圓形 + 深紅色外框 + 中間一點亮色（看起來比較像能量彈）
	///
	/// offset = 世界座標 → 螢幕座標的位移向量
	public: void Draw(Graphics^ graphics, Vector2d^ offset)
	{
		Vector2d^ drawPosition = Position + offset;
		float left = drawPosition->X - Radius;
		float top = drawPosition->Y - Radius;
		graphics->FillEllipse(Brushes::Red, left, top, 2 * Radius, 2 * Radius);
		graphics->DrawEllipse(Pens::DarkRed, left, top, 2 * Radius, 2 * Radius);
		graphics->FillEllipse(Brushes::Pink, drawPosition->X - Radius / 3, drawPosition->Y - Radius / 3, Radius * 2 / 3, Radius * 2 / 3);
	}
	};

	// ==================== 波浪子彈：前進時左右擺動 ====================
	/// @brief 波浪子彈：一邊前進一邊左右擺動
	public ref class WaveBullet : public StandardBullet
	{
	// ==================== public 變數 ====================
	public:
		static const float AmplitudeScale = 2.0f;   ///< 振幅倍率：範例 20 → 40 像素

		float Amplitude;   ///< 波浪振幅（像素）
		float Frequency;   ///< 波浪角頻率（弧度 / Tick）
		float Phase;       ///< 初始相位（弧度）

	// ==================== private 變數 ====================
	private:
		int _age;                   ///< 已經存在幾次 Tick
		Vector2d^ _sideDirection;   ///< 和前進方向垂直的方向（往這個方向擺動）

	// ==================== 建構子 ====================
	public: WaveBullet(Vector2d^ position, float radius, Vector2d^ moveDirection, float moveSpeed, int existTime,
		float amplitude, float frequency, float phase)
		: StandardBullet(position, radius, moveDirection, moveSpeed, existTime)
	{
		Amplitude = amplitude * AmplitudeScale;
		Frequency = frequency;
		Phase = phase;
		_age = 0;
		_sideDirection = MoveDirection->Rotate(90.0f);
	}

	// ==================== public 方法 ====================
	/// @brief 先直線前進，再加上「這次和上次的側向偏移差」
	///
	/// 側向偏移 = 振幅 × sin(角頻率 × 時間 + 相位)
	public: virtual void Update(Vector2d^ playerTarget) override
	{
		float oldOffset = Amplitude * (float)Math::Sin(_age * Frequency + Phase);
		_age += 1;
		float newOffset = Amplitude * (float)Math::Sin(_age * Frequency + Phase);

		StandardBullet::Update(playerTarget);
		Position += (newOffset - oldOffset) * _sideDirection;
	}
	};

	// ==================== 追蹤子彈：一段時間內慢慢轉向玩家 ====================
	/// @brief 追蹤子彈：前一段時間會慢慢轉向玩家
	public ref class TrackingBullet : public StandardBullet
	{
	// ==================== public 變數 ====================
	public:
		int TrackingTime;         ///< 還剩幾次 Tick 會追蹤（0 之後就直線飛）
		float TrackingStrength;   ///< 追蹤強度：每次 Tick 方向往玩家偏多少（0~1）

	// ==================== 建構子 ====================
	public: TrackingBullet(Vector2d^ position, float radius, Vector2d^ moveDirection, float moveSpeed, int existTime,
		int trackingTime, float trackingStrength)
		: StandardBullet(position, radius, moveDirection, moveSpeed, existTime)
	{
		TrackingTime = trackingTime;
		TrackingStrength = trackingStrength;
	}

	// ==================== public 方法 ====================
	/// @brief 追蹤期間：新方向 = 原方向 × (1 - 強度) + 往玩家的方向 × 強度，再變回長度 1
	public: virtual void Update(Vector2d^ playerTarget) override
	{
		if (TrackingTime > 0)
		{
			Vector2d^ targetDirection = playerTarget - Position;
			if (targetDirection->Length() > 0.0f)
			{
				targetDirection = targetDirection->Normalized();
				Vector2d^ newDirection = MoveDirection * (1.0f - TrackingStrength) + targetDirection * TrackingStrength;
				if (newDirection->Length() > 0.0f)
				{
					MoveDirection = newDirection->Normalized();
				}
			}
			TrackingTime -= 1;
		}

		StandardBullet::Update(playerTarget);
	}
	};
}
