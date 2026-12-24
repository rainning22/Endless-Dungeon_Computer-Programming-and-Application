#pragma once
#include "Vector2d.h"   // 位置、方向
// =============================================================================
/**
@file Skill.h
@brief 技能

@verbatim
每次升級，從 3 個隨機技能裡選 1 個（Player::RollSkillChoices、Player::LearnSkill）。

技能分兩種：
  主動技能（IsActive = true）：學了之後放進 Player::ActiveSkills，按滑鼠右鍵施放、滾輪切換。
                               施放要花 SP，施放後要冷卻一段時間才能再用。每個主動技能只能學一次。
  被動強化（IsActive = false）：學了馬上生效（加在玩家身上），可以重複學、效果疊加。

主動技能（proposal 上的三個範例），每個寫成一個子類別：
  EarthWallSkill      土牆術  ：在滑鼠方向召喚一道土牆（3 塊），擋住怪物的子彈
  ShadowCloneSkill    影子術  ：第一次按在原地留下分身；之後任何時候再按，瞬間回到分身的位置
  CorrosiveTrailSkill 腐蝕軌跡：一段時間內走過的地方留下腐蝕軌跡，怪物碰到會扣血
被動強化（直接用 Skill 這個類別，效果寫在 Player::LearnSkill）：
  攻擊強化（基礎攻擊力 +1）、多重射擊（遠程 / 法術每次多 1 顆子彈）、生命強化（HP 上限 +2）、魔力強化（SP 上限 +10）

技能不認識 Player、GameController：
  Player 每次 Tick 呼叫 Update（冷卻、持續時間），右鍵時呼叫 Use；
  GameController 透過 Player 問技能「這顆子彈有沒有被擋住」（BlocksBullet）、
  「這隻怪物要扣多少血」（DamageTo），所以三種主動技能都用同樣的 virtual 方法處理。

時間單位都是 Tick（timer 15ms 一次，約 66 Tick = 1 秒）
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// @brief 技能
	///
	/// 詳細說明見檔案 Skill.h
	public ref class Skill
	{
	// ==================== public 變數 ====================
	public:
		String^ Name;          ///< 技能名稱（程式用的英文，例如 "earth_wall"）
		String^ DisplayName;   ///< 中文名稱（升級選單、狀態列顯示）
		String^ Description;   ///< 說明（升級選單顯示）
		bool IsActive;         ///< true = 主動技能（右鍵施放）、false = 被動強化（學了馬上生效）
		int SpCost;            ///< 施放要花多少 SP（被動是 0）
		int CooldownTicks;     ///< 施放後要冷卻幾次 Tick
		int RemainingCooldown; ///< 還要冷卻幾次 Tick（0 = 可以施放）

	// ==================== 建構子 ====================
	public: Skill(String^ name, String^ displayName, String^ description, bool isActive, int spCost, int cooldownTicks)
	{
		Name = name;
		DisplayName = displayName;
		Description = description;
		IsActive = isActive;
		SpCost = spCost;
		CooldownTicks = cooldownTicks;
		RemainingCooldown = 0;
	}

	// ==================== public 方法 ====================
	/// @brief 所有技能的名稱（升級時從這裡抽）
	public: static array<String^>^ AllNames()
	{
		return gcnew array<String^> { "earth_wall", "shadow_clone", "corrosive_trail", "attack_up", "multi_shot", "max_hp_up", "max_sp_up" };
	}

	/// @brief 依照名稱產生技能（宣告在下面，因為要用到後面的子類別）
	public: static Skill^ Create(String^ name);

	/// @brief 冷卻好了沒
	public: bool IsReady()
	{
		return RemainingCooldown <= 0;
	}

	/// @brief 這次施放要花多少 SP（影子術：已經有分身時，瞬移回去不用 SP）
	public: virtual int SpCostNow()
	{
		return SpCost;
	}

	/// @brief 施放：playerPosition = 玩家位置（影子術會直接改它來瞬移）、mouseWorld = 滑鼠的世界座標
	///
	/// 成功回傳 true（扣 SP、開始冷卻由 Player 做）
	public: virtual bool Use(Vector2d^ playerPosition, Vector2d^ mouseWorld)
	{
		return false;
	}

	/// @brief 每次 Tick 呼叫：冷卻倒數（子類別改寫時要記得呼叫 Skill::Update）
	///
	/// playerFeet = 玩家腳底的世界座標（腐蝕軌跡留在這裡）
	public: virtual void Update(Vector2d^ playerFeet)
	{
		if (RemainingCooldown > 0)
		{
			RemainingCooldown--;
		}
	}

	/// @brief 怪物的子彈飛到 point 時，有沒有被這個技能擋住（土牆術）
	public: virtual bool BlocksBullet(Vector2d^ point)
	{
		return false;
	}

	/// @brief 碰撞箱 hitBox 的怪物這次 Tick 要被這個技能扣多少血（腐蝕軌跡）
	public: virtual int DamageTo(RectangleF hitBox)
	{
		return 0;
	}

	/// @brief 畫出技能在地圖上的東西（土牆、分身、軌跡）
	public: virtual void Draw(Graphics^ graphics, Vector2d^ offset)
	{
	}

	/// @brief 狀態列額外顯示的文字（例如影子術放好分身時提示「再按右鍵瞬移回去」）
	public: virtual String^ StatusText()
	{
		return L"";
	}
	};

	// =========================================================================
	/// @brief 土牆術：在玩家往滑鼠方向 96 像素的地方，召喚一道和方向垂直的土牆（3 塊 48×48）
	///
	/// 土牆持續 300 Tick（約 4.5 秒），怪物的子彈碰到就消失；玩家和怪物可以穿過去
	// =========================================================================
	public ref class EarthWallSkill : public Skill
	{
	// ==================== public 變數 ====================
	public:
		static const int WallTicks = 300;   ///< 土牆持續幾次 Tick

	// ==================== private 變數 ====================
	private:
		array<RectangleF>^ _blocks;   ///< 土牆的 3 塊（世界座標）
		int _remainingTicks;          ///< 土牆還剩幾次 Tick（0 = 沒有土牆）

	// ==================== 建構子 ====================
	public: EarthWallSkill()
		: Skill("earth_wall", L"土牆術", L"在滑鼠方向召喚一道土牆，擋住怪物的子彈（約 4.5 秒）", true, 4, 400)
	{
		_blocks = gcnew array<RectangleF>(3);
		_remainingTicks = 0;
	}

	// ==================== public 方法 ====================
	public: virtual bool Use(Vector2d^ playerPosition, Vector2d^ mouseWorld) override
	{
		Vector2d^ direction = (mouseWorld - playerPosition)->Normalized();
		if (direction->Length() == 0)
		{
			direction = gcnew Vector2d(1, 0);   // 滑鼠剛好在玩家身上：往右
		}
		Vector2d^ center = playerPosition + direction * 96.0f;               // 土牆中間那塊的中心
		Vector2d^ along = gcnew Vector2d(-direction->Y, direction->X);       // 和方向垂直（土牆排列的方向）
		for (int index = 0; index < 3; index++)
		{
			Vector2d^ blockCenter = center + along * ((index - 1) * 44.0f);  // -1、0、1 → 往兩邊排，每塊隔 44（稍微重疊，不留縫）
			_blocks[index] = RectangleF(blockCenter->X - 24, blockCenter->Y - 24, 48, 48);
		}
		_remainingTicks = WallTicks;
		return true;
	}

	public: virtual void Update(Vector2d^ playerFeet) override
	{
		Skill::Update(playerFeet);
		if (_remainingTicks > 0)
		{
			_remainingTicks--;
		}
	}

	public: virtual bool BlocksBullet(Vector2d^ point) override
	{
		if (_remainingTicks <= 0)
		{
			return false;
		}
		for each (RectangleF block in _blocks)
		{
			if (block.Contains(point->X, point->Y))
			{
				return true;
			}
		}
		return false;
	}

	public: virtual void Draw(Graphics^ graphics, Vector2d^ offset) override
	{
		if (_remainingTicks <= 0)
		{
			return;
		}
		SolidBrush^ earthBrush = gcnew SolidBrush(Color::FromArgb(150, 100, 60));   // 土黃色
		Pen^ edgePen = gcnew Pen(Color::FromArgb(80, 50, 25), 3);                   // 深咖啡色邊
		for each (RectangleF block in _blocks)
		{
			RectangleF screenBlock = RectangleF(block.X + offset->X, block.Y + offset->Y, block.Width, block.Height);
			graphics->FillRectangle(earthBrush, screenBlock);
			graphics->DrawRectangle(edgePen, screenBlock.X, screenBlock.Y, screenBlock.Width, screenBlock.Height);
		}
		delete earthBrush;
		delete edgePen;
	}
	};

	// =========================================================================
	/// @brief 影子術：第一次施放 → 在玩家現在的位置留下一個半透明分身（花 SP）
	///
	/// 之後任何時候再施放 → 瞬間回到分身的位置，分身消失（不花 SP）
	// =========================================================================
	public ref class ShadowCloneSkill : public Skill
	{
	// ==================== public 變數 ====================
	public:
		bool HasClone;   ///< 現在有沒有分身

	// ==================== private 變數 ====================
	private:
		Vector2d^ _clonePosition;   ///< 分身的位置（和玩家的 Position 一樣是圖片中心）
		Bitmap^ _image;             ///< 分身的圖（玩家站著的圖）

	// ==================== 建構子 ====================
	public: ShadowCloneSkill()
		: Skill("shadow_clone", L"影子術", L"在原地留下分身；之後再按一次，瞬間回到分身的位置", true, 3, 30)
	{
		HasClone = false;
		_clonePosition = gcnew Vector2d(0, 0);
		_image = gcnew Bitmap("Assets\\sprites\\knight_m_idle_anim_f0.png");
	}

	// ==================== public 方法 ====================
	public: virtual int SpCostNow() override
	{
		if (HasClone)
		{
			return 0;   // 瞬移回去不花 SP
		}
		return SpCost;
	}

	public: virtual bool Use(Vector2d^ playerPosition, Vector2d^ mouseWorld) override
	{
		if (!HasClone)
		{
			_clonePosition = gcnew Vector2d(playerPosition->X, playerPosition->Y);   // 複製一份（不能直接存 playerPosition，玩家走了它也會跟著變）
			HasClone = true;
		}
		else
		{
			playerPosition->X = _clonePosition->X;   // 直接改玩家的位置 → 瞬移
			playerPosition->Y = _clonePosition->Y;
			HasClone = false;
		}
		return true;
	}

	/// @brief 分身：玩家的圖畫成半透明（放大 3 倍，和玩家一樣）
	public: virtual void Draw(Graphics^ graphics, Vector2d^ offset) override
	{
		if (!HasClone)
		{
			return;
		}
		int drawWidth = _image->Width * 3;
		int drawHeight = _image->Height * 3;
		int left = (int)(_clonePosition->X + offset->X) - drawWidth / 2;
		int top = (int)(_clonePosition->Y + offset->Y) - drawHeight / 2;

		// ColorMatrix：第 4 行第 4 列是透明度，0.45 = 45% 不透明
		Imaging::ColorMatrix^ matrix = gcnew Imaging::ColorMatrix();
		matrix->Matrix33 = 0.45f;
		Imaging::ImageAttributes^ attributes = gcnew Imaging::ImageAttributes();
		attributes->SetColorMatrix(matrix);
		graphics->DrawImage(_image, Rectangle(left, top, drawWidth, drawHeight), 0, 0, _image->Width, _image->Height, GraphicsUnit::Pixel, attributes);
		delete attributes;
	}

	public: virtual String^ StatusText() override
	{
		if (HasClone)
		{
			return L"（分身已放好，再按右鍵瞬移回去）";
		}
		return L"";
	}
	};

	// =========================================================================
	/// @brief 腐蝕軌跡：施放後 330 Tick（約 5 秒）內，每 6 Tick 在腳底留下一攤腐蝕液（半徑 20）
	///
	/// 每攤留 200 Tick（約 3 秒）；每 33 Tick（約 0.5 秒）碰到腐蝕液的怪物扣 3 血
	// =========================================================================
	public ref class CorrosiveTrailSkill : public Skill
	{
	// ==================== public 變數 ====================
	public:
		static const int ActiveTicks = 330;      ///< 施放後持續留下軌跡幾次 Tick
		static const int PuddleTicks = 200;      ///< 每攤腐蝕液留幾次 Tick
		static const int PuddleRadius = 20;      ///< 腐蝕液的半徑（像素）
		static const int DamageInterval = 33;    ///< 每隔幾次 Tick 扣一次血
		static const int Damage = 3;             ///< 每次扣多少血

	// ==================== private 變數 ====================
	private:
		int _activeTicksLeft;               ///< 還要留下軌跡幾次 Tick（0 = 沒有在施放）
		List<Vector2d^>^ _puddles;          ///< 每攤腐蝕液的位置（世界座標）
		List<int>^ _puddleTicksLeft;        ///< 每攤腐蝕液還剩幾次 Tick（和 _puddles 一一對應）
		int _damageTick;                    ///< 扣血計時：0 ~ DamageInterval-1，等於 0 的那次 Tick 才扣血

	// ==================== 建構子 ====================
	public: CorrosiveTrailSkill()
		: Skill("corrosive_trail", L"腐蝕軌跡", L"約 5 秒內走過的地方留下腐蝕液，怪物碰到會扣血", true, 6, 660)
	{
		_activeTicksLeft = 0;
		_puddles = gcnew List<Vector2d^>();
		_puddleTicksLeft = gcnew List<int>();
		_damageTick = 0;
	}

	// ==================== public 方法 ====================
	public: virtual bool Use(Vector2d^ playerPosition, Vector2d^ mouseWorld) override
	{
		_activeTicksLeft = ActiveTicks;
		return true;
	}

	public: virtual void Update(Vector2d^ playerFeet) override
	{
		Skill::Update(playerFeet);

		// 施放中：每 6 Tick 在腳底留一攤
		if (_activeTicksLeft > 0)
		{
			if (_activeTicksLeft % 6 == 0)
			{
				_puddles->Add(gcnew Vector2d(playerFeet->X, playerFeet->Y));
				_puddleTicksLeft->Add(PuddleTicks);
			}
			_activeTicksLeft--;
		}

		// 每攤倒數，時間到就移除（從後面往前，RemoveAt 才不會跳過）
		for (int index = _puddles->Count - 1; index >= 0; index--)
		{
			_puddleTicksLeft[index] = _puddleTicksLeft[index] - 1;
			if (_puddleTicksLeft[index] <= 0)
			{
				_puddles->RemoveAt(index);
				_puddleTicksLeft->RemoveAt(index);
			}
		}

		_damageTick = (_damageTick + 1) % DamageInterval;
	}

	/// @brief 怪物的碰撞箱往外擴一個半徑，腐蝕液的中心在裡面 → 碰到了
	public: virtual int DamageTo(RectangleF hitBox) override
	{
		if (_damageTick != 0)
		{
			return 0;
		}
		RectangleF area = hitBox;
		area.Inflate((float)PuddleRadius, (float)PuddleRadius);
		for each (Vector2d^ puddle in _puddles)
		{
			if (area.Contains(puddle->X, puddle->Y))
			{
				return Damage;
			}
		}
		return 0;
	}

	/// @brief 半透明綠色的圓
	public: virtual void Draw(Graphics^ graphics, Vector2d^ offset) override
	{
		SolidBrush^ puddleBrush = gcnew SolidBrush(Color::FromArgb(110, 90, 220, 60));
		for each (Vector2d^ puddle in _puddles)
		{
			float left = puddle->X + offset->X - PuddleRadius;
			float top = puddle->Y + offset->Y - PuddleRadius;
			graphics->FillEllipse(puddleBrush, left, top, (float)(PuddleRadius * 2), (float)(PuddleRadius * 2));
		}
		delete puddleBrush;
	}
	};

	// =========================================================================
	/// @brief Skill::Create：依照名稱產生技能（要寫在所有子類別後面，才認識它們）
	// =========================================================================
	inline Skill^ Skill::Create(String^ name)
	{
		if (name == "earth_wall")
		{
			return gcnew EarthWallSkill();
		}
		if (name == "shadow_clone")
		{
			return gcnew ShadowCloneSkill();
		}
		if (name == "corrosive_trail")
		{
			return gcnew CorrosiveTrailSkill();
		}
		if (name == "attack_up")
		{
			return gcnew Skill(name, L"攻擊強化", L"基礎攻擊力 +1（可以重複學）", false, 0, 0);
		}
		if (name == "multi_shot")
		{
			return gcnew Skill(name, L"多重射擊", L"遠程、法術武器每次多射 1 顆子彈（可以重複學）", false, 0, 0);
		}
		if (name == "max_hp_up")
		{
			return gcnew Skill(name, L"生命強化", L"HP 上限 +2，並回復 2 HP（可以重複學）", false, 0, 0);
		}
		return gcnew Skill(name, L"魔力強化", L"SP 上限 +10，並回復 10 SP（可以重複學）", false, 0, 0);
	}
}
