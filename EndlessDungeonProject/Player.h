#pragma once
// =============================================================================
/**
@file Player.h
@brief 玩家

@verbatim
Position 是玩家在「世界」裡的位置（像素）。玩家永遠畫在視窗中心。
所有東西都用同一個 offset 畫：螢幕座標 = 世界座標 + offset
    offset = 視窗中心 - 玩家 Position（GameForm_Paint 算好傳進來）

技能（見 Skill.h）：每升一級 PendingSkillChoices +1，GameForm 看到就暫停、顯示 3 個技能讓玩家選
  （RollSkillChoices 抽 3 個、LearnSkill 學會選的那個）。
  主動技能放在 ActiveSkills，右鍵施放（UseSkill）、滾輪切換（SwitchSkill）；被動強化學了馬上生效。
@endverbatim
*/
// =============================================================================
#include "Room.h"      // 移動時要問玩家所在的房間「這裡能不能站」
#include "Vector2d.h"  // 位置、移動量
#include "PlayerData.h" // 存檔：進入遊戲時從 player.dat 讀基礎屬性
#include "PlayerUpdateData.h" // Update 收到的「這次要怎麼變」（HP / SP / 經驗值變化量）
#include "Weapon.h"     // 武器（攻擊、攻擊動畫、子彈）
#include "Skill.h"      // 技能（升級時選）
#include "CollisionBox.h" // 碰撞箱（身體，被怪物子彈打、被 Boss 撞）

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// @brief 玩家
	///
	/// 詳細說明見檔案 Player.h
	public ref class Player
	{
	// ==================== public 變數 ====================
	public:
		Vector2d^ Position;  ///< 世界座標（像素）
		float MoveSpeed;         ///< 移動速度：每次 Tick 移動幾像素

		int MaxHp;           ///< 血量上限
		int Hp;              ///< 目前血量
		int MaxSp;           ///< 魔力上限
		int Sp;              ///< 目前魔力
		int BaseAttack;      ///< 基礎攻擊力（實際攻擊力 = 基礎攻擊力 + 武器攻擊力，武器之後再做）
		int CritRate;        ///< 爆擊率（％）
		int ExpRate;         ///< 經驗值加成倍率（％）

		int Level;           ///< 等級（這一場遊戲裡的等級，從 0 開始）
		int Exp;             ///< 目前經驗值（升到下一級需要 ExpToNextLevel()）

		List<Weapon^>^ Weapons;           ///< 背包：擁有的所有武器
		array<Weapon^>^ EquippedWeapons;  ///< 帶在身上的兩把武器（背包裡選的；沒選就是 nullptr），按 Tab 切換
		int CurrentSlot;                  ///< 現在拿的是 EquippedWeapons 的第幾把（0 或 1）
		float AimAngle;                   ///< 手指向滑鼠的角度（度）：武器一直朝這個方向（AimAt 每次 Tick 更新）

		List<Skill^>^ ActiveSkills;       ///< 學會的主動技能（右鍵施放、滾輪切換）
		List<Skill^>^ PassiveSkills;      ///< 學過的被動強化（狀態列顯示用；效果在學的時候就加上去了）
		int CurrentSkillIndex;            ///< 現在選的是 ActiveSkills 的第幾個（還沒有主動技能時是 0，不會用到）
		int PendingSkillChoices;          ///< 還有幾次升級沒選技能（GameForm 看到大於 0 就跳出選單）
		int ExtraBullets;                 ///< 多重射擊：遠程 / 法術每次多射幾顆子彈
		CollisionBox^ Box;                ///< 碰撞箱：身體的範圍（被怪物子彈打、被 Boss 撞）

	// ==================== private 變數 ====================
	private:
		bool _facingLeft;     ///< 是否面向左
		Random^ _random;      ///< 爆擊判定用
		bool _isMoving;         ///< 這次 Tick 有沒有在移動
		int _animFrame;           ///< 目前第幾張（0~3）
		int _animTicks;      ///< 距離上次換圖過了幾次 Tick
		int _invincibleTicks;       ///< 受傷後的無敵時間（還剩幾次 Tick），> 0 時不會再扣血，角色會閃爍
		Bitmap^ _idleRight;           ///< 靜止、面向右（只有一張）
		Bitmap^ _idleLeft;           ///< 靜止、面向左
		array<Bitmap^>^ _runRight;    ///< 跑步、面向右
		array<Bitmap^>^ _runLeft;    ///< 跑步、面向左

	// ==================== 建構子 ====================
	public: Player()
	{
		Position = gcnew Vector2d(0, 0);

		// 從 player.dat 讀基礎屬性（沒有存檔就用預設值）
		PlayerData^ saveData = gcnew PlayerData();
		saveData->Load();
		MoveSpeed = (float)saveData->MoveSpeed;
		MaxHp = saveData->MaxHp;
		Hp = MaxHp;             // 開場滿血
		MaxSp = saveData->MaxSp;
		Sp = MaxSp;             // 開場滿魔力
		BaseAttack = saveData->BaseAttack;
		CritRate = saveData->CritRate;
		ExpRate = saveData->ExpRate;

		Level = 0;
		Exp = 0;

		_facingLeft = false;
		_isMoving = false;
		_animFrame = 0;
		_animTicks = 0;
		_invincibleTicks = 0;

		// 載入圖片：靜止 1 張、跑步動畫 4 張，每張 16×28 像素
		// 素材只有「面向右」的版本，面向左的版本在這裡先水平翻轉做好
		// 相對路徑：從 VS 按 F5 執行時，工作目錄是專案資料夾
		_idleRight = gcnew Bitmap("Assets\\sprites\\knight_m_idle_anim_f0.png");
		_idleLeft = safe_cast<Bitmap^>(_idleRight->Clone());                 // 複製一份
		_idleLeft->RotateFlip(RotateFlipType::RotateNoneFlipX);         // 再水平翻轉

		_runRight = gcnew array<Bitmap^>(4);
		_runLeft = gcnew array<Bitmap^>(4);
		for (int frameIndex = 0; frameIndex < 4; frameIndex++)
		{
			_runRight[frameIndex] = gcnew Bitmap("Assets\\sprites\\knight_m_run_anim_f" + frameIndex + ".png");
			_runLeft[frameIndex] = safe_cast<Bitmap^>(_runRight[frameIndex]->Clone());
			_runLeft[frameIndex]->RotateFlip(RotateFlipType::RotateNoneFlipX);
		}

		_random = gcnew Random();

		// 武器：一開始只有一把生鏽的劍，其他武器要從寶箱開
		Weapons = gcnew List<Weapon^>();
		Weapons->Add(gcnew Weapon("rusty_sword"));
		EquippedWeapons = gcnew array<Weapon^>(2);
		EquippedWeapons[0] = Weapons[0];   // 生鏽的劍
		EquippedWeapons[1] = nullptr;      // 第二格空著，撿到武器時自動放進來
		CurrentSlot = 0;
		AimAngle = 0;

		ActiveSkills = gcnew List<Skill^>();
		PassiveSkills = gcnew List<Skill^>();
		CurrentSkillIndex = 0;
		PendingSkillChoices = 0;
		ExtraBullets = 0;

		// 身體的碰撞箱：比圖片 48×84 小一點，頭上的空白不算 → 從中心往左 12、往上 24，寬 24、高 60
		Box = gcnew CollisionBox(-12, -24, 24, 60);
	}

	// ==================== public 方法 ====================
	/// @brief 移動：依照按鍵移動（會檢查牆壁）、決定面向、切換動畫影格（每次 Tick 呼叫一次）
	///
	/// room = 玩家目前所在的房間（GameController::CurrentRoom），它會連四個鄰居一起檢查能不能站
	public: void Move(bool up, bool down, bool left, bool right, Room^ room)
	{
		// 這次 Tick 要移動多少（像素）
		Vector2d^ step = gcnew Vector2d(0, 0);
		if (up)
		{
			step->Y -= MoveSpeed;
		}
		if (down)
		{
			step->Y += MoveSpeed;
		}
		if (left)
		{
			step->X -= MoveSpeed;
		}
		if (right)
		{
			step->X += MoveSpeed;
		}
		// X、Y 分開試：斜著撞牆時，另一個方向還能沿著牆滑過去
		if (CanStandAt(room, gcnew Vector2d(Position->X + step->X, Position->Y)))
		{
			Position->X += step->X;
		}
		if (CanStandAt(room, gcnew Vector2d(Position->X, Position->Y + step->Y)))
		{
			Position->Y += step->Y;
		}

		// 面向不看移動方向，由 AimAt 依照滑鼠決定（滑鼠在左邊就面向左，倒退走也一樣）

		// 「有沒有在移動」改變時，影格從第 0 張重新開始
		bool isMovingNow = (step->X != 0 || step->Y != 0);
		if (isMovingNow != _isMoving)
		{
			_isMoving = isMovingNow;
			_animFrame = 0;
			_animTicks = 0;
		}

		// 每 6 次 Tick 換下一張（timer 15ms → 約 0.09 秒一張）
		_animTicks++;
		if (_animTicks >= 6)
		{
			_animTicks = 0;
			_animFrame = (_animFrame + 1) % 4;   // 0→1→2→3→0 循環
		}
	}

	/// @brief 更新：無敵時間倒數，再套用這次的變化量（每次 Tick、在 map->Update 之後呼叫）
	///
	/// data = GameController::Update 回傳的變化量（0 就沒有變化）
	public: void Update(PlayerUpdateData^ data)
	{
		if (_invincibleTicks > 0)
		{
			_invincibleTicks--;
		}

		// HP：負數是受傷（有無敵時間），正數是補血
		if (data->HpChange < 0)
		{
			Hurt(-data->HpChange);
		}
		if (data->HpChange > 0)
		{
			HealHp(data->HpChange);
		}

		ChangeSp(data->SpChange);
		GainExp(data->ExpChange);

		// 撿到的武器放進背包；身上有空的欄位就直接帶上
		for each (Weapon^ newWeapon in data->NewWeapons)
		{
			Weapons->Add(newWeapon);
			if (EquippedWeapons[0] == nullptr)
			{
				EquippedWeapons[0] = newWeapon;
			}
			else if (EquippedWeapons[1] == nullptr)
			{
				EquippedWeapons[1] = newWeapon;
			}
		}

		// 身上兩把武器的冷卻、攻擊動畫倒數（沒拿在手上的那把也會冷卻）
		for each (Weapon^ weapon in EquippedWeapons)
		{
			if (weapon != nullptr)
			{
				weapon->Update();
			}
		}

		// 技能的冷卻、持續時間（腐蝕軌跡要知道腳底在哪）
		RectangleF box = FootBox();
		Vector2d^ feet = gcnew Vector2d(box.X + box.Width / 2, box.Y + box.Height / 2);
		for each (Skill^ skill in ActiveSkills)
		{
			skill->Update(feet);
		}
	}

	/// @brief 現在選的主動技能（還沒學任何主動技能時是 nullptr）
	public: Skill^ CurrentSkill()
	{
		if (ActiveSkills->Count == 0)
		{
			return nullptr;
		}
		return ActiveSkills[CurrentSkillIndex];
	}

	/// @brief 切換主動技能（滾輪）：step = 1 下一個、-1 上一個，頭尾相接
	public: void SwitchSkill(int step)
	{
		if (ActiveSkills->Count == 0)
		{
			return;
		}
		CurrentSkillIndex = (CurrentSkillIndex + step + ActiveSkills->Count) % ActiveSkills->Count;
	}

	/// @brief 施放現在選的主動技能（右鍵）：冷卻好了、SP 夠才會施放，施放成功就扣 SP、開始冷卻
	///
	/// mouseWorld = 滑鼠的世界座標（土牆術往這個方向放）
	public: void UseSkill(Vector2d^ mouseWorld)
	{
		Skill^ skill = CurrentSkill();
		if (skill == nullptr || !skill->IsReady())
		{
			return;
		}
		int cost = skill->SpCostNow();
		if (Sp < cost)
		{
			return;
		}
		if (skill->Use(Position, mouseWorld))   // 影子術會直接改 Position（瞬移）
		{
			ChangeSp(-cost);
			skill->RemainingCooldown = skill->CooldownTicks;
		}
	}

	/// @brief 升級時抽 3 個技能讓玩家選：已經學過的主動技能不會再出現，被動強化可以重複出現
	public: array<Skill^>^ RollSkillChoices()
	{
		List<String^>^ candidates = gcnew List<String^>();
		for each (String^ name in Skill::AllNames())
		{
			if (!HasActiveSkill(name))
			{
				candidates->Add(name);
			}
		}
		int choiceCount = Math::Min(3, candidates->Count);
		array<Skill^>^ choices = gcnew array<Skill^>(choiceCount);
		for (int index = 0; index < choiceCount; index++)
		{
			int pick = _random->Next(candidates->Count);   // 抽一個，抽過的移掉，三個才不會重複
			choices[index] = Skill::Create(candidates[pick]);
			candidates->RemoveAt(pick);
		}
		return choices;
	}

	/// @brief 學會一個技能（升級選單選好之後呼叫）：主動技能放進 ActiveSkills，被動強化馬上加到身上
	public: void LearnSkill(Skill^ skill)
	{
		PendingSkillChoices--;
		if (skill->IsActive)
		{
			ActiveSkills->Add(skill);
			CurrentSkillIndex = ActiveSkills->Count - 1;   // 直接換成剛學會的
			return;
		}
		PassiveSkills->Add(skill);
		if (skill->Name == "attack_up")
		{
			BaseAttack += 1;
		}
		if (skill->Name == "multi_shot")
		{
			ExtraBullets += 1;
		}
		if (skill->Name == "max_hp_up")
		{
			MaxHp += 2;
			HealHp(2);
		}
		if (skill->Name == "max_sp_up")
		{
			MaxSp += 10;
			ChangeSp(10);
		}
	}

	/// @brief 展示模式（主選單右下角「展示」按鈕）：所有武器、所有技能、HP / SP 99999、不會升級
	///
	/// 只有 GameController 的展示建構子會呼叫，一般遊戲不會用到
	public: void SetupDemo()
	{
		// 武器：第 1~5 級的武器全部放進背包，身上帶第 5 級的黃金劍和紅色法杖
		Weapons->Clear();
		for (int tier = 1; tier <= 5; tier++)
		{
			for each (String^ name in Weapon::NamesOfTier(tier))
			{
				Weapons->Add(gcnew Weapon(name));
			}
		}
		for each (Weapon^ weapon in Weapons)
		{
			if (weapon->Name == "golden_sword")
			{
				EquippedWeapons[0] = weapon;
			}
			if (weapon->Name == "red_magic_staff")
			{
				EquippedWeapons[1] = weapon;
			}
		}
		CurrentSlot = 0;

		// 技能：每個技能都學一次（LearnSkill 會把 PendingSkillChoices 減 1，所以先加 1 再學）
		for each (String^ name in Skill::AllNames())
		{
			PendingSkillChoices++;
			LearnSkill(Skill::Create(name));
		}

		// HP / SP：學完技能之後再設定，才不會被「上限 +2 / +10」的被動改掉
		MaxHp = 99999;
		Hp = MaxHp;
		MaxSp = 99999;
		Sp = MaxSp;

		// 經驗值加成 0%：打怪得到的經驗值永遠是 0 → 不會升級、不會跳出選技能的選單
		ExpRate = 0;
	}

	/// @brief 怪物的子彈飛到 point 時，有沒有被任何技能擋住（土牆術）
	public: bool SkillBlocksBullet(Vector2d^ point)
	{
		for each (Skill^ skill in ActiveSkills)
		{
			if (skill->BlocksBullet(point))
			{
				return true;
			}
		}
		return false;
	}

	/// @brief 碰撞箱 hitBox 的怪物這次 Tick 要被技能扣多少血（腐蝕軌跡）
	public: int SkillDamageTo(RectangleF hitBox)
	{
		int damage = 0;
		for each (Skill^ skill in ActiveSkills)
		{
			damage += skill->DamageTo(hitBox);
		}
		return damage;
	}

	/// @brief 畫出技能在地圖上的東西（土牆、分身、軌跡）：GameController 在畫怪物之前呼叫，所以在怪物和玩家下面
	public: void DrawSkills(Graphics^ graphics, Vector2d^ offset)
	{
		for each (Skill^ skill in ActiveSkills)
		{
			skill->Draw(graphics, offset);
		}
	}

	/// @brief 瞄準滑鼠（每次 Tick 呼叫）：面向滑鼠那一邊，武器指向滑鼠
	///
	/// mouseWorld = 滑鼠的世界座標
	public: void AimAt(Vector2d^ mouseWorld)
	{
		// 先決定面向（手的位置跟著面向換邊），再算手到滑鼠的角度
		if (mouseWorld->X < Position->X)
		{
			_facingLeft = true;
		}
		if (mouseWorld->X > Position->X)
		{
			_facingLeft = false;
		}

		Vector2d^ toMouse = mouseWorld - HandPosition();
		if (toMouse->Length() > 0)   // 滑鼠剛好在手上就沒有方向，保持上一次的角度
		{
			AimAngle = (float)(Math::Atan2(toMouse->Y, toMouse->X) * 180 / Math::PI);
		}
	}

	/// @brief 現在拿在手上的武器（可能是 nullptr：背包裡一把都沒選）
	public: Weapon^ CurrentWeapon()
	{
		return EquippedWeapons[CurrentSlot];
	}

	/// @brief 切換武器（Tab 鍵）：換成另一個欄位的武器；另一個欄位是空的就不換
	public: void SwitchWeapon()
	{
		int otherSlot = 1 - CurrentSlot;   // 0 → 1、1 → 0
		if (EquippedWeapons[otherSlot] != nullptr)
		{
			CurrentSlot = otherSlot;
		}
	}

	/// @brief 背包選好要帶的兩把武器（可以是 nullptr）：有武器的放前面，從第一把開始拿
	public: void EquipWeapons(Weapon^ first, Weapon^ second)
	{
		if (first == nullptr)
		{
			first = second;
			second = nullptr;
		}
		EquippedWeapons[0] = first;
		EquippedWeapons[1] = second;
		CurrentSlot = 0;
	}

	/// @brief 面向的方向（長度 1 的向量）：右 (1, 0)、左 (-1, 0)
	public: Vector2d^ FacingDirection()
	{
		if (_facingLeft)
		{
			return gcnew Vector2d(-1, 0);
		}
		return gcnew Vector2d(1, 0);
	}

	/// @brief 手的世界座標（拿武器、子彈出發的位置）：身體中心往面向那一邊 9 像素、往下 12 像素
	public: Vector2d^ HandPosition()
	{
		float handX = Position->X + 9;
		if (_facingLeft)
		{
			handX = Position->X - 9;
		}
		return gcnew Vector2d(handX, Position->Y + 12);
	}

	/// @brief 攻擊（K 鍵按著時每次 Tick 都會呼叫）：
	///
	/// 沒有武器、還在冷卻、SP 不夠 → 不攻擊，回傳 false  
	/// 可以攻擊 → 轉身面向攻擊方向、扣 SP、開始攻擊動畫，回傳 true  
	/// （打到誰、射出子彈由 GameController 處理，因為只有它知道怪物在哪）  
	/// direction = 攻擊方向（長度 1 的向量，GameController 決定）
	public: bool TryAttack(Vector2d^ direction)
	{
		Weapon^ weapon = CurrentWeapon();
		if (weapon == nullptr || !weapon->IsReady())
		{
			return false;
		}
		if (Sp < weapon->SpCost)   // 魔力不夠
		{
			return false;
		}

		ChangeSp(-weapon->SpCost);
		float angle = (float)(Math::Atan2(direction->Y, direction->X) * 180 / Math::PI);   // 方向向量 → 角度（度）
		weapon->StartAttack(angle);
		return true;
	}

	/// @brief 這次攻擊的傷害 = 武器攻擊力 + 基礎攻擊力；有 CritRate％ 的機率爆擊（傷害 ×2）
	public: int CalculateDamage(Weapon^ weapon)
	{
		int damage = weapon->Attack + BaseAttack;
		if (_random->Next(100) < CritRate)
		{
			damage = damage * 2;
		}
		return damage;
	}

	/// @brief 身體中心（世界座標）：怪物瞄準這裡（碰撞箱 Box 的中心）
	public: Vector2d^ BodyCenter()
	{
		return gcnew Vector2d(Position->X, Position->Y + 6);
	}

	/// @brief 升到下一級需要的經驗值：Lv.0 → 10、Lv.1 → 20、Lv.2 → 30……
	///
	/// （用 Level + 1 而不是 Level：Lv.0 時如果需要 0 經驗值，GainExp 的 while 會一直升級停不下來）
	public: int ExpToNextLevel()
	{
		return (Level + 1) * 10;
	}

	/// @brief 玩家現在的腳底範圍（世界座標）：腳底一小塊，撞牆、踩地刺、找玩家在哪個房間都用它
	///
	/// （和牆有關，所以不用碰撞箱 Box）
	public: RectangleF FootBox()
	{
		return FootBoxAt(Position);
	}

	/// @brief 死了沒（HP 歸零）
	public: bool IsDead()
	{
		return Hp <= 0;
	}

	/// @brief 受到傷害：無敵時間內不會再扣；扣完給約 1 秒無敵（60 Tick），不然站在地刺上每個 Tick 都會扣
	public: void Hurt(int damage)
	{
		if (damage <= 0)   // 這次沒有受傷
		{
			return;
		}
		if (_invincibleTicks > 0)
		{
			return;
		}
		Hp -= damage;
		if (Hp < 0)
		{
			Hp = 0;   // 死亡還沒做，先停在 0
		}
		_invincibleTicks = 60;
	}

	/// @brief 補血：不會超過上限
	public: void HealHp(int amount)
	{
		Hp += amount;
		if (Hp > MaxHp)
		{
			Hp = MaxHp;
		}
	}

	/// @brief 魔力變化：正數是補魔力、負數是消耗；結果保持在 0 ~ MaxSp
	public: void ChangeSp(int amount)
	{
		Sp += amount;
		if (Sp > MaxSp)
		{
			Sp = MaxSp;
		}
		if (Sp < 0)
		{
			Sp = 0;
		}
	}

	/// @brief 得到經驗值：先乘上經驗值加成（ExpRate ％），滿了就升級（可能一次升好幾級）
	public: void GainExp(int amount)
	{
		if (amount <= 0)
		{
			return;
		}
		Exp += amount * ExpRate / 100;
		while (Exp >= ExpToNextLevel())
		{
			Exp -= ExpToNextLevel();
			Level++;
			PendingSkillChoices++;   // 每升一級可以選一個技能
		}
	}

	/// @brief 繪圖：offset = 世界座標 → 螢幕座標的位移向量（GameForm_Paint 算好傳進來）
	///
	/// 圖片的中心對準玩家的螢幕位置（因為 offset 是以玩家為準算的，所以剛好是視窗中心）
	public: void Draw(Graphics^ graphics, Vector2d^ offset)
	{
		// 無敵時間內閃爍：每 5 Tick 切換一次「畫 / 不畫」
		if (_invincibleTicks > 0 && (_invincibleTicks / 5) % 2 == 1)
		{
			return;
		}

		Vector2d^ screenPosition = Position + offset;   // 玩家的螢幕座標 = 世界座標 + offset

		// 依照「有沒有移動」和「面向」選圖片
		Bitmap^ image;
		if (_isMoving)
		{
			image = _facingLeft ? _runLeft[_animFrame] : _runRight[_animFrame];
		}
		else
		{
			image = _facingLeft ? _idleLeft : _idleRight;   // 靜止：固定一張
		}

		const int scale = 3;                 // 放大 3 倍：16×28 → 48×84
		int drawWidth = image->Width * scale;
		int drawHeight = image->Height * scale;

		// 像素風圖片放大時不要模糊：用「最近鄰」取樣，並對齊像素格
		graphics->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
		graphics->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
		graphics->DrawImage(image, (int)screenPosition->X - drawWidth / 2, (int)screenPosition->Y - drawHeight / 2, drawWidth, drawHeight);

		// 手上的武器（畫在角色前面）
		Weapon^ weapon = CurrentWeapon();
		if (weapon != nullptr)
		{
			Vector2d^ handScreen = HandPosition() + offset;
			weapon->Draw(graphics, handScreen->X, handScreen->Y, AimAngle);
		}
	}

	// ==================== private 方法 ====================
	/// @brief 學過這個主動技能沒（RollSkillChoices 用：學過的不要再抽到）
	private: bool HasActiveSkill(String^ name)
	{
		for each (Skill^ skill in ActiveSkills)
		{
			if (skill->Name == name)
			{
				return true;
			}
		}
		return false;
	}

	/// @brief 玩家站在 position 時的腳底範圍（世界座標）
	///
	/// 圖片 48×84 以 position 為中心，腳在最下面 → 取腳底一小塊：寬 30、高 18
	private: RectangleF FootBoxAt(Vector2d^ position)
	{
		return RectangleF(position->X - 15, position->Y + 24, 30, 18);
	}

	/// @brief 玩家站在 position 時，腳底範圍的四個角是不是都在地板上
	///
	/// （箱子比一格 48 小，所以檢查四個角就夠了；右邊和下邊要 -1，才是箱子裡面最後一個像素）
	private: bool CanStandAt(Room^ room, Vector2d^ position)
	{
		RectangleF box = FootBoxAt(position);
		float left = box.Left;
		float right = box.Right - 1;
		float top = box.Top;
		float bottom = box.Bottom - 1;
		return room->IsWalkableAt(gcnew Vector2d(left, top))
			&& room->IsWalkableAt(gcnew Vector2d(right, top))
			&& room->IsWalkableAt(gcnew Vector2d(left, bottom))
			&& room->IsWalkableAt(gcnew Vector2d(right, bottom));
	}
	};
}
