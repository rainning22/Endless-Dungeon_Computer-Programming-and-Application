#pragma once
#include "Room.h"          // 怪物只在自己的房間裡走動
#include "Vector2d.h"      // 位置、方向
#include "EnemyBullet.h"   // 怪物射出的子彈
#include "CollisionBox.h"  // 碰撞箱（身體，被玩家打）
// =============================================================================
/**
@file Monster.h
@brief 怪物

@verbatim
攻擊方式改自範例專案 SampleProject 的 Monster.h（MonsterA ~ MonsterI，說明見 Doc1.pdf）：
  第 1 區：A 雙彈散射、B 延遲連射、C 速度差
  第 2 區：D 五方向扇形、E 波浪彈幕、F 有限追蹤
  第 3 區：G 交錯雙段、H 重型混合、I 追蹤混合
第 4、5 區是照同樣的格式新寫的（範例沒有）：
  第 4 區：J 雙重環形、K 旋轉螺旋、L 追蹤扇形
  第 5 區：M 三連狙擊、N 波浪環、O 三段綜合
第 6 區以後：沿用第 5 區的 M / N / O，再呼叫 Strengthen 加強數值（每多一區：血量 +30%、子彈速度 +5%，最多 1.5 倍）

和範例不一樣的地方：
  1. 共同的東西放在父類別 Monster：血量、在房間裡隨機走動、動畫圖片、碰撞箱、畫圖
     MonsterA ~ I 只寫「怎麼攻擊」（Attack）和「多久一輪」（AttackCycleTicks）
  2. 子彈不放在怪物自己身上，而是加進 GameController 的 EnemyBullets
     → 怪物死掉之後，已經射出去的子彈還會繼續飛；打到玩家的判斷也統一在一個地方做
  3. 第一次攻擊延遲 1~3 秒（範例是第 0 幀馬上攻擊，玩家一進房間就會被所有怪物同時射）
  4. 改名：Attact → Attack、_frameCount → AttackTick

Position 是怪物的「腳底中心」（世界座標）：圖片底部對齊這一點畫，走路的碰撞也用腳底
（怪物圖片高度不一樣，用腳底當基準比較好對齊地板）
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// @brief 怪物
	///
	/// 詳細說明見檔案 Monster.h
	public ref class Monster
	{
	// ==================== public 變數 ====================
	public:
		static const int HurtFlashTicks = 10;     ///< 被打到後閃爍幾次 Tick

		Vector2d^ Position;   ///< 腳底中心（世界座標）
		Room^ HomeRoom;       ///< 所在的房間：只在這個房間裡走動（在畫面內才會動、才會攻擊，見 GameController::Update）
		int Tier;             ///< 等級（= 區域等級 1~5；第 6 區以後還是 5，另外用 ExtraLevel 加強）
		int MaxHp;            ///< 最大血量
		int Hp;               ///< 目前血量
		float MoveSpeed;      ///< 每次 Tick 走幾像素
		int ImageScale;       ///< 圖片放大倍數（一般怪物 3，和玩家一樣；Boss 5）
		int ExtraLevel;       ///< 比第 5 區多幾區（第 6 區 = 1）：經驗值算 (Tier + ExtraLevel) × 3
		float BulletSpeedRate; ///< 射出的子彈速度乘上多少（第 5 區以前 1）
		CollisionBox^ Box;    ///< 碰撞箱：身體的範圍（被子彈、腐蝕軌跡打；Boss 衝撞撞玩家）

	// ==================== protected 變數（子類別 MonsterA ~ I 會用到） ====================
	protected:
		int AttackTick;       ///< 攻擊循環走到第幾個 Tick：0 ~ AttackCycleTicks()-1（負數 = 還在等第一次攻擊）

	// ==================== private 變數 ====================
	private:
		Random^ _random;              ///< 決定走路方向
		Vector2d^ _moveDirection;     ///< 現在走的方向（長度 1；(0,0) = 站著不動）
		int _moveTicksLeft;           ///< 這個方向還要走幾次 Tick，0 就換方向
		bool _facingLeft;             ///< 是否面向左
		bool _isMoving;               ///< 這次 Tick 有沒有走動
		int _animFrame;               ///< 動畫第幾張（0~3）
		int _animTicks;               ///< 動畫計時：每 6 Tick 換下一張
		int _hurtFlashTicks;          ///< 被打到後還要閃幾次 Tick
		array<Bitmap^>^ _idleRight;   ///< 站著（面向右）4 張
		array<Bitmap^>^ _idleLeft;    ///< 站著（面向左）4 張：右邊的左右翻轉
		array<Bitmap^>^ _runRight;    ///< 走路（面向右）4 張
		array<Bitmap^>^ _runLeft;     ///< 走路（面向左）4 張

	// ==================== 建構子 ====================
	/// @brief spriteName = 圖片名稱（例如 "goblin" → goblin_idle_anim_f0~3.png、goblin_run_anim_f0~3.png）
	///
	/// tier = 等級、position = 腳底位置、homeRoom = 所在房間、random = 共用的亂數產生器
	public: Monster(String^ spriteName, int tier, Vector2d^ position, Room^ homeRoom, Random^ random)
	{
		Tier = tier;
		Position = position;
		HomeRoom = homeRoom;
		_random = random;

		// 血量：同等級武器 1~2 秒打死（1 級 10、2 級 17、3 級 27、4 級 40、5 級 60）
		MaxHp = 10;
		if (tier == 2)
		{
			MaxHp = 17;
		}
		if (tier == 3)
		{
			MaxHp = 27;
		}
		if (tier == 4)
		{
			MaxHp = 40;
		}
		if (tier == 5)
		{
			MaxHp = 60;
		}
		Hp = MaxHp;
		MoveSpeed = 1.5f;
		ImageScale = 3;
		ExtraLevel = 0;
		BulletSpeedRate = 1.0f;

		// 第一次攻擊等 60~180 Tick（約 1~3 秒）：AttackTick 從負數開始數，數到 0 才第一次攻擊
		AttackTick = -_random->Next(60, 181);

		_moveDirection = gcnew Vector2d(0, 0);
		_moveTicksLeft = 0;
		_facingLeft = false;
		_isMoving = false;
		_animFrame = 0;
		_animTicks = 0;
		_hurtFlashTicks = 0;

		// 載入動畫圖片，左邊的用右邊的翻轉
		_idleRight = gcnew array<Bitmap^>(4);
		_idleLeft = gcnew array<Bitmap^>(4);
		_runRight = gcnew array<Bitmap^>(4);
		_runLeft = gcnew array<Bitmap^>(4);
		for (int frameIndex = 0; frameIndex < 4; frameIndex++)
		{
			_idleRight[frameIndex] = gcnew Bitmap("Assets\\sprites\\" + spriteName + "_idle_anim_f" + frameIndex + ".png");
			_idleLeft[frameIndex] = safe_cast<Bitmap^>(_idleRight[frameIndex]->Clone());
			_idleLeft[frameIndex]->RotateFlip(RotateFlipType::RotateNoneFlipX);
			_runRight[frameIndex] = gcnew Bitmap("Assets\\sprites\\" + spriteName + "_run_anim_f" + frameIndex + ".png");
			_runLeft[frameIndex] = safe_cast<Bitmap^>(_runRight[frameIndex]->Clone());
			_runLeft[frameIndex]->RotateFlip(RotateFlipType::RotateNoneFlipX);
		}

		ResetBox();   // 碰撞箱的大小看圖片，所以要在載入圖片之後做
	}

	// ==================== public 方法 ====================
	/// @brief 每次 Tick 更新（只有在畫面內的怪物才會被呼叫，GameController 用 IsOnScreen 判斷）：走動 → 攻擊 → 動畫
	///
	/// playerTarget = 玩家身體中心（瞄準用）、enemyBullets = 射出的子彈加到這裡
	public: void Update(Vector2d^ playerTarget, List<StandardBullet^>^ enemyBullets)
	{
		Move(playerTarget);   // virtual：一般怪物隨機走動，Boss 會改寫成「隨機走動 + 衝撞」

		// 攻擊循環：數到一輪的長度就從 0 重新開始；Attack 裡面看 AttackTick 決定這次要不要射
		if (AttackTick >= AttackCycleTicks())
		{
			AttackTick = 0;
		}
		if (AttackTick >= 0)
		{
			int countBefore = enemyBullets->Count;
			Attack(playerTarget, enemyBullets);
			// 這次新射出的子彈（加在列表最後面）乘上子彈速度倍率
			for (int index = countBefore; index < enemyBullets->Count; index++)
			{
				enemyBullets[index]->MoveSpeed *= BulletSpeedRate;
			}
		}
		AttackTick += 1;

		// 面向：走路時看走的方向，站著時看玩家
		if (_isMoving)
		{
			_facingLeft = _moveDirection->X < 0;
		}
		else
		{
			_facingLeft = playerTarget->X < Position->X;
		}

		// 動畫：每 6 Tick 換下一張
		_animTicks++;
		if (_animTicks >= 6)
		{
			_animTicks = 0;
			_animFrame = (_animFrame + 1) % 4;
		}

		if (_hurtFlashTicks > 0)
		{
			_hurtFlashTicks--;
		}
	}

	/// @brief 第 6 區以後的怪物加強：extraLevel = 比第 5 區多幾區
	///
	/// 每多一區血量 +30％、子彈速度 +5％（子彈最多 1.5 倍，太快會躲不掉）
	public: void Strengthen(int extraLevel)
	{
		ExtraLevel = extraLevel;
		MaxHp = MaxHp * (100 + 30 * extraLevel) / 100;
		Hp = MaxHp;
		BulletSpeedRate = BulletSpeedRateOfExtraLevel(extraLevel);
	}

	/// @brief 比第 5 區多 extraLevel 區時，子彈速度的倍率（Boss 也用）
	public: static float BulletSpeedRateOfExtraLevel(int extraLevel)
	{
		return Math::Min(1.0f + 0.05f * extraLevel, 1.5f);
	}

	/// @brief 被打到：扣血、閃爍
	public: void TakeDamage(int damage)
	{
		Hp -= damage;
		_hurtFlashTicks = HurtFlashTicks;
	}

	/// @brief 死了沒
	public: bool IsDead()
	{
		return Hp <= 0;
	}

	/// @brief 身體的高度（像素）：圖片高度扣掉上面空白的部分（小怪 16 高 → 30、大怪 23 高 → 51）
	public: int BodyHeight()
	{
		return (_idleRight[0]->Height - 6) * ImageScale;
	}

	/// @brief 身體的寬度（像素）：圖片寬度的一半再多一點（小怪 16 寬 → 30、大怪 32 寬 → 54）
	public: int BodyWidth()
	{
		return (_idleRight[0]->Width / 2 + 2) * ImageScale;
	}

	/// @brief 依照現在的放大倍數重新做碰撞箱：寬 BodyWidth()，從腳底往上 BodyHeight()
	///
	/// （建構子最後呼叫一次；Boss 改了 ImageScale 之後要再呼叫一次）
	public: void ResetBox()
	{
		Box = gcnew CollisionBox(-BodyWidth() / 2.0f, (float)-BodyHeight(), (float)BodyWidth(), (float)BodyHeight());
	}

	/// @brief 身體中心（世界座標）：子彈從這裡射出、玩家瞄準這裡
	public: Vector2d^ BodyCenter()
	{
		return gcnew Vector2d(Position->X, Position->Y - BodyHeight() / 2);
	}

	/// @brief 畫出來：圖片底部對齊腳底；被打到時閃爍；受傷後頭上顯示血條
	///
	/// offset = 世界座標 → 螢幕座標的位移向量（virtual：Boss 蓄力時要多畫衝撞方向）
	public: virtual void Draw(Graphics^ graphics, Vector2d^ offset)
	{
		Vector2d^ screenPosition = Position + offset;

		// 被打到時每 2 Tick 切換「畫 / 不畫」
		bool hiddenByFlash = _hurtFlashTicks > 0 && (_hurtFlashTicks / 2) % 2 == 1;
		if (!hiddenByFlash)
		{
			Bitmap^ image;
			if (_isMoving)
			{
				image = _facingLeft ? _runLeft[_animFrame] : _runRight[_animFrame];
			}
			else
			{
				image = _facingLeft ? _idleLeft[_animFrame] : _idleRight[_animFrame];
			}
			int drawWidth = image->Width * ImageScale;
			int drawHeight = image->Height * ImageScale;
			graphics->DrawImage(image, (int)screenPosition->X - drawWidth / 2, (int)screenPosition->Y - drawHeight, drawWidth, drawHeight);
		}

		// 血條：受傷之後才顯示，畫在頭上
		if (Hp < MaxHp)
		{
			int barWidth = 36;
			int barLeft = (int)screenPosition->X - barWidth / 2;
			int barTop = (int)screenPosition->Y - BodyHeight() - 14;
			int filledWidth = barWidth * Math::Max(Hp, 0) / MaxHp;
			graphics->FillRectangle(Brushes::Black, barLeft - 1, barTop - 1, barWidth + 2, 7);
			graphics->FillRectangle(Brushes::Red, barLeft, barTop, filledWidth, 5);
		}
	}

	// ==================== protected 方法（子類別改寫） ====================
	/// @brief 走動：每次 Tick 呼叫一次，一般怪物在房間裡隨機走（Boss 改寫成會衝撞）
	protected: virtual void Move(Vector2d^ playerTarget)
	{
		Wander();
	}

	/// @brief 一輪攻擊循環有幾次 Tick（範例大多是 400 = 6 秒）
	protected: virtual int AttackCycleTicks()
	{
		return 400;
	}

	/// @brief 攻擊：每次 Tick 都會呼叫，子類別看 AttackTick 決定這次要不要射子彈
	///
	/// target = 玩家身體中心、bullets = 子彈加到這裡
	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets)
	{
	}

	/// @brief 從身體中心瞄準 target 的方向（長度 1）
	protected: Vector2d^ AimDirection(Vector2d^ target)
	{
		return (target - BodyCenter())->Normalized();
	}

	/// @brief 環形彈：往四面八方平均射出 count 顆一般子彈（第 4、5 區用）
	///
	/// startAngle = 第一顆的角度（度），其他每顆隔 360 / count 度
	protected: void FireRing(List<StandardBullet^>^ bullets, int count, float startAngle, float radius, float moveSpeed, int existTime)
	{
		Vector2d^ right = gcnew Vector2d(1, 0);
		for (int index = 0; index < count; index++)
		{
			float angle = startAngle + index * 360.0f / count;
			bullets->Add(gcnew StandardBullet(BodyCenter(), radius, right->Rotate(angle), moveSpeed, existTime));
		}
	}

	/// @brief 往 direction（長度 1）走 speed 像素：能站就走過去、回傳 true；撞牆就不動、回傳 false
	protected: bool TryMove(Vector2d^ direction, float speed)
	{
		_moveDirection = direction;   // 面向看這個方向
		Vector2d^ nextPosition = Position + direction * speed;
		if (CanStandAt(nextPosition))
		{
			Position = nextPosition;
			_isMoving = true;
			return true;
		}
		_isMoving = false;
		return false;
	}

	/// @brief 這次 Tick 站著不動（動畫換成站著的圖）
	protected: void StandStill()
	{
		_isMoving = false;
	}

	// ==================== private 方法 ====================
	/// @brief 在房間裡隨機走動：每隔一段時間換一次方向（一半機率站著不動），撞到牆就停下來等下次換方向
	private: void Wander()
	{
		if (_moveTicksLeft <= 0)
		{
			_moveTicksLeft = _random->Next(40, 121);   // 這個方向走 40~120 Tick
			if (_random->Next(2) == 0)
			{
				_moveDirection = gcnew Vector2d(0, 0);   // 站著
			}
			else
			{
				float angle = (float)_random->Next(360);
				_moveDirection = (gcnew Vector2d(1, 0))->Rotate(angle);   // 隨機方向
			}
		}
		_moveTicksLeft--;

		if (_moveDirection->Length() == 0)
		{
			StandStill();
			return;
		}

		if (!TryMove(_moveDirection, MoveSpeed))
		{
			_moveTicksLeft = 0;   // 撞牆：下次 Tick 換方向
		}
	}

	/// @brief 腳底在 position 時能不能站：腳底的小方塊（寬 24、高 12）四個角都要在房間地板上、而且不是障礙牆
	///
	/// （只看自己的房間，不看通道，所以怪物不會走出房間）
	private: bool CanStandAt(Vector2d^ position)
	{
		array<float>^ cornerXs = { position->X - 12, position->X + 11 };
		array<float>^ cornerYs = { position->Y - 12, position->Y - 1 };
		Rectangle floor = HomeRoom->FloorRect();
		for each (float cornerX in cornerXs)
		{
			for each (float cornerY in cornerYs)
			{
				int tileX = Room::WorldToTile(cornerX);
				int tileY = Room::WorldToTile(cornerY);
				if (!floor.Contains(tileX, tileY) || !HomeRoom->IsWalkableTile(tileX, tileY))
				{
					return false;
				}
			}
		}
		return true;
	}
	};

	// =========================================================================
	// 第 1 區（普通）
	// =========================================================================

	/// @brief MonsterA｜雙彈散射：同時發射大小兩顆，大彈瞄準玩家，小彈偏 -30 度
	public ref class MonsterA : public Monster
	{
	public: MonsterA(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("tiny_zombie", 1, position, homeRoom, random)
	{
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		bullets->Add(gcnew StandardBullet(BodyCenter(), 10.0f, direction, 0.5f, 400));
		bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, direction->Rotate(-30.0f), 0.5f, 400));
	}
	};

	/// @brief MonsterB｜延遲連射：第 0 Tick 發大彈，第 100 Tick 重新瞄準發小彈
	public ref class MonsterB : public Monster
	{
	public: MonsterB(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("goblin", 1, position, homeRoom, random)
	{
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick == 0)
		{
			bullets->Add(gcnew StandardBullet(BodyCenter(), 10.0f, AimDirection(target), 0.5f, 400));
		}
		if (AttackTick == 100)
		{
			bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, AimDirection(target), 0.5f, 400));
		}
	}
	};

	/// @brief MonsterC｜速度差：同方向發射大小兩顆，小彈速度是大彈兩倍
	public ref class MonsterC : public Monster
	{
	public: MonsterC(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("skelet", 1, position, homeRoom, random)
	{
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		bullets->Add(gcnew StandardBullet(BodyCenter(), 10.0f, direction, 0.4f, 500));   // 大彈：慢、活得久
		bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, direction, 0.8f, 250));    // 小彈：快、活得短
	}
	};

	// =========================================================================
	// 第 2 區（進階）
	// =========================================================================

	/// @brief MonsterD｜五方向扇形：每隔 20 度一顆，共 5 顆，中間那顆比較大
	public ref class MonsterD : public Monster
	{
	public: MonsterD(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("orc_warrior", 2, position, homeRoom, random)
	{
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		for (int index = -2; index <= 2; index++)
		{
			float radius = 5.0f;
			if (index == 0)
			{
				radius = 8.0f;
			}
			bullets->Add(gcnew StandardBullet(BodyCenter(), radius, direction->Rotate(index * 20.0f), 0.7f, 400));
		}
	}
	};

	/// @brief MonsterE｜波浪彈幕：4 顆波浪子彈（-15、-5、5、15 度），相鄰的擺動方向相反
	public ref class MonsterE : public Monster
	{
	public: MonsterE(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("orc_shaman", 2, position, homeRoom, random)
	{
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		for (int index = 0; index < 4; index++)
		{
			float angle = -15.0f + index * 10.0f;
			float phase = 0.0f;
			if (index % 2 == 1)
			{
				phase = (float)Math::PI;   // 相位差半圈 → 擺動方向相反
			}
			bullets->Add(gcnew WaveBullet(BodyCenter(), 6.0f, direction->Rotate(angle), 0.7f, 400, 20.0f, 0.035f, phase));
		}
	}
	};

	/// @brief MonsterF｜有限追蹤：3 顆（-45、0、45 度），前 120 Tick 慢慢轉向玩家
	public ref class MonsterF : public Monster
	{
	public: MonsterF(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("masked_orc", 2, position, homeRoom, random)
	{
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		for (int index = -1; index <= 1; index++)
		{
			bullets->Add(gcnew TrackingBullet(BodyCenter(), 7.0f, direction->Rotate(index * 45.0f), 0.7f, 400, 120, 0.02f));
		}
	}
	};

	// =========================================================================
	// 第 3 區（較高難度）
	// =========================================================================

	/// @brief MonsterG｜交錯雙段：第 0 Tick 發 3 顆（-30、0、30 度），第 80 Tick 沿同一個方向補 2 顆較快的（-15、15 度）
	///
	/// 一輪 320 Tick
	public ref class MonsterG : public Monster
	{
	private:
		Vector2d^ _attackDirection;   ///< 第一波瞄準的方向（第二波沿用）

	public: MonsterG(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("imp", 3, position, homeRoom, random)
	{
		_attackDirection = gcnew Vector2d(1, 0);
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 320;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick == 0)
		{
			_attackDirection = AimDirection(target);
			for (int index = -1; index <= 1; index++)
			{
				float radius = 5.0f;
				if (index == 0)
				{
					radius = 9.0f;
				}
				bullets->Add(gcnew StandardBullet(BodyCenter(), radius, _attackDirection->Rotate(index * 30.0f), 0.7f, 400));
			}
		}
		if (AttackTick == 80)
		{
			bullets->Add(gcnew StandardBullet(BodyCenter(), 6.0f, _attackDirection->Rotate(-15.0f), 0.85f, 360));
			bullets->Add(gcnew StandardBullet(BodyCenter(), 6.0f, _attackDirection->Rotate(15.0f), 0.85f, 360));
		}
	}
	};

	/// @brief MonsterH｜重型混合：1 顆大型慢速 + 2 顆波浪（±20 度）+ 2 顆快速直線（±10 度），一輪 360 Tick
	public ref class MonsterH : public Monster
	{
	public: MonsterH(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("chort", 3, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);

		// 中間大型慢速子彈
		bullets->Add(gcnew StandardBullet(BodyCenter(), 14.0f, direction, 0.5f, 600));

		// 兩側波浪子彈（擺動方向相反）
		bullets->Add(gcnew WaveBullet(BodyCenter(), 6.0f, direction->Rotate(-20.0f), 0.75f, 440, 22.0f, 0.035f, 0.0f));
		bullets->Add(gcnew WaveBullet(BodyCenter(), 6.0f, direction->Rotate(20.0f), 0.75f, 440, 22.0f, 0.035f, (float)Math::PI));

		// 兩顆快速直線子彈
		bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, direction->Rotate(-10.0f), 0.85f, 360));
		bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, direction->Rotate(10.0f), 0.85f, 360));
	}
	};

	/// @brief MonsterI｜追蹤混合：3 顆直線（-35、0、35 度）+ 2 顆追蹤（±20 度，追蹤比 F 久、比 F 強），一輪 360 Tick
	public ref class MonsterI : public Monster
	{
	public: MonsterI(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("wogol", 3, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);

		for (int index = -1; index <= 1; index++)
		{
			float radius = 5.0f;
			if (index == 0)
			{
				radius = 6.0f;
			}
			bullets->Add(gcnew StandardBullet(BodyCenter(), radius, direction->Rotate(index * 35.0f), 0.8f, 400));
		}

		bullets->Add(gcnew TrackingBullet(BodyCenter(), 7.0f, direction->Rotate(-20.0f), 0.75f, 440, 140, 0.025f));
		bullets->Add(gcnew TrackingBullet(BodyCenter(), 7.0f, direction->Rotate(20.0f), 0.75f, 440, 140, 0.025f));
	}
	};

	// =========================================================================
	// 第 4 區（照同樣格式新寫的）
	// =========================================================================

	/// @brief MonsterJ｜雙重環形：第 0 Tick 往四面八方射 12 顆，第 60 Tick 再射 12 顆（錯開 15 度，補上縫隙）
	///
	/// 一輪 360 Tick
	public ref class MonsterJ : public Monster
	{
	public: MonsterJ(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("pumpkin_dude", 4, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick == 0)
		{
			FireRing(bullets, 12, 0.0f, 6.0f, 0.6f, 400);
		}
		if (AttackTick == 60)
		{
			FireRing(bullets, 12, 15.0f, 6.0f, 0.6f, 400);
		}
	}
	};

	/// @brief MonsterK｜旋轉螺旋：第 0~120 Tick 每 8 Tick 射一對（方向相反），每次轉 24 度，像灑水器一樣轉一圈多
	///
	/// 一輪 360 Tick
	public ref class MonsterK : public Monster
	{
	public: MonsterK(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("big_zombie", 4, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick > 120 || AttackTick % 8 != 0)
		{
			return;
		}
		float angle = AttackTick / 8 * 24.0f;   // 第幾發 × 24 度
		Vector2d^ direction = (gcnew Vector2d(1, 0))->Rotate(angle);
		bullets->Add(gcnew StandardBullet(BodyCenter(), 7.0f, direction, 0.7f, 400));
		bullets->Add(gcnew StandardBullet(BodyCenter(), 7.0f, -direction, 0.7f, 400));
	}
	};

	/// @brief MonsterL｜追蹤扇形：1 顆大型慢速瞄準玩家 + 4 顆追蹤（±20、±40 度），追蹤比 I 更久、更強
	///
	/// 一輪 360 Tick
	public ref class MonsterL : public Monster
	{
	public: MonsterL(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("ogre", 4, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		bullets->Add(gcnew StandardBullet(BodyCenter(), 14.0f, direction, 0.45f, 600));
		for (int index = -2; index <= 2; index++)
		{
			if (index == 0)
			{
				continue;   // 中間已經有大彈
			}
			bullets->Add(gcnew TrackingBullet(BodyCenter(), 7.0f, direction->Rotate(index * 20.0f), 0.75f, 440, 160, 0.03f));
		}
	}
	};

	// =========================================================================
	// 第 5 區（照同樣格式新寫的）
	// =========================================================================

	/// @brief MonsterM｜三連狙擊：第 0、20、40 Tick 各射一組 3 顆快速子彈（±8 度），每組都重新瞄準玩家
	///
	/// 一輪 300 Tick
	public ref class MonsterM : public Monster
	{
	public: MonsterM(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("doc", 5, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 300;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick != 0 && AttackTick != 20 && AttackTick != 40)
		{
			return;
		}
		Vector2d^ direction = AimDirection(target);
		for (int index = -1; index <= 1; index++)
		{
			bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, direction->Rotate(index * 8.0f), 1.0f, 300));
		}
	}
	};

	/// @brief MonsterN｜波浪環：第 0 Tick 往四面八方射 8 顆波浪子彈（相鄰的擺動方向相反），第 90 Tick 再射 8 顆一般子彈（錯開 22.5 度）
	///
	/// 一輪 360 Tick
	public ref class MonsterN : public Monster
	{
	public: MonsterN(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("angel", 5, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick == 0)
		{
			Vector2d^ right = gcnew Vector2d(1, 0);
			for (int index = 0; index < 8; index++)
			{
				float phase = 0.0f;
				if (index % 2 == 1)
				{
					phase = (float)Math::PI;   // 相位差半圈 → 擺動方向相反
				}
				bullets->Add(gcnew WaveBullet(BodyCenter(), 6.0f, right->Rotate(index * 45.0f), 0.65f, 440, 20.0f, 0.035f, phase));
			}
		}
		if (AttackTick == 90)
		{
			FireRing(bullets, 8, 22.5f, 6.0f, 0.7f, 400);
		}
	}
	};

	/// @brief MonsterO｜三段綜合：第 0 Tick 環形 16 顆、第 60 Tick 3 顆追蹤（-30、0、30 度）、第 120 Tick 5 顆快速扇形（每隔 12 度）
	///
	/// 一輪 360 Tick
	public ref class MonsterO : public Monster
	{
	public: MonsterO(Vector2d^ position, Room^ homeRoom, Random^ random)
		: Monster("big_demon", 5, position, homeRoom, random)
	{
	}

	protected: virtual int AttackCycleTicks() override
	{
		return 360;
	}

	protected: virtual void Attack(Vector2d^ target, List<StandardBullet^>^ bullets) override
	{
		if (AttackTick == 0)
		{
			FireRing(bullets, 16, 0.0f, 8.0f, 0.5f, 500);
		}
		if (AttackTick == 60)
		{
			Vector2d^ direction = AimDirection(target);
			for (int index = -1; index <= 1; index++)
			{
				bullets->Add(gcnew TrackingBullet(BodyCenter(), 7.0f, direction->Rotate(index * 30.0f), 0.75f, 440, 140, 0.03f));
			}
		}
		if (AttackTick == 120)
		{
			Vector2d^ direction = AimDirection(target);
			for (int index = -2; index <= 2; index++)
			{
				bullets->Add(gcnew StandardBullet(BodyCenter(), 5.0f, direction->Rotate(index * 12.0f), 0.95f, 320));
			}
		}
	}
	};
}
