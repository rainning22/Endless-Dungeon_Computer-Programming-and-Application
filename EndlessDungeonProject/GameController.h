#pragma once
#include "Room.h"
#include "Player.h"
#include "Monster.h"       // 怪物（MonsterA ~ O）
#include "Boss.h"          // Boss（每間 Boss 房一隻）
#include "EnemyBullet.h"   // 怪物射出的子彈
#include "Vector2d.h"
// =============================================================================
/**
@file GameController.h
@brief 遊戲控制器

@verbatim
管理整場遊戲：玩家（MainPlayer）、地圖（Rooms）、怪物（Monsters）、子彈。
GameForm 只要每次 Tick 呼叫 Update(按鍵)、重畫時呼叫 Draw，其他都在這裡處理。

地圖 = 一堆房間（Rooms），全部用「格子座標」記錄。
每個房間（起始房間除外）另外記一條 EntryRoad：從上一個房間通到它的通道。

通道：寬 5 格（兩側各 1 格牆 + 中間 3 格地板），接在房間牆的正中間。
      通道的矩形會從 A 房間的牆一路蓋到 B 房間的牆（兩端各多 1 格），
      畫地板時這兩格會蓋掉房間的牆，門就打開了。

區域等級：新房間沿用上一個房間的等級；從 Boss 房再往外開出去的房間等級 +1。

無盡生成：玩家走進某個房間時，才幫這個房間和它的鄰居「產生周圍的房間」（決定往外開哪些通道、
          放新房間），所以地圖永遠比玩家多準備一層。

方向一律用數字：0 上、1 右、2 下、3 左

分工：GameController 管「整場遊戲」的事 ── 玩家、產生和連接房間、找玩家在哪個房間、
      把資料在玩家和房間之間傳來傳去、結算。
      「單一房間自己的事」（類型、障礙牆、地刺、寶箱、地板範圍、圖片、畫圖）寫在 Room 裡。
      「玩家自己的事」（移動、碰撞、受傷、補血、升級、畫圖）寫在 Player 裡。

怪物：新房間加進地圖時就放好怪物（第 1~5 區、一般 / 障礙 / 陷阱房），每區三種（見 Monster.h）。
  加載判斷：在畫面內的怪物才會更新（走動、攻擊）、才會畫出來，不管在哪個房間；
            畫面外的怪物就停在原地，等玩家走近、出現在畫面上才開始動。
  互相攻擊：玩家的子彈 / 近戰揮砍打到怪物 → 怪物扣血；怪物的子彈打到玩家 → 玩家扣 1 HP。
            近戰揮砍的整段動畫期間，刀揮到的範圍內的怪物子彈會被打掉。
  封門：房間還有怪物時，往後的通道封住（Room::MonsterCount、IsSealed），進來的路不封。
  數量：第 1、2 區 2~4 隻、第 3、4 區 3~5 隻、第 5 區以後 3~6 隻。
  第 6 區以後沿用第 5 區的怪物，數值加強（Monster::Strengthen）。
  打死怪物：得到經驗值（(等級 + ExtraLevel) × 3），30% 機率回 2 SP。

Boss（見 Boss.h）：Boss 房加進地圖時，在正中間放一隻 Boss，也放在 Monsters 裡（打怪、子彈、畫圖都共用），
  但不算在房間的 MonsterCount 裡 → 完全不會封門。衝撞中碰到玩家扣 1 HP；
  打倒後得到經驗值 20 × 區域等級、回 10 SP，房間正中間出現寶箱（武器等級 = 區域等級 + 1，最多 5）。
  畫面下方顯示 Boss 的血條。

技能（見 Skill.h）：右鍵施放現在選的主動技能；土牆擋怪物子彈、腐蝕軌跡扣怪物血都透過 Player 問技能。
  多重射擊：遠程 / 法術武器一次射出 1 + ExtraBullets 顆子彈，以攻擊方向為中心每顆隔 10 度。

小地圖（DrawMinimap）：來過的房間（Room::Visited，含通往它的通道）才畫出來，以玩家為中心。

碰撞（見 CollisionBox.h）：玩家、怪物、子彈各有一個碰撞箱 Box，
  「有沒有碰到」一律用 a->Box->Overlaps(a->Position, b->Box, b->Position)。牆壁不用碰撞箱。

玩家和房間之間用 PlayerUpdateData 傳資料：每個房間的 Update 回傳「玩家這次要怎麼變」，
加總之後交給 MainPlayer->Update。Player 只認識 Room，不認識 GameController，所以不會互相引用。
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// @brief 遊戲控制器
	///
	/// 詳細說明見檔案 GameController.h
	public ref class GameController
	{
	// ==================== public 變數 ====================
	public:
		static const int DefaultRoadLength = 10;   ///< 通道預設長度（兩個房間的牆之間隔幾格）
		static const int BossRoomInterval = 10;    ///< 每第 10 個房間是 Boss 房
		static const int BossRoomSize = 21;        ///< Boss 房大小（含牆）

		Player^ MainPlayer;    ///< 玩家（叫 MainPlayer 是為了不和類別名稱 Player 撞名）
		List<Room^>^ Rooms;    ///< 所有房間
		Room^ CurrentRoom;     ///< 玩家目前所在的房間（通道算在它通往的那個房間裡）
		List<Bullet^>^ Bullets;   ///< 飛行中的子彈（遠程武器、法杖射出的）
		List<Monster^>^ Monsters;               ///< 所有活著的怪物（每隻記得自己在哪個房間）
		List<StandardBullet^>^ EnemyBullets;    ///< 怪物射出的子彈（三種子彈放在同一個列表）
		int MonstersKilled;                     ///< 這場打倒幾隻怪物（結算畫面顯示）
		int HighestZoneLevel;                   ///< 這場到過的最高區域等級（結算畫面顯示）

	// ==================== private 變數 ====================
	private:
		Random^ _random;   ///< 整個地圖共用一個亂數產生器

	// ==================== 建構子 ====================
	public: GameController()
	{
		_random = gcnew Random();
		MainPlayer = gcnew Player();   // 從 player.dat 讀基礎屬性，出生在世界座標 (0,0)
		Bullets = gcnew List<Bullet^>();
		Monsters = gcnew List<Monster^>();
		EnemyBullets = gcnew List<StandardBullet^>();
		MonstersKilled = 0;
		HighestZoneLevel = 1;
		Rooms = gcnew List<Room^>();

		// 起始房間 11×11，左上角 (-5,-5) → 中心剛好是格子 (0,0)
		// 玩家出生在世界座標 (0,0)，就會站在房間中間
		Room^ startRoom = gcnew Room(11, 11);
		startRoom->Left = -5;
		startRoom->Top = -5;
		Rooms->Add(startRoom);
		CurrentRoom = startRoom;
	}

	// ==================== public 方法 ====================
	/// @brief 世界座標 worldPosition 這一點能不能站（玩家碰撞用）
	public: bool IsWalkableAt(Vector2d^ worldPosition)
	{
		int tileX = Room::WorldToTile(worldPosition->X);
		int tileY = Room::WorldToTile(worldPosition->Y);
		for each (Room^ room in Rooms)
		{
			if (room->IsWalkableTile(tileX, tileY))   // 任何一個房間（或它的通道）說可以站就可以站
			{
				return true;
			}
		}
		return false;
	}

	/// @brief 每次 Tick 呼叫（GameForm 的 timer1_Tick）：
	///
	/// 玩家移動 → 每個房間更新（找玩家在哪個房間、地刺、寶箱）→ 玩家攻擊  
	/// → 玩家的子彈飛、打怪物 → 怪物更新（只有畫面內的）→ 怪物的子彈飛、打玩家  
	/// → 移除死掉的怪物 → 產生周圍的房間 → 玩家套用變化量  
	/// up / down / left / right = W S A D 有沒有按著、attack = 滑鼠左鍵有沒有按著  
	/// useSkill = 這次 Tick 有沒有按滑鼠右鍵（施放技能，按一下只算一次）  
	/// mouseWorld = 滑鼠指到的世界座標（攻擊方向：從玩家的手往滑鼠）  
	/// screenWidth / screenHeight = 視窗大小（判斷怪物在不在畫面內）
	public: void Update(bool up, bool down, bool left, bool right, bool attack, bool useSkill, Vector2d^ mouseWorld, int screenWidth, int screenHeight)
	{
		// 移動（會檢查牆壁）：玩家所在的房間會連四個鄰居一起檢查能不能站
		MainPlayer->Move(up, down, left, right, CurrentRoom);
		MainPlayer->AimAt(mouseWorld);   // 面向、武器方向跟著滑鼠

		// 碰撞箱的中心 = 腳底位置（踩地刺、踩寶箱、找玩家在哪個房間都用這一點）
		RectangleF playerBox = MainPlayer->FootBox();
		Vector2d^ playerFeet = gcnew Vector2d(playerBox.X + playerBox.Width / 2, playerBox.Y + playerBox.Height / 2);

		// 每個房間自己判斷玩家在不在裡面（地板或通往它的通道），順便更新動畫、地刺、寶箱
		// 每個房間的結果都加進 playerChange（玩家不在的房間回傳的是 0，加了也沒差）
		PlayerUpdateData^ playerChange = gcnew PlayerUpdateData();
		for each (Room^ room in Rooms)
		{
			playerChange += room->Update(playerFeet);
			if (room->IsPlayerInside)
			{
				CurrentRoom = room;
				room->Visited = true;   // 來過了 → 小地圖會畫出來
			}
		}
		HighestZoneLevel = Math::Max(HighestZoneLevel, CurrentRoom->ZoneLevel);

		// 攻擊：冷卻好了才會真的攻擊；近戰馬上判斷砍到誰，遠程 / 法杖射出子彈
		if (attack && MainPlayer->TryAttack(FindAttackDirection(mouseWorld)))
		{
			Weapon^ weapon = MainPlayer->CurrentWeapon();
			if (weapon->WeaponType == Weapon::TypeMelee)
			{
				HitMonstersWithMelee(weapon);
			}
			else
			{
				// 多重射擊：一共射 bulletCount 顆，以攻擊方向為中心、每顆隔 10 度（例如 3 顆 → -10、0、10 度）
				int bulletCount = 1 + MainPlayer->ExtraBullets;
				for (int index = 0; index < bulletCount; index++)
				{
					float angle = weapon->AttackAngle + (index - (bulletCount - 1) / 2.0f) * 10.0f;
					Bullet^ newBullet = weapon->CreateBullet(MainPlayer->HandPosition(), angle);
					newBullet->Attack = MainPlayer->CalculateDamage(weapon);   // 傷害在射出時就決定（含爆擊）
					Bullets->Add(newBullet);
				}
			}
		}
		if (useSkill)
		{
			MainPlayer->UseSkill(mouseWorld);   // 冷卻、SP 不夠就不會施放
		}
		UpdateBullets();

		// 怪物：加載判斷 ── 只有在畫面內的怪物會動、會攻擊（用和畫圖一樣的 offset 判斷）
		Vector2d^ playerTarget = MainPlayer->BodyCenter();
		Vector2d^ offset = ScreenOffset(screenWidth, screenHeight);
		Rectangle screenRect = Rectangle(0, 0, screenWidth, screenHeight);
		for each (Monster^ monster in Monsters)
		{
			if (IsOnScreen(monster, offset, screenRect))
			{
				monster->Update(playerTarget, EnemyBullets);
			}

			// 技能傷害（腐蝕軌跡）
			int skillDamage = MainPlayer->SkillDamageTo(monster->Box->WorldRect(monster->Position));
			if (skillDamage > 0)
			{
				monster->TakeDamage(skillDamage);
			}

			// Boss 衝撞中碰到玩家：扣 1 HP（dynamic_cast：不是 Boss 會得到 nullptr）
			Boss^ boss = dynamic_cast<Boss^>(monster);
			if (boss != nullptr && boss->IsCharging() && boss->Box->Overlaps(boss->Position, MainPlayer->Box, MainPlayer->Position))
			{
				playerChange += gcnew PlayerUpdateData(-1, 0, 0);
			}
		}
		DestroyEnemyBulletsWithMelee();   // 先打掉刀揮到的子彈，剩下的才判斷有沒有打到玩家
		playerChange += UpdateEnemyBullets(playerTarget);
		playerChange += RemoveDeadMonsters();

		// 產生周圍的房間（會往 Rooms 加東西，不能放在 for each 裡面，所以放在後面）
		GenerateAroundRoom(CurrentRoom);

		// 玩家套用這次的 HP / SP / 經驗值變化
		MainPlayer->Update(playerChange);
	}

	/// @brief 畫整個遊戲畫面：房間 → 玩家（玩家永遠在視窗中心）
	///
	/// screenWidth / screenHeight = 視窗大小（不在畫面內的房間就不畫）
	public: void Draw(Graphics^ graphics, int screenWidth, int screenHeight)
	{
		// 世界座標 → 螢幕座標的位移量：螢幕座標 = 世界座標 + offset
		// 讓玩家剛好在視窗中心；所有東西都用同一組 offset 畫，才會對齊
		// （先轉成 int 再放進向量，offset 一定是整數像素，畫出來的圖塊之間才不會有縫）
		Vector2d^ offset = ScreenOffset(screenWidth, screenHeight);

		// 照 Rooms 的順序畫：上一個房間一定比新房間先加入，通道地板才會蓋在上一個房間的門上
		Rectangle screenRect = Rectangle(0, 0, screenWidth, screenHeight);
		for each (Room^ room in Rooms)
		{
			room->Draw(graphics, offset, screenRect);
		}
		MainPlayer->DrawSkills(graphics, offset);   // 土牆、分身、軌跡（在怪物和玩家下面）

		// 怪物：只畫在畫面內的（加載判斷）
		// 腳底比玩家高（Y 比較小）的怪物先畫、比玩家低的後畫 → 站在玩家前面的怪物會擋住玩家
		float playerFeetY = MainPlayer->FootBox().Bottom;
		for each (Monster^ monster in Monsters)
		{
			if (monster->Position->Y < playerFeetY && IsOnScreen(monster, offset, screenRect))
			{
				monster->Draw(graphics, offset);
			}
		}
		MainPlayer->Draw(graphics, offset);
		for each (Monster^ monster in Monsters)
		{
			if (monster->Position->Y >= playerFeetY && IsOnScreen(monster, offset, screenRect))
			{
				monster->Draw(graphics, offset);
			}
		}

		for each (Bullet^ bullet in Bullets)
		{
			bullet->Draw(graphics, offset);
		}
		for each (StandardBullet^ enemyBullet in EnemyBullets)
		{
			enemyBullet->Draw(graphics, offset);
		}

		// 畫面內有 Boss：畫面下方畫 Boss 的血條
		for each (Monster^ monster in Monsters)
		{
			Boss^ boss = dynamic_cast<Boss^>(monster);
			if (boss != nullptr && IsOnScreen(boss, offset, screenRect))
			{
				DrawBossBar(graphics, boss, screenWidth, screenHeight);
			}
		}
	}

	/// @brief 小地圖：畫在 (left, top) 大小 width × height 的框裡，以玩家為中心，1 格 = 3 像素
	///
	/// 只畫來過的房間（Room::Visited）：地板 + 通往它的通道（通道算在它通往的房間裡）  
	/// 顏色：一般房灰色、玩家所在的房間淺灰、Boss 房紅色、還沒打開的寶箱房金色，玩家是白點
	public: void DrawMinimap(Graphics^ graphics, int left, int top, int width, int height)
	{
		const int pixelsPerTile = 3;
		float centerX = left + width / 2.0f;
		float centerY = top + height / 2.0f;
		float playerTileX = MainPlayer->Position->X / Room::TileSize;   // 玩家在第幾格（有小數）
		float playerTileY = MainPlayer->Position->Y / Room::TileSize;

		SolidBrush^ backBrush = gcnew SolidBrush(Color::FromArgb(150, 0, 0, 0));
		graphics->FillRectangle(backBrush, left, top, width, height);
		delete backBrush;

		graphics->SetClip(Rectangle(left, top, width, height));   // 超出框的部分不畫
		SolidBrush^ roomBrush = gcnew SolidBrush(Color::Gray);
		for each (Room^ room in Rooms)
		{
			if (!room->Visited)
			{
				continue;   // 戰爭迷霧：沒來過的房間不畫
			}
			Color roomColor = Color::FromArgb(140, 140, 140);
			if (room == CurrentRoom)
			{
				roomColor = Color::FromArgb(220, 220, 220);
			}
			if (room->IsBoss)
			{
				roomColor = Color::FromArgb(200, 60, 60);
			}
			if (room->HasChest && !room->ChestOpened)
			{
				roomColor = Color::FromArgb(230, 190, 60);
			}
			roomBrush->Color = roomColor;

			// 格子座標 → 小地圖座標：以玩家為中心，每格 pixelsPerTile 像素
			Rectangle floor = room->FloorRect();
			graphics->FillRectangle(roomBrush, centerX + (floor.X - playerTileX) * pixelsPerTile, centerY + (floor.Y - playerTileY) * pixelsPerTile,
				(float)(floor.Width * pixelsPerTile), (float)(floor.Height * pixelsPerTile));
			if (room->HasEntryRoad)
			{
				roomBrush->Color = Color::FromArgb(140, 140, 140);
				Rectangle road = room->EntryRoadFloorRect();
				graphics->FillRectangle(roomBrush, centerX + (road.X - playerTileX) * pixelsPerTile, centerY + (road.Y - playerTileY) * pixelsPerTile,
					(float)(road.Width * pixelsPerTile), (float)(road.Height * pixelsPerTile));
			}
		}
		delete roomBrush;
		graphics->ResetClip();

		graphics->FillEllipse(Brushes::White, centerX - 3, centerY - 3, 6.0f, 6.0f);   // 玩家
		graphics->DrawRectangle(Pens::White, left, top, width, height);
	}

	/// @brief 世界座標 → 螢幕座標的位移量：螢幕座標 = 世界座標 + offset
	///
	/// 讓玩家剛好在視窗中心；所有東西都用同一組 offset 畫，才會對齊  
	/// （先轉成 int 再放進向量，offset 一定是整數像素，畫出來的圖塊之間才不會有縫）
	public: Vector2d^ ScreenOffset(int screenWidth, int screenHeight)
	{
		return gcnew Vector2d(
			(float)(screenWidth / 2 - (int)MainPlayer->Position->X),
			(float)(screenHeight / 2 - (int)MainPlayer->Position->Y));
	}

	/// @brief 螢幕座標 → 世界座標（滑鼠位置換算用）：世界座標 = 螢幕座標 - offset
	public: Vector2d^ ScreenToWorld(int screenX, int screenY, int screenWidth, int screenHeight)
	{
		return gcnew Vector2d((float)screenX, (float)screenY) - ScreenOffset(screenWidth, screenHeight);
	}

	/// @brief 結算：這場達到的等級超過「歷史最高等級」時，超過的部分變成升級點數，存回 player.dat
	///
	/// 所以累積拿到的點數 = 歷史最高等級，重複刷同一個等級不會多拿點數  
	/// 回傳這次拿到幾點
	public: int Settle()
	{
		PlayerData^ saveData = gcnew PlayerData();
		saveData->Load();

		int gainedPoints = 0;
		if (MainPlayer->Level > saveData->MaxLevelReached)
		{
			gainedPoints = MainPlayer->Level - saveData->MaxLevelReached;
			saveData->Points += gainedPoints;
			saveData->MaxLevelReached = MainPlayer->Level;
			saveData->Save();
		}
		return gainedPoints;
	}

	/// @brief 展示模式（主選單右下角「展示」按鈕，GameForm::StartDemoMode 呼叫）：
	///
	/// 玩家拿到所有武器、所有技能、HP / SP 99999（Player::SetupDemo）  
	/// 地圖固定 11 間、往右排成一直線：起始房 → Lv.1 房間 → Lv.1 Boss → Lv.2 房間 → …… → Lv.5 Boss  
	/// 每間都標成「周圍已經產生過」，GenerateAroundRoom 就不會再長出新房間
	public: void SetupDemo()
	{
		MainPlayer->SetupDemo();

		Room^ previousRoom = Rooms[0];   // 起始房間（建構子做好的）
		previousRoom->NeighborsGenerated = true;
		for (int index = 0; index < 10; index++)
		{
			Room^ newRoom;
			if (index % 2 == 1)   // 第 2、4、6、8、10 間是 Boss 房
			{
				newRoom = gcnew Room(BossRoomSize, BossRoomSize);
				newRoom->IsBoss = true;
			}
			else
			{
				newRoom = gcnew Room(13, 13);
			}
			PlaceRoomBeside(previousRoom, 1, newRoom, DefaultRoadLength);   // 1 = 往右
			ConnectDemoRoom(previousRoom, 1, newRoom);
			newRoom->NeighborsGenerated = true;
			previousRoom = newRoom;
		}
	}

	// ==================== private 方法 ====================
	/// @brief 攻擊方向（長度 1 的向量）：從玩家的手指向滑鼠
	///
	/// 滑鼠剛好在手上（距離 0，沒有方向）時，改用玩家面向的方向
	private: Vector2d^ FindAttackDirection(Vector2d^ mouseWorld)
	{
		Vector2d^ toMouse = mouseWorld - MainPlayer->HandPosition();
		if (toMouse->Length() == 0)
		{
			return MainPlayer->FacingDirection();
		}
		return toMouse->Normalized();
	}

	/// @brief 近戰揮砍的判定：target 這一點在不在刀揮得到的範圍內
	///
	/// 距離：手到 target 在 reach 以內  
	/// 角度：在攻擊方向左右 75 度以內（揮砍動畫是從 -70 度揮到 +70 度，判定範圍稍微大一點）  
	/// 攻擊方向（AttackAngle）是 360 度任意方向：從玩家的手指向滑鼠
	private: bool IsInMeleeRange(Weapon^ weapon, Vector2d^ hand, Vector2d^ target, float reach)
	{
		Vector2d^ toTarget = target - hand;
		if (toTarget->Length() > reach)
		{
			return false;
		}
		float targetAngle = (float)(Math::Atan2(toTarget->Y, toTarget->X) * 180 / Math::PI);
		float angleDifference = Math::Abs(targetAngle - weapon->AttackAngle);
		if (angleDifference > 180)
		{
			angleDifference = 360 - angleDifference;   // 例如 170 度和 -170 度其實只差 20 度
		}
		return angleDifference <= 75;
	}

	/// @brief 武器的揮砍距離 = 武器長度（圖片高度 × 放大倍數）+ 24（怪物半個身體寬、子彈的大小）
	private: float MeleeReach(Weapon^ weapon)
	{
		return (float)(weapon->Image->Height * Weapon::ImageScale + 24);
	}

	/// @brief 近戰揮砍打怪物（攻擊的那一刻判斷一次）：範圍內的怪物都會被砍到（不管在哪個房間）
	private: void HitMonstersWithMelee(Weapon^ weapon)
	{
		Vector2d^ hand = MainPlayer->HandPosition();
		float reach = MeleeReach(weapon);
		int damage = MainPlayer->CalculateDamage(weapon);
		for each (Monster^ monster in Monsters)
		{
			// 判定點是身體中心，身體比小怪（寬 30）寬的怪物（大怪、Boss）距離放寬半個多出來的寬度
			float monsterReach = reach + (monster->BodyWidth() - 30) / 2;
			if (IsInMeleeRange(weapon, hand, monster->BodyCenter(), monsterReach))
			{
				monster->TakeDamage(damage);
			}
		}
	}

	/// @brief 近戰揮砍打掉子彈：揮砍動畫的整段期間（AttackTicks > 0）每次 Tick 都判斷，範圍內的怪物子彈直接消失（只判斷攻擊那一刻的話，剛好晚一點飛進來的子彈會穿過刀）
	private: void DestroyEnemyBulletsWithMelee()
	{
		Weapon^ weapon = MainPlayer->CurrentWeapon();
		if (weapon == nullptr || weapon->WeaponType != Weapon::TypeMelee || weapon->AttackTicks <= 0)
		{
			return;
		}

		Vector2d^ hand = MainPlayer->HandPosition();
		float reach = MeleeReach(weapon);
		for (int index = EnemyBullets->Count - 1; index >= 0; index--)
		{
			if (IsInMeleeRange(weapon, hand, EnemyBullets[index]->Position, reach))
			{
				EnemyBullets->RemoveAt(index);
			}
		}
	}

	/// @brief 玩家的子彈往前飛：打到怪物就扣血、子彈消失；時間到的也移除
	///
	/// 從後面往前跑：RemoveAt 刪掉一顆之後，後面的子彈會往前補位，從後面刪才不會跳過
	private: void UpdateBullets()
	{
		for (int index = Bullets->Count - 1; index >= 0; index--)
		{
			Bullet^ bullet = Bullets[index];
			bullet->Update();

			bool hitMonster = false;
			for each (Monster^ monster in Monsters)
			{
				if (!monster->IsDead() && bullet->Box->Overlaps(bullet->Position, monster->Box, monster->Position))
				{
					monster->TakeDamage(bullet->Attack);
					hitMonster = true;
					break;   // 一顆子彈只打一隻
				}
			}

			if (hitMonster || bullet->IsExpired())
			{
				Bullets->RemoveAt(index);
			}
		}
	}

	/// @brief 怪物的子彈往前飛：打到玩家就扣 1 HP、子彈消失；時間到的也移除
	///
	/// playerTarget = 玩家身體中心（追蹤子彈要追這一點）  
	/// 回傳玩家這次要扣多少血（玩家有無敵時間，扣血交給 MainPlayer->Update 處理）
	private: PlayerUpdateData^ UpdateEnemyBullets(Vector2d^ playerTarget)
	{
		PlayerUpdateData^ result = gcnew PlayerUpdateData();
		for (int index = EnemyBullets->Count - 1; index >= 0; index--)
		{
			StandardBullet^ enemyBullet = EnemyBullets[index];
			enemyBullet->Update(playerTarget);   // virtual：會跑到直線 / 波浪 / 追蹤各自的 Update

			if (MainPlayer->SkillBlocksBullet(enemyBullet->Position))   // 被土牆擋住
			{
				EnemyBullets->RemoveAt(index);
			}
			else if (enemyBullet->Box->Overlaps(enemyBullet->Position, MainPlayer->Box, MainPlayer->Position))
			{
				result->HpChange = -1;   // 同一個 Tick 被好幾顆打到也只算 1 點
				EnemyBullets->RemoveAt(index);
			}
			else if (enemyBullet->IsExpired())
			{
				EnemyBullets->RemoveAt(index);
			}
		}
		return result;
	}

	/// @brief 移除血量歸零的怪物，回傳打死怪物的獎勵：
	///
	/// 一般怪物：經驗值（等級 × 3）、30％ 機率回 2 SP，房間的 MonsterCount - 1  
	/// Boss    ：經驗值 20 × 區域等級、回 10 SP，房間正中間出現寶箱（Boss 不算在 MonsterCount 裡）
	private: PlayerUpdateData^ RemoveDeadMonsters()
	{
		PlayerUpdateData^ reward = gcnew PlayerUpdateData();
		for (int index = Monsters->Count - 1; index >= 0; index--)
		{
			Monster^ monster = Monsters[index];
			if (!monster->IsDead())
			{
				continue;
			}
			Boss^ boss = dynamic_cast<Boss^>(monster);
			if (boss != nullptr)
			{
				reward->ExpChange += 20 * boss->ZoneLevel;
				reward->SpChange += 10;
				boss->HomeRoom->PlaceChest(_random, Math::Min(boss->ZoneLevel + 1, 5));
			}
			else
			{
				reward->ExpChange += (monster->Tier + monster->ExtraLevel) * 3;
				if (_random->Next(100) < 30)
				{
					reward->SpChange += 2;
				}
				monster->HomeRoom->MonsterCount--;   // 打光了（變成 0）往後的通道就打開
			}
			Monsters->RemoveAt(index);
			MonstersKilled++;
		}
		return reward;
	}

	/// @brief 怪物在不在畫面內（碰撞箱往外多抓 30 像素，圖片比碰撞箱大一點）：更新和畫圖的加載判斷都用它
	private: bool IsOnScreen(Monster^ monster, Vector2d^ offset, Rectangle screenRect)
	{
		RectangleF monsterRect = monster->Box->WorldRect(monster->Position);
		monsterRect.Offset(offset->X, offset->Y);   // 世界座標 → 螢幕座標
		monsterRect.Inflate(30.0f, 30.0f);
		return monsterRect.IntersectsWith(RectangleF((float)screenRect.X, (float)screenRect.Y, (float)screenRect.Width, (float)screenRect.Height));
	}

	/// @brief Boss 血條：畫面下方中間，寬 500
	private: void DrawBossBar(Graphics^ graphics, Boss^ boss, int screenWidth, int screenHeight)
	{
		int barWidth = 500;
		int barLeft = (screenWidth - barWidth) / 2;
		int barTop = screenHeight - 40;
		int filledWidth = barWidth * Math::Max(boss->Hp, 0) / boss->MaxHp;
		SolidBrush^ backBrush = gcnew SolidBrush(Color::FromArgb(170, 20, 20, 20));
		graphics->FillRectangle(backBrush, barLeft, barTop, barWidth, 18);
		delete backBrush;
		graphics->FillRectangle(Brushes::Firebrick, barLeft, barTop, filledWidth, 18);
		graphics->DrawRectangle(Pens::White, barLeft, barTop, barWidth, 18);
		System::Drawing::Font^ labelFont = gcnew System::Drawing::Font(L"Microsoft JhengHei", 10, FontStyle::Bold);
		graphics->DrawString(L"Boss  Lv." + boss->ZoneLevel + L"   " + Math::Max(boss->Hp, 0) + L" / " + boss->MaxHp, labelFont, Brushes::White, (float)(barLeft + 6), (float)(barTop - 1));
		delete labelFont;
	}

	/// @brief 在新房間放怪物：一般 / 障礙 / 陷阱房才有（起始房間、寶箱房、Boss 房沒有）
	///
	/// 數量：第 1、2 區 2~4 隻、第 3、4 區 3~5 隻、第 5 區以後 3~6 隻；位置隨機挑地板上可以站的格子
	private: void SpawnMonsters(Room^ room)
	{
		if (room->IsBoss || room->RoomType == Room::TypeTreasure)
		{
			return;
		}

		Rectangle floor = room->FloorRect();
		int minCount = 2;
		int maxCount = 4;
		if (room->ZoneLevel >= 3)
		{
			minCount = 3;
			maxCount = 5;
		}
		if (room->ZoneLevel >= 5)
		{
			maxCount = 6;
		}
		int monsterCount = _random->Next(minCount, maxCount + 1);   // Next(a, b) = a ~ b-1，所以上限要 +1

		int placedCount = 0;
		int triesLeft = 50;   // 最多試 50 次，避免障礙物太多時找不到位置一直跑
		while (placedCount < monsterCount && triesLeft > 0)
		{
			triesLeft--;
			// 離牆至少 1 格，怪物才不會一出生就卡在牆邊
			int tileX = floor.X + 1 + _random->Next(floor.Width - 2);
			int tileY = floor.Y + 1 + _random->Next(floor.Height - 2);
			if (!room->IsWalkableTile(tileX, tileY))
			{
				continue;
			}
			// 腳底放在格子的下半部中間
			Vector2d^ feet = gcnew Vector2d((float)(tileX * Room::TileSize + Room::TileSize / 2), (float)(tileY * Room::TileSize + Room::TileSize - 4));
			Monsters->Add(CreateMonster(room->ZoneLevel, feet, room));
			room->MonsterCount++;   // 房間記得還有幾隻怪物：大於 0 時往後的通道封住
			placedCount++;
		}
	}

	/// @brief 在 Boss 房正中間放一隻 Boss（不加 MonsterCount → 不會封門）
	private: void SpawnBoss(Room^ room)
	{
		Vector2d^ feet = gcnew Vector2d((float)(room->CenterTileX() * Room::TileSize + Room::TileSize / 2), (float)(room->CenterTileY() * Room::TileSize + Room::TileSize - 4));
		Monsters->Add(gcnew Boss(room->ZoneLevel, feet, room, _random));
	}

	/// @brief 依照區域等級隨機選一種怪物：第 1 區 A/B/C、第 2 區 D/E/F、第 3 區 G/H/I、第 4 區 J/K/L、第 5 區 M/N/O
	///
	/// 第 6 區以後：一樣是 M/N/O，再加強數值（比第 5 區多幾區就加強幾級）
	private: Monster^ CreateMonster(int zoneLevel, Vector2d^ feet, Room^ room)
	{
		if (zoneLevel > 5)
		{
			Monster^ strongMonster = CreateMonster(5, feet, room);
			strongMonster->Strengthen(zoneLevel - 5);
			return strongMonster;
		}

		int kind = _random->Next(3);   // 0~2：這一區的第幾種
		if (zoneLevel == 1)
		{
			if (kind == 0)
			{
				return gcnew MonsterA(feet, room, _random);
			}
			if (kind == 1)
			{
				return gcnew MonsterB(feet, room, _random);
			}
			return gcnew MonsterC(feet, room, _random);
		}
		if (zoneLevel == 2)
		{
			if (kind == 0)
			{
				return gcnew MonsterD(feet, room, _random);
			}
			if (kind == 1)
			{
				return gcnew MonsterE(feet, room, _random);
			}
			return gcnew MonsterF(feet, room, _random);
		}
		if (zoneLevel == 3)
		{
			if (kind == 0)
			{
				return gcnew MonsterG(feet, room, _random);
			}
			if (kind == 1)
			{
				return gcnew MonsterH(feet, room, _random);
			}
			return gcnew MonsterI(feet, room, _random);
		}
		if (zoneLevel == 4)
		{
			if (kind == 0)
			{
				return gcnew MonsterJ(feet, room, _random);
			}
			if (kind == 1)
			{
				return gcnew MonsterK(feet, room, _random);
			}
			return gcnew MonsterL(feet, room, _random);
		}
		if (kind == 0)
		{
			return gcnew MonsterM(feet, room, _random);
		}
		if (kind == 1)
		{
			return gcnew MonsterN(feet, room, _random);
		}
		return gcnew MonsterO(feet, room, _random);
	}

	/// @brief 產生 room 和它所有鄰居周圍的房間（已經產生過的就跳過）
	///
	/// 這樣玩家走到哪個房間，隔壁的隔壁都已經準備好了  
	/// （產生房間會往 Rooms 加東西，所以不能在 for each (Room^ room in Rooms) 裡面呼叫）
	private: void GenerateAroundRoom(Room^ room)
	{
		if (!room->NeighborsGenerated)
		{
			GenerateNeighbors(room);
		}
		for (int direction = 0; direction < 4; direction++)
		{
			Room^ neighbor = room->Neighbors[direction];
			if (neighbor != nullptr && !neighbor->NeighborsGenerated)
			{
				GenerateNeighbors(neighbor);
			}
		}
	}

	/// @brief 建立一個新房間（還沒放到地圖上）：一般房 9、11、13、15（奇數，寬高各自隨機），Boss 房 BossRoomSize × BossRoomSize
	private: Room^ CreateRandomRoom()
	{
		if (Rooms->Count % BossRoomInterval == 0)
		{
			Room^ bossRoom = gcnew Room(BossRoomSize, BossRoomSize);
			bossRoom->IsBoss = true;
			return bossRoom;
		}
		int width = 9 + 2 * _random->Next(4);   // Next(4) = 0~3 → 9、11、13、15
		int height = 9 + 2 * _random->Next(4);
		return gcnew Room(width, height);
	}

	/// @brief 把 newRoom 擺在 fromRoom 的 direction 方向，中間隔 roadLength 格（通道長度）
	///
	/// 兩個房間的中心對齊同一條線，所以通道剛好接在兩邊牆的正中間
	private: void PlaceRoomBeside(Room^ fromRoom, int direction, Room^ newRoom, int roadLength)
	{
		if (direction == 0)   // 上
		{
			newRoom->Left = fromRoom->CenterTileX() - newRoom->Width / 2;
			newRoom->Top = fromRoom->Top - roadLength - newRoom->Height;
		}
		if (direction == 1)   // 右
		{
			newRoom->Left = fromRoom->Left + fromRoom->Width + roadLength;
			newRoom->Top = fromRoom->CenterTileY() - newRoom->Height / 2;
		}
		if (direction == 2)   // 下
		{
			newRoom->Left = fromRoom->CenterTileX() - newRoom->Width / 2;
			newRoom->Top = fromRoom->Top + fromRoom->Height + roadLength;
		}
		if (direction == 3)   // 左
		{
			newRoom->Left = fromRoom->Left - roadLength - newRoom->Width;
			newRoom->Top = fromRoom->CenterTileY() - newRoom->Height / 2;
		}
	}

	/// @brief fromRoom 往 direction 方向接到 toRoom 的通道矩形（寬 5，兩端各伸進兩邊房間的牆 1 格）
	private: Rectangle MakeRoadRect(Room^ fromRoom, int direction, Room^ toRoom)
	{
		if (direction == 0)   // 上：從 toRoom 的下牆到 fromRoom 的上牆
		{
			int roadTop = toRoom->Top + toRoom->Height - 1;
			return Rectangle(fromRoom->CenterTileX() - 2, roadTop, 5, fromRoom->Top - roadTop + 1);
		}
		if (direction == 2)   // 下：從 fromRoom 的下牆到 toRoom 的上牆
		{
			int roadTop = fromRoom->Top + fromRoom->Height - 1;
			return Rectangle(fromRoom->CenterTileX() - 2, roadTop, 5, toRoom->Top - roadTop + 1);
		}
		if (direction == 1)   // 右：從 fromRoom 的右牆到 toRoom 的左牆
		{
			int roadLeft = fromRoom->Left + fromRoom->Width - 1;
			return Rectangle(roadLeft, fromRoom->CenterTileY() - 2, toRoom->Left - roadLeft + 1, 5);
		}
		// 左：從 toRoom 的右牆到 fromRoom 的左牆
		int roadLeft = toRoom->Left + toRoom->Width - 1;
		return Rectangle(roadLeft, fromRoom->CenterTileY() - 2, fromRoom->Left - roadLeft + 1, 5);
	}

	/// @brief 矩形 area 有沒有碰到任何已存在的房間或通道（ignoredRoom 這個房間本身不檢查）
	private: bool OverlapsAnything(Rectangle area, Room^ ignoredRoom)
	{
		for each (Room^ room in Rooms)
		{
			if (room != ignoredRoom && room->WholeRect().IntersectsWith(area))
			{
				return true;
			}
			if (room->HasEntryRoad && room->EntryRoad.IntersectsWith(area))
			{
				return true;
			}
		}
		return false;
	}

	/// @brief 試著在 fromRoom 的 direction 方向放一個新房間；放不下回傳 nullptr
	///
	/// （只是試放，還沒加進地圖）
	private: Room^ TryPlaceNewRoom(Room^ fromRoom, int direction)
	{
		Room^ newRoom = CreateRandomRoom();
		int roadLength = DefaultRoadLength;
		while (true)
		{
			PlaceRoomBeside(fromRoom, direction, newRoom, roadLength);

			// 通道本身碰到別的房間或通道 → 這個方向不能放
			// （通道的一端本來就在 fromRoom 的牆上，所以 fromRoom 不算）
			if (OverlapsAnything(MakeRoadRect(fromRoom, direction, newRoom), fromRoom))
			{
				return nullptr;
			}

			// 新房間往外擴 1 格後沒碰到任何東西 → 和旁邊的房間至少隔 1 格，成功
			Rectangle area = newRoom->WholeRect();
			area.Inflate(1, 1);
			if (!OverlapsAnything(area, nullptr))
			{
				return newRoom;
			}

			// 碰到側邊的房間 → 通道加長 1 格，新房間往外推，再試一次
			roadLength++;
		}
	}

	/// @brief 真正把 newRoom（和通往它的通道）加進地圖，並記錄兩個房間互相連通
	private: void ConnectRooms(Room^ fromRoom, int direction, Room^ newRoom)
	{
		newRoom->EntryRoad = MakeRoadRect(fromRoom, direction, newRoom);
		newRoom->HasEntryRoad = true;
		newRoom->EntryDirection = direction;   // 玩家從 fromRoom 走進 newRoom 時，是往 direction 方向移動

		// 區域等級：沿用上一個房間；如果是從 Boss 房開出來的，進入下一個區域
		if (fromRoom->IsBoss)
		{
			newRoom->ZoneLevel = fromRoom->ZoneLevel + 1;
		}
		else
		{
			newRoom->ZoneLevel = fromRoom->ZoneLevel;
		}

		newRoom->ChooseRoomType(_random);   // 房間自己決定類型，放障礙牆 / 地刺 / 寶箱
		SpawnMonsters(newRoom);             // 放怪物（要在決定類型之後：才知道障礙牆在哪、是不是寶箱房）
		if (newRoom->IsBoss)
		{
			SpawnBoss(newRoom);
		}

		Rooms->Add(newRoom);
		fromRoom->Neighbors[direction] = newRoom;
		newRoom->Neighbors[(direction + 2) % 4] = fromRoom;   // 反方向：上↔下、左↔右
	}

	/// @brief 展示模式用：和 ConnectRooms 一樣，只是不抽房間類型，改成固定的（才不會抽到沒有怪物的寶箱房）
	private: void ConnectDemoRoom(Room^ fromRoom, int direction, Room^ newRoom)
	{
		newRoom->EntryRoad = MakeRoadRect(fromRoom, direction, newRoom);
		newRoom->HasEntryRoad = true;
		newRoom->EntryDirection = direction;

		// 區域等級：從 Boss 房開出來的房間進入下一個區域
		if (fromRoom->IsBoss)
		{
			newRoom->ZoneLevel = fromRoom->ZoneLevel + 1;
		}
		else
		{
			newRoom->ZoneLevel = fromRoom->ZoneLevel;
		}

		// 房間類型：Lv.1 房間是障礙房、Lv.2 房間是陷阱房，其他一般房（Boss 房不變）
		// （要在放怪物之前決定：怪物不會出生在障礙牆上）
		if (!newRoom->IsBoss && newRoom->ZoneLevel == 1)
		{
			newRoom->SetDemoRoomType(Room::TypeObstacle, _random);
		}
		if (!newRoom->IsBoss && newRoom->ZoneLevel == 2)
		{
			newRoom->SetDemoRoomType(Room::TypeTrap, _random);
		}

		SpawnMonsters(newRoom);   // 一般房放怪物（Boss 房在 SpawnMonsters 裡會直接跳過）
		if (newRoom->IsBoss)
		{
			SpawnBoss(newRoom);
		}

		Rooms->Add(newRoom);
		fromRoom->Neighbors[direction] = newRoom;
		newRoom->Neighbors[(direction + 2) % 4] = fromRoom;
	}

	/// @brief 產生 room 周圍的房間：決定往哪些方向開通道、放新房間
	private: void GenerateNeighbors(Room^ room)
	{
		room->NeighborsGenerated = true;

		array<Room^>^ candidates = gcnew array<Room^>(4);   // 每個方向試放的房間
		List<int>^ openDirections = gcnew List<int>();       // 可以放房間的方向
		bool connectedAny = false;                           // 有沒有開出至少一條路

		for (int direction = 0; direction < 4; direction++)
		{
			if (room->Neighbors[direction] != nullptr)   // 這個方向已經有通道（例如走過來的方向）
			{
				continue;
			}
			candidates[direction] = TryPlaceNewRoom(room, direction);
			if (candidates[direction] == nullptr)        // 被堵住
			{
				continue;
			}
			openDirections->Add(direction);

			// 每個可以放的方向，有 2/3 的機率真的開通道
			// 一開就馬上加進地圖，後面的方向檢查時才會避開它
			if (_random->Next(3) < 2)
			{
				ConnectRooms(room, direction, candidates[direction]);
				connectedAny = true;
			}
		}

		// 運氣不好一條都沒開，但其實有方向可以放 → 從可以的方向隨機挑一條
		// （這時候地圖沒有新增東西，所以當初試放的結果仍然有效）
		if (!connectedAny && openDirections->Count > 0)
		{
			int direction = openDirections[_random->Next(openDirections->Count)];
			ConnectRooms(room, direction, candidates[direction]);
		}
	}
	};
}
