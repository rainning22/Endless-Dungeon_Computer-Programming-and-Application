#pragma once
#include "Vector2d.h"   // 畫圖時的位移向量 offset
#include "PlayerUpdateData.h"   // Update 回傳「玩家這次要怎麼變」
#include "Weapon.h"             // 寶箱裡的武器
// =============================================================================
/**
@file Room.h
@brief 房間（地圖上的一個「區塊」）

@verbatim
位置和大小都用「格子」當單位（1 格 = TileSize 像素）。
Left, Top, Width, Height 包含外圍一圈牆，所以真正能走的地板是裡面 (Width-2) × (Height-2)。
Width、Height 一定是奇數，這樣牆的正中間剛好有一格，通道就從那裡接出去。

方向一律用數字：0 上、1 右、2 下、3 左

房間類型（RoomType，新房間開出來時由 ChooseRoomType 決定；Boss 房和起始房間一定是一般房）：
  一般房 TypeNormal
  25% 障礙房 TypeObstacle：兩道和「進入方向」垂直的牆（ObstacleWalls），固定在房間中心 ±2 格，
                           各留一格缺口（一頭一尾錯開）；側門的 3 格地板剛好落在兩道牆中間，不會被擋
  陷阱房 TypeTrap（第 1 區 25%，每多一區 +10%，第 5 區以後固定 65%）：兩條和進入方向垂直的地刺（SpikeLines），位置隨機；
                           同一個房間的地刺一起升起、一起降下（每個房間有自己的計時）
  1/10 寶箱房 TypeTreasure：正中間一個寶箱，走上去打開：一半機率武器（等級 = 區域等級，最多 5 級），
                           1/4 血瓶（+2 HP）、1/4 魔力瓶（+10 SP）；開出什麼在決定類型時就抽好

這裡放「這個房間自己的事」：資料、類型、障礙牆、地刺、寶箱、地板判斷，以及把自己畫出來（Draw）。
地刺和寶箱的一切都在 Update 裡處理：GameController 每次 Tick 把玩家腳底位置傳給每個房間的 Update，
房間自己判斷玩家在不在裡面（IsPlayerInside），在的話算出玩家的 HP / SP 變化，用 PlayerUpdateData 回傳。
「通往這個房間的通道」（EntryRoad）也算在這個房間裡，所以玩家任何時候都剛好在一個房間裡。

封門：房間裡還有怪物（MonsterCount > 0）時，從這個房間「往後」走的通道會封住，打光怪物才打開。
  地圖是一棵樹：每個房間只連著「上一個房間」（走進來的那條路）和「後面的房間」，
  所以進來的路永遠是開的（可以往回逃跑），往後的路要清完怪才能走（不能往前逃跑）。
  往後的通道記在「後面那個房間」的 EntryRoad 裡，所以由後面那個房間問上一個房間有沒有封住
  （IsEntryRoadOpen），封住時通道不能走，門口畫成牆。

圖片是所有房間共用的（static），在第一次用到 Room 時由靜態建構子載入一次。
房間之間怎麼擺、怎麼連，交給 GameController。

繪圖：螢幕座標 = 格子座標 * TileSize + offset（offset = 世界座標 → 螢幕座標的位移向量）
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	/// @brief 房間（地圖上的一個「區塊」）
	///
	/// 詳細說明見檔案 Room.h
	public ref class Room
	{
	// ==================== public 變數 ====================
	public:
		static const int TileSize = 48;          ///< 一格幾像素（圖塊素材就是 48×48）
		static const int ZoneVisualCount = 5;    ///< 有幾套區域圖（Lv.1~5，Lv.6 以上沿用 Lv.5）

		/// @brief 房間類型
		static const int TypeNormal = 0;
		static const int TypeObstacle = 1;
		static const int TypeTrap = 2;
		static const int TypeTreasure = 3;

		// 寶箱獎勵

		static const int RewardWeapon = 0;     ///< 寶箱開出武器
		static const int RewardHpPotion = 1;   ///< 寶箱開出血瓶：+2 HP
		static const int RewardSpPotion = 2;   ///< 寶箱開出魔力瓶：+10 SP
		static const int RewardShowTicks = 90;   ///< 寶箱打開後，獎勵飄在上面顯示多久（Tick）
		static const int SpikeCycleTicks = 166;  ///< 地刺一個循環幾次 Tick（Tick = 15ms，約 2.5 秒）

		int Left, Top;              ///< 左上角（格子座標，含牆）
		int Width, Height;          ///< 寬、高（格子數，含牆）
		bool IsBoss;                ///< 是不是 Boss 房
		bool NeighborsGenerated;    ///< 是否已經決定過「往外要開哪些通道、放哪些新房間」
		array<Room^>^ Neighbors;    ///< 四個方向接到的房間：0 上、1 右、2 下、3 左；沒有就是 nullptr
		int ZoneLevel;              ///< 區域等級（1 開始，可以一直往上）
		bool HasEntryRoad;          ///< 有沒有「通往這個房間的通道」（起始房間沒有）
		Rectangle EntryRoad;        ///< 從上一個房間通到這個房間的通道（格子座標，含兩側牆）
		int EntryDirection;         ///< 從上一個房間走進來時的移動方向：0 上、1 右、2 下、3 左
		bool IsPlayerInside;        ///< 玩家的腳底是不是在這個房間裡（地板或通往它的通道，每次 Update 更新）
		bool Visited;               ///< 玩家來過沒（踩進地板或通往它的通道就算）：來過的房間才畫在小地圖上

		int RoomType;                     ///< 房間類型：TypeNormal / TypeObstacle / TypeTrap / TypeTreasure
		List<Rectangle>^ ObstacleWalls;   ///< 障礙房：房間裡的牆（格子座標）
		List<Rectangle>^ SpikeLines;      ///< 陷阱房：地刺（格子座標，每條是一整排）
		bool HasChest;                    ///< 寶箱房：有沒有寶箱（寶箱在房間正中間那一格）
		bool ChestOpened;                 ///< 寶箱是否已經打開
		int ChestOpenTicks;               ///< 寶箱打開後經過幾次 Tick（播放開箱動畫、獎勵飄起來用）
		int ChestReward;                  ///< 寶箱裡是什麼：RewardWeapon / RewardHpPotion / RewardSpPotion
		String^ ChestWeaponName;          ///< 開出武器時，是哪一把（武器名稱，例如 "katana"）
		Weapon^ ChestWeapon;              ///< 打開後產生的武器（畫「獎勵飄起來」用；沒打開前是 nullptr）

		int MonsterCount;                 ///< 這個房間裡還活著幾隻怪物（GameController 生怪時 +1、怪物死掉時 -1）

	// ==================== private 變數 ====================
	private:
		// 所有房間共用的圖片（static：整個程式只有一份）
		static array<TextureBrush^>^ _floorBrushes;   ///< 每個區域的地板（[區域等級]，[0] 不用）
		static array<TextureBrush^>^ _wallBrushes;    ///< 每個區域的牆
		static array<Bitmap^>^ _spikeFrames;          ///< 地刺動畫 4 張：0 平的 → 3 完全升起
		static array<Bitmap^>^ _chestFrames;          ///< 寶箱開箱動畫 3 張：0 關著 → 2 打開
		static Bitmap^ _hpPotionImage;                ///< 血瓶（紅）
		static Bitmap^ _spPotionImage;                ///< 魔力瓶（藍）
		static Font^ _rewardFont;                     ///< 獎勵文字（武器名稱、+2 HP）的字型

		int _spikeCycleTick;   ///< 地刺循環現在走到第幾個 Tick：0 ~ SpikeCycleTicks-1

	// ==================== 建構子 ====================
	/// @brief 靜態建構子：第一次用到 Room 這個類別時自動執行一次，載入所有房間共用的圖片
	static Room()
	{
		// 每個區域的地板、牆壁圖，做成「會自動重複鋪滿」的 TextureBrush
		_floorBrushes = gcnew array<TextureBrush^>(ZoneVisualCount + 1);
		_wallBrushes = gcnew array<TextureBrush^>(ZoneVisualCount + 1);
		for (int zone = 1; zone <= ZoneVisualCount; zone++)
		{
			String^ prefix = "Assets\\tiles\\zone" + zone + "_";
			Bitmap^ floorA = gcnew Bitmap(prefix + "floor_a.png");
			Bitmap^ floorB = gcnew Bitmap(prefix + "floor_b.png");
			Bitmap^ wall = gcnew Bitmap(prefix + "wall.png");
			_floorBrushes[zone] = gcnew TextureBrush(MakeCheckerboard(floorA, floorB));   // 地板 A、B 交錯
			_wallBrushes[zone] = gcnew TextureBrush(MakeCheckerboard(wall, wall));        // 牆只有一種
			delete floorA;
			delete floorB;
			delete wall;
		}

		// 地刺、寶箱、藥水圖
		_spikeFrames = gcnew array<Bitmap^>(4);
		for (int frameIndex = 0; frameIndex < 4; frameIndex++)
		{
			_spikeFrames[frameIndex] = gcnew Bitmap("Assets\\sprites\\floor_spikes_anim_f" + frameIndex + ".png");
		}
		_chestFrames = gcnew array<Bitmap^>(3);
		for (int frameIndex = 0; frameIndex < 3; frameIndex++)
		{
			_chestFrames[frameIndex] = gcnew Bitmap("Assets\\sprites\\chest_full_open_anim_f" + frameIndex + ".png");
		}
		_hpPotionImage = gcnew Bitmap("Assets\\sprites\\flask_red.png");
		_spPotionImage = gcnew Bitmap("Assets\\sprites\\flask_blue.png");
		_rewardFont = gcnew Font(L"Microsoft JhengHei", 12, FontStyle::Bold);
	}

	public: Room(int width, int height)
	{
		Left = 0;
		Top = 0;
		Width = width;
		Height = height;
		IsBoss = false;
		NeighborsGenerated = false;
		Neighbors = gcnew array<Room^>(4);
		ZoneLevel = 1;
		HasEntryRoad = false;
		IsPlayerInside = false;
		Visited = false;
		EntryDirection = 0;

		RoomType = TypeNormal;
		ObstacleWalls = gcnew List<Rectangle>();
		MonsterCount = 0;
		SpikeLines = gcnew List<Rectangle>();
		HasChest = false;
		ChestOpened = false;
		ChestOpenTicks = 0;
		ChestReward = RewardWeapon;
		ChestWeaponName = nullptr;
		ChestWeapon = nullptr;

		_spikeCycleTick = 0;
	}

	// ==================== public 方法 ====================
	/// @brief 世界座標（像素）→ 格子座標
	///
	/// 用 Floor 是為了負數也正確往下取整：-10 像素應該是第 -1 格，不是第 0 格
	public: static int WorldToTile(float worldPixel)
	{
		return (int)Math::Floor(worldPixel / TileSize);
	}

	/// @brief 房間中心那一格（Width、Height 是奇數，所以剛好是正中間）
	public: int CenterTileX()
	{
		return Left + Width / 2;
	}

	public: int CenterTileY()
	{
		return Top + Height / 2;
	}

	/// @brief 整個房間（含牆）的矩形，格子座標
	public: Rectangle WholeRect()
	{
		return Rectangle(Left, Top, Width, Height);
	}

	/// @brief 地板的矩形（去掉外圍一圈牆），格子座標
	public: Rectangle FloorRect()
	{
		return Rectangle(Left + 1, Top + 1, Width - 2, Height - 2);
	}

	/// @brief 通道的地板：去掉兩側的牆，剩中間 3 格寬
	public: Rectangle EntryRoadFloorRect()
	{
		if (EntryRoad.Width == 5)   // 寬 5 → 直的通道（上下方向）
		{
			return Rectangle(EntryRoad.X + 1, EntryRoad.Y, 3, EntryRoad.Height);
		}
		return Rectangle(EntryRoad.X, EntryRoad.Y + 1, EntryRoad.Width, 3);   // 橫的通道（左右方向）
	}

	/// @brief 往後的通道有沒有封住：房間裡還有怪物就封住
	public: bool IsSealed()
	{
		return MonsterCount > 0;
	}

	/// @brief 上一個房間（通往這個房間的通道從那裡接過來）；起始房間沒有，回傳 nullptr
	public: Room^ PreviousRoom()
	{
		if (!HasEntryRoad)
		{
			return nullptr;
		}
		return Neighbors[(EntryDirection + 2) % 4];   // 走進來的方向的反方向
	}

	/// @brief 通往這個房間的通道能不能走：上一個房間還有怪物（封住了）就不能走
	public: bool IsEntryRoadOpen()
	{
		Room^ previousRoom = PreviousRoom();
		return previousRoom == nullptr || !previousRoom->IsSealed();
	}

	/// @brief 格子 (tileX, tileY) 能不能站：房間地板（扣掉障礙牆）或通往這個房間的通道地板（通道封住時不算）
	public: bool IsWalkableTile(int tileX, int tileY)
	{
		if (FloorRect().Contains(tileX, tileY))
		{
			for each (Rectangle wallRect in ObstacleWalls)
			{
				if (wallRect.Contains(tileX, tileY))
				{
					return false;   // 剛好是障礙牆
				}
			}
			return true;
		}
		if (HasEntryRoad && IsEntryRoadOpen() && EntryRoadFloorRect().Contains(tileX, tileY))
		{
			return true;
		}
		return false;
	}

	/// @brief 世界座標 worldPosition 這一點能不能站（玩家移動時用）
	///
	/// 除了自己，還要問四個鄰居：從這個房間走出去的通道，記在「通道通往的那個房間」的 EntryRoad 裡；  
	/// 玩家剛要踏進那條通道時，GameController::CurrentRoom 還是這個房間（踏進去之後才換成那個房間）
	public: bool IsWalkableAt(Vector2d^ worldPosition)
	{
		int tileX = WorldToTile(worldPosition->X);
		int tileY = WorldToTile(worldPosition->Y);
		if (IsWalkableTile(tileX, tileY))
		{
			return true;
		}
		for each (Room^ neighbor in Neighbors)
		{
			if (neighbor != nullptr && neighbor->IsWalkableTile(tileX, tileY))
			{
				return true;
			}
		}
		return false;
	}

	/// @brief 每次 Tick 呼叫：推進地刺循環和寶箱動畫，再看玩家腳底踩到什麼
	///
	/// playerFeet = 玩家腳底的世界座標；順便更新 IsPlayerInside  
	/// 回傳玩家這次的變化量（玩家不在這個房間、或沒踩到東西 → 全部是 0）
	public: PlayerUpdateData^ Update(Vector2d^ playerFeet)
	{
		PlayerUpdateData^ result = gcnew PlayerUpdateData();

		// 地刺循環（這個房間的地刺共用 → 一起升降）
		_spikeCycleTick++;
		if (_spikeCycleTick >= SpikeCycleTicks)
		{
			_spikeCycleTick = 0;
		}

		// 寶箱打開後計時（開箱動畫、獎勵飄起來用）
		if (ChestOpened && ChestOpenTicks < RewardShowTicks)
		{
			ChestOpenTicks++;
		}

		// 玩家在不在這個房間：地板上，或通往這個房間的通道上
		int tileX = WorldToTile(playerFeet->X);
		int tileY = WorldToTile(playerFeet->Y);
		IsPlayerInside = FloorRect().Contains(tileX, tileY)
			|| (HasEntryRoad && EntryRoadFloorRect().Contains(tileX, tileY));
		if (!IsPlayerInside)
		{
			return result;
		}

		// 踩到升起的地刺：受 1 點傷害
		if (SpikeFrameIndex() == 3 && HasSpikeAt(tileX, tileY))
		{
			result->HpChange -= 1;
		}

		// 踩到還沒開的寶箱：打開，給獎勵
		bool onChest = (tileX == CenterTileX() && tileY == CenterTileY());
		if (HasChest && !ChestOpened && onChest)
		{
			ChestOpened = true;
			ChestOpenTicks = 0;
			if (ChestReward == RewardWeapon)
			{
				ChestWeapon = gcnew Weapon(ChestWeaponName);   // 打開時才產生（才載入圖片）
				result->NewWeapons->Add(ChestWeapon);           // 交給玩家放進背包
			}
			if (ChestReward == RewardHpPotion)
			{
				result->HpChange += 2;
			}
			if (ChestReward == RewardSpPotion)
			{
				result->SpChange += 10;
			}
		}
		return result;
	}

	/// @brief 把自己畫出來：牆 → 地板 → 房間裡的東西（障礙牆、地刺、寶箱）
	///
	/// screenRect = 視窗範圍（不在畫面內就不畫）  
	/// 注意：通道地板要蓋掉「上一個房間」牆上的門格，所以上一個房間要先畫；  
	/// GameController 的 Rooms 一定是先加上一個房間、才加新房間，照順序畫就對了
	public: void Draw(Graphics^ graphics, Vector2d^ offset, Rectangle screenRect)
	{
		bool roomOnScreen = TileRectToScreen(WholeRect(), offset).IntersectsWith(screenRect);
		bool roadOnScreen = HasEntryRoad && TileRectToScreen(EntryRoad, offset).IntersectsWith(screenRect);
		if (!roomOnScreen && !roadOnScreen)
		{
			return;
		}

		// TextureBrush 預設從螢幕 (0,0) 開始鋪圖；移到 offset，讓圖塊對齊世界的格子
		int zone = ZoneVisualIndex(ZoneLevel);
		TextureBrush^ floorBrush = _floorBrushes[zone];
		TextureBrush^ wallBrush = _wallBrushes[zone];
		floorBrush->ResetTransform();
		floorBrush->TranslateTransform(offset->X, offset->Y);
		wallBrush->ResetTransform();
		wallBrush->TranslateTransform(offset->X, offset->Y);
		graphics->PixelOffsetMode = Drawing2D::PixelOffsetMode::Default;   // 鋪圖塊用預設，格子才會剛好對齊

		// 1. 房間和通道整塊塗成牆
		graphics->FillRectangle(wallBrush, TileRectToScreen(WholeRect(), offset));
		if (HasEntryRoad)
		{
			graphics->FillRectangle(wallBrush, TileRectToScreen(EntryRoad, offset));
		}

		// 2. 再塗地板蓋掉牆（通道地板會蓋過兩端房間牆上的門格 → 門打開）
		graphics->FillRectangle(floorBrush, TileRectToScreen(FloorRect(), offset));
		if (IsBoss)
		{
			SolidBrush^ bossTint = gcnew SolidBrush(Color::FromArgb(50, 255, 0, 0));   // 半透明紅
			graphics->FillRectangle(bossTint, TileRectToScreen(FloorRect(), offset));  // Boss 房地板蓋一層紅色
			delete bossTint;
		}
		if (HasEntryRoad)
		{
			graphics->FillRectangle(floorBrush, TileRectToScreen(EntryRoadFloorRect(), offset));
		}

		// 通道封住：上一個房間牆上的門口（通道地板和上一個房間重疊的那 3 格）畫回牆，再蓋一層半透明紅色
		if (HasEntryRoad && !IsEntryRoadOpen())
		{
			Rectangle doorRect = Rectangle::Intersect(EntryRoadFloorRect(), PreviousRoom()->WholeRect());
			graphics->FillRectangle(_wallBrushes[ZoneVisualIndex(PreviousRoom()->ZoneLevel)], TileRectToScreen(doorRect, offset));
			SolidBrush^ sealTint = gcnew SolidBrush(Color::FromArgb(90, 200, 30, 30));
			graphics->FillRectangle(sealTint, TileRectToScreen(doorRect, offset));
			delete sealTint;
		}

		// 3. 房間裡的東西；像素風小圖放大時不要模糊
		graphics->InterpolationMode = Drawing2D::InterpolationMode::NearestNeighbor;
		graphics->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
		for each (Rectangle wallRect in ObstacleWalls)
		{
			graphics->FillRectangle(wallBrush, TileRectToScreen(wallRect, offset));
		}
		Bitmap^ spikeImage = _spikeFrames[SpikeFrameIndex()];   // 這個房間的地刺都用同一張 → 一起升降
		for each (Rectangle spikeRect in SpikeLines)
		{
			DrawImageOnEachTile(graphics, spikeImage, spikeRect, offset);
		}
		if (HasChest)
		{
			DrawChest(graphics, offset);
		}
	}

	/// @brief 決定房間類型：25％ 障礙房、陷阱房（第 1 區 25％，每多一區 +10％，第 5 區以後 65％）、10％ 寶箱房、其他一般房
	///
	/// （第 5 區以後 25 + 65 + 10 = 100％，就沒有一般房了；Boss 房一定是一般房）  
	/// 要在 EntryDirection 設好之後才呼叫（牆和地刺的方向看進入方向）
	public: void ChooseRoomType(Random^ random)
	{
		if (IsBoss)
		{
			return;
		}
		int trapPercent = 25 + 10 * (Math::Min(ZoneLevel, 5) - 1);   // 25、35、45、55、65、65……
		int roll = random->Next(100);   // 0~99
		if (roll < 25)
		{
			CreateObstacleWalls();
		}
		else if (roll < 25 + trapPercent)
		{
			CreateSpikeLines(random);
		}
		else if (roll < 25 + trapPercent + 10)
		{
			RoomType = TypeTreasure;
			PlaceChest(random, Math::Min(ZoneLevel, 5));   // 先當作武器（等級 = 區域等級，最多 5 級）
			int supplyRoll = random->Next(4);              // 0~3：0、1 維持武器，2 血瓶，3 魔力瓶
			if (supplyRoll == 2)
			{
				ChestReward = RewardHpPotion;
			}
			if (supplyRoll == 3)
			{
				ChestReward = RewardSpPotion;
			}
		}
	}

	/// @brief 展示模式用：直接指定房間類型（只支援障礙房、陷阱房，其他類型維持一般房）
	///
	/// 和 ChooseRoomType 一樣，要在 EntryDirection 設好之後才呼叫
	public: void SetDemoRoomType(int roomType, Random^ random)
	{
		if (roomType == TypeObstacle)
		{
			CreateObstacleWalls();
		}
		if (roomType == TypeTrap)
		{
			CreateSpikeLines(random);
		}
	}

	/// @brief 在房間正中間放一個裝武器的寶箱，裡面是哪一把武器現在就抽好（從 weaponTier 等級的武器隨機挑）
	///
	/// 寶箱房決定類型時呼叫；Boss 被打倒時 GameController 也會呼叫（Boss 房出現寶箱）
	public: void PlaceChest(Random^ random, int weaponTier)
	{
		HasChest = true;
		ChestOpened = false;
		ChestOpenTicks = 0;
		ChestReward = RewardWeapon;
		array<String^>^ names = Weapon::NamesOfTier(weaponTier);
		ChestWeaponName = names[random->Next(names->Length)];
	}

	// ==================== private 方法 ====================
	/// @brief 地刺目前是第幾張圖（依照 _spikeCycleTick）：
	///
	/// 平的 90 Tick → 升起中 → 完全升起 60 Tick（這時候踩到才扣血）→ 降下中
	private: int SpikeFrameIndex()
	{
		if (_spikeCycleTick < 90)
		{
			return 0;
		}
		if (_spikeCycleTick < 94)
		{
			return 1;
		}
		if (_spikeCycleTick < 98)
		{
			return 2;
		}
		if (_spikeCycleTick < 158)
		{
			return 3;
		}
		if (_spikeCycleTick < 162)
		{
			return 2;
		}
		return 1;
	}

	/// @brief 格子 (tileX, tileY) 上有沒有地刺（不管有沒有升起）
	private: bool HasSpikeAt(int tileX, int tileY)
	{
		for each (Rectangle spikeRect in SpikeLines)
		{
			if (spikeRect.Contains(tileX, tileY))
			{
				return true;
			}
		}
		return false;
	}

	/// @brief 寶箱目前是第幾張圖：關著是 0；打開後每 6 Tick 換一張 0 → 1 → 2，停在 2
	private: int ChestFrameIndex()
	{
		if (!ChestOpened)
		{
			return 0;
		}
		int frameIndex = ChestOpenTicks / 6;
		if (frameIndex > 2)
		{
			frameIndex = 2;
		}
		return frameIndex;
	}

	/// @brief 獎勵要不要顯示：箱子完全打開後（12 Tick）開始，RewardShowTicks 之後消失
	private: bool IsShowingReward()
	{
		return ChestOpened && ChestOpenTicks >= 12 && ChestOpenTicks < RewardShowTicks;
	}

	/// @brief 獎勵往上飄了幾像素
	private: int RewardRisePixels()
	{
		return ChestOpenTicks - 12;
	}

	/// @brief 把兩張 48×48 的圖拼成 96×96 的棋盤：
	///
	/// first  second  
	/// second first  
	/// TextureBrush 重複鋪這張圖，地板就會兩種圖交錯
	private: static Bitmap^ MakeCheckerboard(Bitmap^ first, Bitmap^ second)
	{
		Bitmap^ board = gcnew Bitmap(TileSize * 2, TileSize * 2);
		Graphics^ boardGraphics = Graphics::FromImage(board);
		boardGraphics->DrawImage(first, 0, 0, TileSize, TileSize);
		boardGraphics->DrawImage(second, TileSize, 0, TileSize, TileSize);
		boardGraphics->DrawImage(second, 0, TileSize, TileSize, TileSize);
		boardGraphics->DrawImage(first, TileSize, TileSize, TileSize, TileSize);
		delete boardGraphics;
		return board;
	}

	/// @brief 區域等級 → 用第幾套圖（Lv.6 以上都用 Lv.5 的圖）
	private: static int ZoneVisualIndex(int zoneLevel)
	{
		if (zoneLevel > ZoneVisualCount)
		{
			return ZoneVisualCount;
		}
		return zoneLevel;
	}

	/// @brief 格子座標的矩形 → 螢幕像素的矩形：先換成世界座標（像素），再加上 offset
	private: static Rectangle TileRectToScreen(Rectangle tileRect, Vector2d^ offset)
	{
		Vector2d^ worldPosition = gcnew Vector2d((float)(tileRect.X * TileSize), (float)(tileRect.Y * TileSize));   // 左上角的世界座標
		Vector2d^ screenPosition = worldPosition + offset;                                                          // 左上角的螢幕座標
		return Rectangle((int)screenPosition->X, (int)screenPosition->Y, tileRect.Width * TileSize, tileRect.Height * TileSize);
	}

	/// @brief 把 image 一格一格鋪滿格子矩形 tileRect
	private: static void DrawImageOnEachTile(Graphics^ graphics, Bitmap^ image, Rectangle tileRect, Vector2d^ offset)
	{
		for (int tileX = tileRect.X; tileX < tileRect.X + tileRect.Width; tileX++)
		{
			for (int tileY = tileRect.Y; tileY < tileRect.Y + tileRect.Height; tileY++)
			{
				graphics->DrawImage(image, TileRectToScreen(Rectangle(tileX, tileY, 1, 1), offset));
			}
		}
	}

	/// @brief 畫正中間的寶箱；打開後播放開箱動畫，獎勵從寶箱上方飄起來
	private: void DrawChest(Graphics^ graphics, Vector2d^ offset)
	{
		Rectangle chestScreenRect = TileRectToScreen(Rectangle(CenterTileX(), CenterTileY(), 1, 1), offset);
		graphics->DrawImage(_chestFrames[ChestFrameIndex()], chestScreenRect);

		if (IsShowingReward())
		{
			// 獎勵的圖（放大 3 倍）從寶箱上方飄起來，右邊寫文字
			Bitmap^ rewardImage = _hpPotionImage;
			String^ rewardText = L"+2 HP";
			if (ChestReward == RewardSpPotion)
			{
				rewardImage = _spPotionImage;
				rewardText = L"+10 SP";
			}
			if (ChestReward == RewardWeapon)
			{
				rewardImage = ChestWeapon->Image;
				rewardText = L"獲得 " + ChestWeapon->DisplayName;
			}
			int risePixels = RewardRisePixels();   // 往上飄了幾像素
			int imageWidth = rewardImage->Width * 3;
			int imageHeight = rewardImage->Height * 3;
			int imageLeft = chestScreenRect.X + (TileSize - imageWidth) / 2;
			int imageTop = chestScreenRect.Y - imageHeight - risePixels;   // 圖的上緣（螢幕座標）
			graphics->DrawImage(rewardImage, imageLeft, imageTop, imageWidth, imageHeight);
			graphics->DrawString(rewardText, _rewardFont, Brushes::Gold, (float)(chestScreenRect.X + TileSize), (float)(imageTop + imageHeight / 2 - 10));
		}
	}

	/// @brief 障礙房：兩道和進入方向垂直的牆，固定在房間中心 ±2 格
	///
	/// 每道牆鋪滿整個地板寬度，只留一格缺口；兩道牆的缺口一個在頭、一個在尾，玩家要繞 S 形  
	/// 側門的地板是中心 ±1 格，剛好在兩道牆之間，所以門不會被擋住
	private: void CreateObstacleWalls()
	{
		RoomType = TypeObstacle;
		if (EntryDirection == 0 || EntryDirection == 2)   // 從上 / 下走進來 → 橫的牆
		{
			ObstacleWalls->Add(Rectangle(Left + 2, CenterTileY() - 2, Width - 3, 1));   // 缺口在最左邊那格
			ObstacleWalls->Add(Rectangle(Left + 1, CenterTileY() + 2, Width - 3, 1));   // 缺口在最右邊那格
		}
		else                                              // 從左 / 右走進來 → 直的牆
		{
			ObstacleWalls->Add(Rectangle(CenterTileX() - 2, Top + 2, 1, Height - 3));   // 缺口在最上面那格
			ObstacleWalls->Add(Rectangle(CenterTileX() + 2, Top + 1, 1, Height - 3));   // 缺口在最下面那格
		}
	}

	/// @brief 陷阱房：兩條和進入方向垂直、橫跨整個地板的地刺，位置隨機
	///
	/// 不放在緊貼牆的那一排（門口要有地方站），兩條之間至少隔一排
	private: void CreateSpikeLines(Random^ random)
	{
		RoomType = TypeTrap;
		bool horizontal = (EntryDirection == 0 || EntryDirection == 2);   // 從上 / 下走進來 → 橫的地刺

		int firstAllowed;   // 可以放地刺的第一排 / 最後一排（格子座標）
		int lastAllowed;
		if (horizontal)
		{
			firstAllowed = Top + 2;
			lastAllowed = Top + Height - 3;
		}
		else
		{
			firstAllowed = Left + 2;
			lastAllowed = Left + Width - 3;
		}

		int firstLine = random->Next(firstAllowed, lastAllowed + 1);
		int secondLine = firstLine;
		while (Math::Abs(firstLine - secondLine) < 2)   // 第二條要和第一條至少隔一排
		{
			secondLine = random->Next(firstAllowed, lastAllowed + 1);
		}

		if (horizontal)
		{
			SpikeLines->Add(Rectangle(Left + 1, firstLine, Width - 2, 1));
			SpikeLines->Add(Rectangle(Left + 1, secondLine, Width - 2, 1));
		}
		else
		{
			SpikeLines->Add(Rectangle(firstLine, Top + 1, 1, Height - 2));
			SpikeLines->Add(Rectangle(secondLine, Top + 1, 1, Height - 2));
		}
	}
	};
}
