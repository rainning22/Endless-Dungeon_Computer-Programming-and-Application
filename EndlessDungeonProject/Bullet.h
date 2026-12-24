#pragma once
#include "Vector2d.h"   // 位置、速度
#include "CollisionBox.h"   // 碰撞箱（圓形，打怪物用）
// =============================================================================
/**
@file Bullet.h
@brief 子彈（遠程武器射出的箭、飛斧，法杖射出的魔法球）

@verbatim
子彈很單純：射出去之後每次 Tick 往固定方向移動，時間到就消失（不會撞牆）。
由 GameController 的 Bullets 列表統一管理，打到怪物用碰撞箱 Box（半徑 HitRadius 的圓）判斷。

兩種外觀：
  有圖片（Image != nullptr）：箭、飛斧。圖片原本朝上，畫的時候轉到飛行方向；
                              SpinDegrees 不是 0 的話會一直旋轉（飛斧）
  沒有圖片：畫一顆 OrbColor 顏色的發光圓球（魔法球）
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;

	/// @brief 子彈（遠程武器射出的箭、飛斧，法杖射出的魔法球）
	///
	/// 詳細說明見檔案 Bullet.h
	public ref class Bullet
	{
	// ==================== public 變數 ====================
	public:
		static const int ImageScale = 3;   ///< 圖片放大倍數（和角色、武器一樣）
		static const int OrbRadius = 9;    ///< 魔法球的半徑（像素）
		static const int HitRadius = 12;   ///< 打怪物的判定半徑（像素）

		Vector2d^ Position;     ///< 世界座標（像素）
		Vector2d^ Velocity;     ///< 每次 Tick 移動多少（像素）
		int RemainingTicks;     ///< 還剩幾次 Tick 就消失
		CollisionBox^ Box;      ///< 碰撞箱：半徑 HitRadius 的圓，圓心 = Position
		int Attack;             ///< 打到怪物時的傷害（武器的攻擊力，之後做怪物時用）
		Bitmap^ Image;          ///< 子彈圖片；nullptr = 畫成魔法球
		float SpinDegrees;      ///< 每次 Tick 旋轉幾度（0 = 不轉）
		Color OrbColor;         ///< 魔法球的顏色

	// ==================== private 變數 ====================
	private:
		float _rotation;   ///< 目前圖片要轉幾度（飛行方向 + 自轉）

	// ==================== 建構子 ====================
	/// @brief 有圖片的子彈（箭、飛斧）
	///
	/// position = 出發位置、velocity = 每次 Tick 的移動量、lifeTicks = 飛多久後消失
	public: Bullet(Vector2d^ position, Vector2d^ velocity, int lifeTicks, int attack, Bitmap^ image, float spinDegrees)
	{
		Position = position;
		Velocity = velocity;
		RemainingTicks = lifeTicks;
		Box = gcnew CollisionBox((float)HitRadius);
		Attack = attack;
		Image = image;
		SpinDegrees = spinDegrees;
		OrbColor = Color::White;

		// 圖片原本朝上（-90 度），要轉到飛行方向：轉 (飛行角度 + 90) 度
		float flyAngle = (float)(Math::Atan2(velocity->Y, velocity->X) * 180 / Math::PI);
		_rotation = flyAngle + 90;
	}

	/// @brief 魔法球（沒有圖片，畫成 orbColor 顏色的圓）
	public: Bullet(Vector2d^ position, Vector2d^ velocity, int lifeTicks, int attack, Color orbColor)
	{
		Position = position;
		Velocity = velocity;
		RemainingTicks = lifeTicks;
		Box = gcnew CollisionBox((float)HitRadius);
		Attack = attack;
		Image = nullptr;
		SpinDegrees = 0;
		OrbColor = orbColor;
		_rotation = 0;
	}

	// ==================== public 方法 ====================
	/// @brief 每次 Tick：往前移動、旋轉、剩餘時間 -1
	public: void Update()
	{
		Position = Position + Velocity;
		_rotation += SpinDegrees;
		RemainingTicks--;
	}

	/// @brief 時間到了沒（到了就由 GameController 從列表移除）
	public: bool IsExpired()
	{
		return RemainingTicks <= 0;
	}

	/// @brief 畫出來：offset = 世界座標 → 螢幕座標的位移向量
	public: void Draw(Graphics^ graphics, Vector2d^ offset)
	{
		Vector2d^ screenPosition = Position + offset;

		if (Image == nullptr)
		{
			DrawOrb(graphics, screenPosition);
			return;
		}

		// 以子彈中心為原點旋轉後再畫圖（Save / Restore：畫完把座標系統還原，不影響其他東西）
		int drawWidth = Image->Width * ImageScale;
		int drawHeight = Image->Height * ImageScale;
		Drawing2D::GraphicsState^ state = graphics->Save();
		graphics->TranslateTransform(screenPosition->X, screenPosition->Y);
		graphics->RotateTransform(_rotation);
		graphics->DrawImage(Image, -drawWidth / 2, -drawHeight / 2, drawWidth, drawHeight);
		graphics->Restore(state);
	}

	// ==================== private 方法 ====================
	/// @brief 魔法球：外圈半透明（光暈）＋ 內圈實心 ＋ 中間一點白色
	private: void DrawOrb(Graphics^ graphics, Vector2d^ screenPosition)
	{
		float x = screenPosition->X;
		float y = screenPosition->Y;

		SolidBrush^ glowBrush = gcnew SolidBrush(Color::FromArgb(90, OrbColor));
		SolidBrush^ coreBrush = gcnew SolidBrush(OrbColor);
		graphics->FillEllipse(glowBrush, x - OrbRadius * 2, y - OrbRadius * 2, (float)(OrbRadius * 4), (float)(OrbRadius * 4));
		graphics->FillEllipse(coreBrush, x - OrbRadius, y - OrbRadius, (float)(OrbRadius * 2), (float)(OrbRadius * 2));
		graphics->FillEllipse(Brushes::White, x - 3, y - 3, 6.0f, 6.0f);
		delete glowBrush;
		delete coreBrush;
	}
	};
}
