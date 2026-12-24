#pragma once
#include "Monster.h"   // Boss 是一種比較大、比較硬的怪物：走動、動畫、血量、被打都沿用 Monster
// =============================================================================
/**
@file Boss.h
@brief Boss（每間 Boss 房正中間一隻）

@verbatim
和其他怪物一樣繼承 Monster，差別：
  1. 體型放大 5 倍（一般怪物 3 倍）、血量 80 × 區域等級、走得比較慢
  2. 一輪攻擊 600 Tick（約 9 秒），依序是：
       第   0 Tick       環狀散射：往四面八方 20 顆
       第  60~200 Tick   螺旋彈：每 6 Tick 射 3 顆（互隔 120 度），每次轉 30 度
       第 260 Tick       追蹤彈：3 顆（-25、0、25 度）
       第 330、360、390  場地彈幕：從房間地板的四個角落，各朝玩家射 3 顆
       第 420 Tick 起    衝撞：先停下來蓄力 40 Tick（腳下畫出紅色的衝撞方向），
                         再用 7 像素 / Tick 往玩家衝 45 Tick；衝撞中撞到玩家扣 1 HP（GameController 判斷）
  3. 不算在房間的 MonsterCount 裡，所以完全不會封門（GameController 生 Boss 時不加）
  4. 打倒後得到大量經驗值，房間正中間出現寶箱（GameController::RemoveDeadMonsters）

只在自己的房間裡走動、衝撞（沿用 Monster 的 CanStandAt），所以玩家可以逃到通道裡。
圖片：0x72 素材的大型怪物只有 3 種，依照區域輪流用：大殭屍 → 食人魔 → 大惡魔 → 大殭屍……
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// @brief Boss（每間 Boss 房正中間一隻）
	///
	/// 詳細說明見檔案 Boss.h
	public ref class Boss : public Monster
	{
	// ==================== public 變數 ====================
	public:
		static const int ChargeStartTick = 420;     ///< 衝撞：第幾個 Tick 開始蓄力
		static const int ChargeWindupTicks = 40;    ///< 蓄力幾次 Tick（站著不動，給玩家時間閃）
		static const int ChargeDashTicks = 45;      ///< 衝幾次 Tick
		static const float ChargeSpeed = 7.0f;      ///< 衝撞速度（像素 / Tick）

		int ZoneLevel;   ///< 所在區域的等級（第 6 區以後的 Boss 一樣會出現，血量繼續變多）

	// ==================== private 變數 ====================
	private:
		Vector2d^ _chargeDirection;   ///< 衝撞的方向（蓄力時一直瞄準玩家，開始衝的那一刻固定下來）

	// ==================== 建構子 ====================
	public: Boss(int zoneLevel, Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster(SpriteNameOfZone(zoneLevel), Math::Min(zoneLevel, 5), position, homeRoom, random)
	{
		ZoneLevel = zoneLevel;
		ImageScale = 5;            // 比一般怪物大
		ResetBox();                // 放大了，碰撞箱也要跟著變大
		MaxHp = 80 * zoneLevel;    // 第 1 區 80、第 2 區 160……
		Hp = MaxHp;
		MoveSpeed = 1.0f;
		BulletSpeedRate = BulletSpeedRateOfExtraLevel(Math::Max(zoneLevel - 5, 0));   // 第 6 區以後子彈也變快
		_chargeDirection = gcnew Vector2d(1, 0);
	}

	// ==================== public 方法 ====================
	/// @brief 正在蓄力嗎（站著不動、準備衝）
	public: bool IsWindingUp()
	{
		return AttackTick >= ChargeStartTick && AttackTick < ChargeStartTick + ChargeWindupTicks;
	}

	/// @brief 正在衝撞嗎（這時候碰到玩家會扣血）
	public: bool IsCharging()
	{
		int dashStart = ChargeStartTick + ChargeWindupTicks;
		return AttackTick >= dashStart && AttackTick < dashStart + ChargeDashTicks;
	}

	/// @brief 畫出來：蓄力時先在腳下畫一條紅色的衝撞方向（畫在 Boss 下面），再畫 Boss 本身
	public: virtual void Draw(Graphics^ graphics, Vector2d^ offset) override
	{
		if (IsWindingUp())
		{
			Vector2d^ start = Position + offset;
			Vector2d^ end = start + _chargeDirection * (ChargeSpeed * ChargeDashTicks);   // 最遠衝到哪裡
			Pen^ warningPen = gcnew Pen(Color::FromArgb(120, 255, 40, 40), 40);
			graphics->DrawLine(warningPen, start->X, start->Y, end->X, end->Y);
			delete warningPen;
		}
		Monster::Draw(graphics, offset);
	}

	// ==================== protected 方法 ====================
	protected: virtual int AttackCycleTicks() override
	{
		return 600;
	}

	/// @brief 走動：衝撞時往固定方向衝、蓄力時站著，其他時候和一般怪物一樣隨機走
	///
	/// 不是衝撞中就一直瞄準玩家（蓄力第一次 Tick 畫出來的衝撞方向才會是對的）
	protected: virtual void Move(Vector2d^ playerTarget) override
	{
		if (IsCharging())
		{
			TryMove(_chargeDirection, ChargeSpeed);   // 方向已經固定；撞到牆就停在牆邊，等衝撞時間結束
			return;
		}
		Vector2d^ toPlayer = (playerTarget - BodyCenter())->Normalized();
		if (toPlayer->Length() > 0)
		{
			_chargeDirection = toPlayer;
		}
		if (IsWindingUp())
		{
			StandStill();
			return;
		}
		Monster::Move(playerTarget);
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		// 環狀散射
		if (AttackTick == 0)
		{
			FireRing(bullets, 20, 0.0f, 7.0f, 0.55f, 500);
		}

		// 螺旋彈：3 條手臂一起轉
		if (AttackTick >= 60 && AttackTick <= 200 && AttackTick % 6 == 0)
		{
			float angle = (AttackTick - 60) / 6 * 30.0f;   // 第幾發 × 30 度
			FireRing(bullets, 3, angle, 6.0f, 0.7f, 450);
		}

		// 追蹤彈
		if (AttackTick == 260)
		{
			Vector2d^ direction = AimDirection(target);
			for (int index = -1; index <= 1; index++)
			{
				bullets->Add(gcnew TrackingBullet(BodyCenter(), 7.0f, direction->Rotate(index * 25.0f), 0.7f, 450, 150, 0.03f));
			}
		}

		// 場地彈幕：從房間的四個角落射
		if (AttackTick == 330 || AttackTick == 360 || AttackTick == 390)
		{
			FireFromRoomCorners(target, bullets);
		}
	}

	// ==================== private 方法 ====================
	/// @brief 依照區域選圖片：大型怪物只有 3 種，輪流用
	private: static String^ SpriteNameOfZone(int zoneLevel)
	{
		int kind = (zoneLevel - 1) % 3;
		if (kind == 0)
		{
			return "big_zombie";
		}
		if (kind == 1)
		{
			return "ogre";
		}
		return "big_demon";
	}

	/// @brief 場地彈幕：房間地板四個角落的格子中心，各朝玩家射 3 顆（-10、0、10 度）
	private: void FireFromRoomCorners(Vector2d^ target, List<StandardBullet^>^ bullets)
	{
		Rectangle floor = HomeRoom->FloorRect();
		int tile = Room::TileSize;
		array<float>^ cornerXs = { (float)(floor.Left * tile + tile / 2), (float)((floor.Right - 1) * tile + tile / 2) };
		array<float>^ cornerYs = { (float)(floor.Top * tile + tile / 2), (float)((floor.Bottom - 1) * tile + tile / 2) };
		for each (float cornerX in cornerXs)
		{
			for each (float cornerY in cornerYs)
			{
				Vector2d^ corner = gcnew Vector2d(cornerX, cornerY);
				Vector2d^ direction = (target - corner)->Normalized();
				for (int index = -1; index <= 1; index++)
				{
					bullets->Add(gcnew StandardBullet(corner, 6.0f, direction->Rotate(index * 10.0f), 0.65f, 500));
				}
			}
		}
	}
	};
}
