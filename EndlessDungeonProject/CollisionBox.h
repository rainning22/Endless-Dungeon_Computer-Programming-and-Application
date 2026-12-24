#pragma once
#include "Vector2d.h"   // 擁有者的位置
// =============================================================================
/**
@file CollisionBox.h
@brief 碰撞箱

@verbatim
玩家、怪物、子彈各自裝一個（成員變數 Box），判斷「兩個東西有沒有碰到」都用它。
牆壁不用：牆是房間的格子，用 Room::IsWalkableAt 判斷。

碰撞箱只記「形狀」和「相對於擁有者位置的偏移」，不記世界座標：
  擁有者的 Position 每次 Tick 都會換成新的 Vector2d，所以要用的時候再把位置傳進來。
  世界座標的範圍 = 擁有者位置 + 偏移

兩種形狀：
  矩形：CollisionBox(offsetX, offsetY, width, height) → 左上角在「位置 + (offsetX, offsetY)」
        玩家（身體）、怪物（身體）用
  圓形：CollisionBox(radius) → 圓心就在擁有者的位置
        子彈用（子彈畫出來是圓的，判斷也用圓）

用法（GameController）：
  bullet->Box->Overlaps(bullet->Position, monster->Box, monster->Position)
  → 「子彈的碰撞箱放在子彈的位置」和「怪物的碰撞箱放在怪物的位置」有沒有重疊
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;

	/// @brief 碰撞箱
	///
	/// 詳細說明見檔案 CollisionBox.h
	public ref class CollisionBox
	{
	// ==================== public 變數 ====================
	public:
		bool IsCircle;   ///< true = 圓形（子彈）、false = 矩形
		float OffsetX;   ///< 矩形：左上角相對於擁有者位置的偏移
		float OffsetY;
		float Width;     ///< 矩形：寬
		float Height;    ///< 矩形：高
		float Radius;    ///< 圓形：半徑（圓心 = 擁有者的位置）

	// ==================== 建構子 ====================
	/// @brief 矩形碰撞箱：左上角在「擁有者位置 + (offsetX, offsetY)」，大小 width × height
	public: CollisionBox(float offsetX, float offsetY, float width, float height)
	{
		IsCircle = false;
		OffsetX = offsetX;
		OffsetY = offsetY;
		Width = width;
		Height = height;
		Radius = 0;
	}

	/// @brief 圓形碰撞箱：圓心就是擁有者的位置
	public: CollisionBox(float radius)
	{
		IsCircle = true;
		OffsetX = -radius;   // 外接正方形的左上角（WorldRect 用）
		OffsetY = -radius;
		Width = radius * 2;
		Height = radius * 2;
		Radius = radius;
	}

	// ==================== public 方法 ====================
	/// @brief 擁有者站在 ownerPosition 時，碰撞箱在世界座標的範圍（圓形就是外接正方形）
	public: RectangleF WorldRect(Vector2d^ ownerPosition)
	{
		return RectangleF(ownerPosition->X + OffsetX, ownerPosition->Y + OffsetY, Width, Height);
	}

	/// @brief 我（站在 myPosition）和 other（站在 otherPosition）有沒有碰到
	public: bool Overlaps(Vector2d^ myPosition, CollisionBox^ other, Vector2d^ otherPosition)
	{
		// 矩形碰矩形
		if (!IsCircle && !other->IsCircle)
		{
			return WorldRect(myPosition).IntersectsWith(other->WorldRect(otherPosition));
		}
		// 圓碰圓：圓心距離小於兩個半徑加起來
		if (IsCircle && other->IsCircle)
		{
			float distance = (myPosition - otherPosition)->Length();
			return distance < Radius + other->Radius;
		}
		// 圓碰矩形：看哪一個是圓
		if (IsCircle)
		{
			return CircleHitsRect(myPosition, Radius, other->WorldRect(otherPosition));
		}
		return CircleHitsRect(otherPosition, other->Radius, WorldRect(myPosition));
	}

	// ==================== private 方法 ====================
	/// @brief 圓（圓心 center、半徑 radius）有沒有碰到矩形 rect：
	///
	/// 找矩形上離圓心最近的點，距離小於半徑就是碰到
	private: static bool CircleHitsRect(Vector2d^ center, float radius, RectangleF rect)
	{
		float nearestX = Math::Max(rect.Left, Math::Min(center->X, rect.Right));
		float nearestY = Math::Max(rect.Top, Math::Min(center->Y, rect.Bottom));
		float distanceX = center->X - nearestX;
		float distanceY = center->Y - nearestY;
		return distanceX * distanceX + distanceY * distanceY < radius * radius;
	}
	};
}
