#pragma once
#include "Weapon.h"   // 寶箱開出來的武器
// =============================================================================
/**
@file PlayerUpdateData.h
@brief 玩家這次 Tick 的變化量

@verbatim
Room::Update、GameController::Update 算出「玩家這次要怎麼變」，裝在這個物件裡回傳，
GameController 再把它交給 Player::Update(data) 套用。

  HpChange  ：HP 變化量。負數 = 受傷（地刺 -1），正數 = 補血
  SpChange  ：SP 變化量。負數 = 消耗，正數 = 補魔力（打死怪物 30% 機率 +2）
  ExpChange ：得到多少經驗值（還沒乘上經驗值加成）
  NewWeapons：撿到的武器（寶箱開出來的），放進玩家的背包

支援 + 和 +=：三個數字各自相加，NewWeapons 把兩邊的武器接在一起。
例如 GameController 把每個房間的結果加起來：result += room->Update(...);
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	/// @brief 玩家這次 Tick 的變化量
	///
	/// 詳細說明見檔案 PlayerUpdateData.h
	public ref class PlayerUpdateData
	{
	// ==================== public 變數 ====================
	public:
		int HpChange;    ///< HP 變化量（負數 = 受傷）
		int SpChange;    ///< SP 變化量（負數 = 消耗）
		int ExpChange;   ///< 得到的經驗值
		System::Collections::Generic::List<Weapon^>^ NewWeapons;   ///< 撿到的武器（沒有就是空的列表）

	// ==================== 建構子 ====================
	/// @brief gcnew PlayerUpdateData() → 全部是 0（沒有任何變化）
	public: PlayerUpdateData()
	{
		HpChange = 0;
		SpChange = 0;
		ExpChange = 0;
		NewWeapons = gcnew System::Collections::Generic::List<Weapon^>();
	}

	/// @brief gcnew PlayerUpdateData(-1, 0, 0) → 受 1 點傷害
	public: PlayerUpdateData(int hpChange, int spChange, int expChange)
	{
		HpChange = hpChange;
		SpChange = spChange;
		ExpChange = expChange;
		NewWeapons = gcnew System::Collections::Generic::List<Weapon^>();
	}

	// ==================== 運算子 ====================
	/// @brief a + b：三個數字各自相加、武器接在一起，回傳一個新的物件（a、b 都不變）
	///
	/// ref class 的運算子必須是 static，參數用 handle (^)
	public: static PlayerUpdateData^ operator+(PlayerUpdateData^ a, PlayerUpdateData^ b)
	{
		PlayerUpdateData^ result = gcnew PlayerUpdateData(a->HpChange + b->HpChange, a->SpChange + b->SpChange, a->ExpChange + b->ExpChange);
		result->NewWeapons->AddRange(a->NewWeapons);
		result->NewWeapons->AddRange(b->NewWeapons);
		return result;
	}

	/// @brief a += b：把 b 的三個屬性加進 a（直接改 a，不產生新物件）
	///
	/// C++/CLI 的 static += 會把回傳值再存回 a，所以回傳 a 自己
	public: static PlayerUpdateData^ operator+=(PlayerUpdateData^ a, PlayerUpdateData^ b)
	{
		a->HpChange += b->HpChange;
		a->SpChange += b->SpChange;
		a->ExpChange += b->ExpChange;
		a->NewWeapons->AddRange(b->NewWeapons);
		return a;
	}
	};
}
