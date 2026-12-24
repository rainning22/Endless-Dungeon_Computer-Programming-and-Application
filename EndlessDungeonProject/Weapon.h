#pragma once
#include "Vector2d.h"   // 子彈的位置、方向
#include "Bullet.h"     // 遠程武器、法杖射出的子彈
// =============================================================================
/**
@file Weapon.h
@brief 武器

@verbatim
建構子只要給名稱（圖片檔名去掉 weapon_，例如 "rusty_sword"），
等級、攻擊力、耗 SP、冷卻時間、類型會依照名稱自動設定（SetStatsByName）。

三種類型：
  近戰 TypeMelee ：攻擊時在玩家手上揮一圈（之後做怪物時，揮到的怪物受傷）
  遠程 TypeRanged：射出子彈（弓 → 箭、飛斧 → 旋轉的斧頭），不耗 SP
  法術 TypeMagic ：射出魔法球，耗 SP

武器自己記錄冷卻和攻擊動畫的進度（RemainingCooldown、AttackTicks），
所以兩把武器切換時，各自的冷卻不會互相影響。

角度一律用「度」：0 = 右、90 = 下、180 = 左、-90 = 上（螢幕的 y 軸往下）
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;

	/// @brief 武器
	///
	/// 詳細說明見檔案 Weapon.h
	public ref class Weapon
	{
	// ==================== public 變數 ====================
	public:
		static const int TypeMelee = 0;    ///< 近戰
		static const int TypeRanged = 1;   ///< 遠程
		static const int TypeMagic = 2;    ///< 法術

		static const int ImageScale = 3;             ///< 圖片放大倍數（和角色一樣）
		static const int AttackAnimationTicks = 12;  ///< 攻擊動畫播多久（Tick）
		static const int GripPixels = 4;             ///< 握把：圖片最下面往上幾個像素是手握的地方

		String^ Name;          ///< 名稱（圖片檔名，例如 "rusty_sword"）
		String^ DisplayName;   ///< 顯示用的中文名稱
		int Tier;              ///< 武器等級 1~5
		int Attack;            ///< 攻擊力
		int SpCost;            ///< 每次攻擊耗多少 SP（只有法杖不是 0）
		int CooldownTicks;     ///< 兩次攻擊之間最少隔幾次 Tick
		int WeaponType;        ///< TypeMelee / TypeRanged / TypeMagic
		Bitmap^ Image;         ///< 武器圖片

		int RemainingCooldown; ///< 還要等幾次 Tick 才能再攻擊（0 = 可以攻擊）
		int AttackTicks;       ///< 攻擊動畫還剩幾次 Tick（0 = 沒在攻擊）
		float AttackAngle;     ///< 這次攻擊的方向（度）

	// ==================== private 變數 ====================
	private:
		bool _imagePointsRight;          ///< 圖片是不是朝右（弓是朝右，其他武器是刀尖朝上）
		static Bitmap^ _arrowImage;      ///< 箭的圖片（所有弓共用）

	// ==================== 建構子 ====================
	/// @brief 靜態建構子：第一次用到 Weapon 時執行一次，載入共用的箭圖片
	static Weapon()
	{
		_arrowImage = gcnew Bitmap("Assets\\sprites\\weapon_arrow.png");
	}

	/// @brief name = 武器名稱，例如 gcnew Weapon("rusty_sword")
	public: Weapon(String^ name)
	{
		Name = name;
		SetStatsByName(name);
		Image = gcnew Bitmap("Assets\\sprites\\weapon_" + name + ".png");
		_imagePointsRight = name->StartsWith("bow");

		RemainingCooldown = 0;
		AttackTicks = 0;
		AttackAngle = 0;
	}

	// ==================== public 方法 ====================
	/// @brief 某個等級有哪些武器（寶箱從這裡隨機挑一把）
	public: static array<String^>^ NamesOfTier(int tier)
	{
		if (tier == 1)
		{
			return gcnew array<String^> { "knife", "rusty_sword", "cleaver", "baton_with_spikes", "bow" };
		}
		if (tier == 2)
		{
			return gcnew array<String^> { "machete", "regular_sword", "axe", "hammer", "throwing_axe" };
		}
		if (tier == 3)
		{
			return gcnew array<String^> { "katana", "red_gem_sword", "spear", "mace", "bow_2", "green_magic_staff" };
		}
		if (tier == 4)
		{
			return gcnew array<String^> { "duel_sword", "knight_sword", "saw_sword", "waraxe", "double_axe" };
		}
		return gcnew array<String^> { "golden_sword", "lavish_sword", "anime_sword", "big_hammer", "red_magic_staff" };
	}

	/// @brief 類型的中文名稱（背包顯示用）
	public: String^ TypeText()
	{
		if (WeaponType == TypeRanged)
		{
			return L"遠程";
		}
		if (WeaponType == TypeMagic)
		{
			return L"法術";
		}
		return L"近戰";
	}

	/// @brief 冷卻好了沒
	public: bool IsReady()
	{
		return RemainingCooldown == 0;
	}

	/// @brief 開始一次攻擊：開始冷卻、開始播攻擊動畫
	///
	/// angle = 攻擊方向（度）
	public: void StartAttack(float angle)
	{
		RemainingCooldown = CooldownTicks;
		AttackTicks = AttackAnimationTicks;
		AttackAngle = angle;
	}

	/// @brief 每次 Tick：冷卻和攻擊動畫倒數
	public: void Update()
	{
		if (RemainingCooldown > 0)
		{
			RemainingCooldown--;
		}
		if (AttackTicks > 0)
		{
			AttackTicks--;
		}
	}

	/// @brief 產生這次攻擊射出的子彈；近戰武器沒有子彈，回傳 nullptr
	///
	/// startPosition = 子彈出發的世界座標（玩家的手）、angle = 攻擊方向（度）
	public: Bullet^ CreateBullet(Vector2d^ startPosition, float angle)
	{
		if (WeaponType == TypeMelee)
		{
			return nullptr;
		}

		// 方向角度 → 長度 1 的方向向量
		float radians = angle * (float)Math::PI / 180;
		Vector2d^ direction = gcnew Vector2d((float)Math::Cos(radians), (float)Math::Sin(radians));
		Vector2d^ start = gcnew Vector2d(startPosition->X, startPosition->Y);   // 複製一份，子彈移動時才不會改到玩家的手

		// 法杖：魔法球，每 Tick 9 像素，飛 50 Tick
		if (WeaponType == TypeMagic)
		{
			Color orbColor = Color::FromArgb(90, 230, 90);   // 綠色法杖：綠色
			if (Name == "red_magic_staff")
			{
				orbColor = Color::FromArgb(255, 70, 60);     // 紅色法杖：紅色
			}
			return gcnew Bullet(start, direction * 9.0f, 50, Attack, orbColor);
		}

		// 飛斧：把斧頭本身丟出去，一邊飛一邊轉（每 Tick 轉 24 度）
		if (Name == "throwing_axe")
		{
			return gcnew Bullet(start, direction * 10.0f, 40, Attack, Image, 24.0f);
		}

		// 弓：射出箭，每 Tick 12 像素，飛 40 Tick
		return gcnew Bullet(start, direction * 12.0f, 40, Attack, _arrowImage, 0.0f);
	}

	/// @brief 畫在玩家手上：handX / handY = 手的螢幕座標、aimAngle = 手指向滑鼠的角度（度）
	public: void Draw(Graphics^ graphics, float handX, float handY, float aimAngle)
	{
		float angle = DrawAngle(aimAngle);
		int drawWidth = Image->Width * ImageScale;
		int drawHeight = Image->Height * ImageScale;

		// 把原點移到手上、轉到武器要指的方向，再畫圖（Save / Restore：畫完把座標系統還原）
		Drawing2D::GraphicsState^ state = graphics->Save();
		graphics->TranslateTransform(handX, handY);
		if (_imagePointsRight)
		{
			// 弓：圖片朝右（0 度），轉 angle 度；握在弓的正中間
			graphics->RotateTransform(angle);
			graphics->DrawImage(Image, -drawWidth / 2, -drawHeight / 2, drawWidth, drawHeight);
		}
		else
		{
			// 其他武器：圖片刀尖朝上（-90 度），要轉 angle + 90 度；握在握把（圖片最下面往上 GripPixels）
			graphics->RotateTransform(angle + 90);
			graphics->DrawImage(Image, -drawWidth / 2, -drawHeight + GripPixels * ImageScale, drawWidth, drawHeight);
		}
		graphics->Restore(state);
	}

	// ==================== private 方法 ====================
	/// @brief 現在武器要指向幾度
	private: float DrawAngle(float aimAngle)
	{
		// 近戰攻擊中：從攻擊方向的 -70 度揮到 +70 度（揮一刀）
		if (AttackTicks > 0 && WeaponType == TypeMelee)
		{
			float progress = 1.0f - (float)AttackTicks / AttackAnimationTicks;   // 0 → 1
			float swing = -70 + 140 * progress;
			// 往左攻擊時反過來揮：畫面上看起來一樣是「由上往下砍」
			if (Math::Cos(AttackAngle * Math::PI / 180) < 0)
			{
				swing = -swing;
			}
			return AttackAngle + swing;
		}

		// 遠程、法術攻擊中：指向攻擊方向
		if (AttackTicks > 0)
		{
			return AttackAngle;
		}

		// 平常拿著：一直指向滑鼠
		return aimAngle;
	}

	/// @brief 設定一把武器的數值
	private: void SetStats(String^ displayName, int tier, int attack, int spCost, int cooldownTicks, int weaponType)
	{
		DisplayName = displayName;
		Tier = tier;
		Attack = attack;
		SpCost = spCost;
		CooldownTicks = cooldownTicks;
		WeaponType = weaponType;
	}

	/// @brief 依照名稱設定數值：SetStats(中文名稱, 等級, 攻擊力, 耗 SP, 冷卻 Tick, 類型)
	///
	/// 同一級裡冷卻越久，每秒傷害越高；遠程是同級標準武器每秒傷害的 2/3；法術是同級標準武器攻擊力的 5 倍
	private: void SetStatsByName(String^ name)
	{
		// ---------- 1 級 ----------
		if (name == "knife")
		{
			SetStats(L"小刀", 1, 2, 0, 24, TypeMelee);
		}
		else if (name == "rusty_sword")
		{
			SetStats(L"生鏽的劍", 1, 3, 0, 30, TypeMelee);
		}
		else if (name == "cleaver")
		{
			SetStats(L"剁肉刀", 1, 3, 0, 30, TypeMelee);
		}
		else if (name == "baton_with_spikes")
		{
			SetStats(L"尖刺棍棒", 1, 4, 0, 36, TypeMelee);
		}
		else if (name == "bow")
		{
			SetStats(L"短弓", 1, 3, 0, 45, TypeRanged);
		}
		// ---------- 2 級 ----------
		else if (name == "machete")
		{
			SetStats(L"開山刀", 2, 4, 0, 26, TypeMelee);
		}
		else if (name == "regular_sword")
		{
			SetStats(L"長劍", 2, 5, 0, 30, TypeMelee);
		}
		else if (name == "axe")
		{
			SetStats(L"斧頭", 2, 7, 0, 36, TypeMelee);
		}
		else if (name == "hammer")
		{
			SetStats(L"鎚子", 2, 8, 0, 40, TypeMelee);
		}
		else if (name == "throwing_axe")
		{
			SetStats(L"飛斧", 2, 4, 0, 36, TypeRanged);
		}
		// ---------- 3 級 ----------
		else if (name == "katana")
		{
			SetStats(L"武士刀", 3, 6, 0, 26, TypeMelee);
		}
		else if (name == "red_gem_sword")
		{
			SetStats(L"紅寶石劍", 3, 8, 0, 30, TypeMelee);
		}
		else if (name == "spear")
		{
			SetStats(L"長槍", 3, 10, 0, 34, TypeMelee);
		}
		else if (name == "mace")
		{
			SetStats(L"釘頭錘", 3, 13, 0, 40, TypeMelee);
		}
		else if (name == "bow_2")
		{
			SetStats(L"長弓", 3, 8, 0, 45, TypeRanged);
		}
		else if (name == "green_magic_staff")
		{
			SetStats(L"綠色法杖", 3, 40, 1, 50, TypeMagic);
		}
		// ---------- 4 級 ----------
		else if (name == "duel_sword")
		{
			SetStats(L"決鬥劍", 4, 10, 0, 26, TypeMelee);
		}
		else if (name == "knight_sword")
		{
			SetStats(L"騎士劍", 4, 12, 0, 30, TypeMelee);
		}
		else if (name == "saw_sword")
		{
			SetStats(L"鋸齒劍", 4, 14, 0, 34, TypeMelee);
		}
		else if (name == "waraxe")
		{
			SetStats(L"戰斧", 4, 18, 0, 40, TypeMelee);
		}
		else if (name == "double_axe")
		{
			SetStats(L"雙刃斧", 4, 22, 0, 46, TypeMelee);
		}
		// ---------- 5 級 ----------
		else if (name == "golden_sword")
		{
			SetStats(L"黃金劍", 5, 16, 0, 28, TypeMelee);
		}
		else if (name == "lavish_sword")
		{
			SetStats(L"華麗之劍", 5, 18, 0, 30, TypeMelee);
		}
		else if (name == "anime_sword")
		{
			SetStats(L"大劍", 5, 20, 0, 32, TypeMelee);
		}
		else if (name == "big_hammer")
		{
			SetStats(L"巨鎚", 5, 30, 0, 44, TypeMelee);
		}
		else if (name == "red_magic_staff")
		{
			SetStats(L"紅色法杖", 5, 90, 1, 56, TypeMagic);
		}
		else
		{
			throw gcnew ArgumentException(L"沒有這把武器：" + name);
		}
	}
	};
}
