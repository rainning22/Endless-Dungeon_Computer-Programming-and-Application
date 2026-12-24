#pragma once
// =============================================================================
/**
@file PlayerData.h
@brief 存檔資料（player.dat）

@verbatim
存的是「永久升級後」的玩家基礎屬性，和還沒用掉的升級點數。
進入遊戲時 Player 從這裡讀；升級介面（UpgradeForm）也從這裡讀、改完再存回去。

player.dat 是純文字檔，一行一個「名稱=數值」，例如：
    MaxHp=5
    MaxSp=30
    BaseAttack=0
    CritRate=10
    MoveSpeed=5
    ExpRate=100
    Points=0
    MaxLevelReached=0
爆擊率、經驗值加成倍率用「百分比的整數」存：10 代表 10%、100 代表 100%。
檔案放在工作目錄（從 VS 按 F5 執行時就是專案資料夾），沒有這個檔案時用預設值並建立它。
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::IO;
	using namespace System::Collections::Generic;

	/// @brief 存檔資料（player.dat）
	///
	/// 詳細說明見檔案 PlayerData.h
	public ref class PlayerData
	{
	// ==================== public 變數 ====================
	public:
		/// @brief 預設值（第一次玩、還沒有存檔時）
		static const int DefaultMaxHp = 5;
		static const int DefaultMaxSp = 30;
		static const int DefaultBaseAttack = 0;
		static const int DefaultCritRate = 10;      ///< 10％
		static const int DefaultMoveSpeed = 5;
		static const int DefaultExpRate = 100;      ///< 100％

		int MaxHp;        ///< 血量上限
		int MaxSp;        ///< 魔力上限
		int BaseAttack;   ///< 基礎攻擊力（實際攻擊力 = 基礎攻擊力 + 武器攻擊力）
		int CritRate;     ///< 爆擊率（％）
		int MoveSpeed;    ///< 移動速度（每次 Tick 移動幾像素）
		int ExpRate;      ///< 經驗值加成倍率（％）
		int Points;       ///< 還沒用掉的升級點數
		int MaxLevelReached;   ///< 歷史最高等級（結算時只有超過它的部分會變成升級點數）

	// ==================== private 變數 ====================
	private:
		static String^ FileName = "player.dat";

	// ==================== 建構子 ====================
	public: PlayerData()
	{
		MaxHp = DefaultMaxHp;
		MaxSp = DefaultMaxSp;
		BaseAttack = DefaultBaseAttack;
		CritRate = DefaultCritRate;
		MoveSpeed = DefaultMoveSpeed;
		ExpRate = DefaultExpRate;
		Points = 0;
		MaxLevelReached = 0;
	}

	// ==================== public 方法 ====================
	/// @brief 從 player.dat 讀取；沒有檔案就維持預設值，並建立一個新的存檔
	public: void Load()
	{
		if (!File::Exists(FileName))
		{
			Save();
			return;
		}

		array<String^>^ lines = File::ReadAllLines(FileName);
		for each (String^ line in lines)
		{
			array<String^>^ parts = line->Split('=');   // "MaxHp=5" → { "MaxHp", "5" }
			int value;
			if (parts->Length != 2 || !Int32::TryParse(parts[1], value))
			{
				continue;   // 格式不對的行就跳過
			}

			String^ name = parts[0]->Trim();
			if (name == "MaxHp")
			{
				MaxHp = value;
			}
			if (name == "MaxSp")
			{
				MaxSp = value;
			}
			if (name == "BaseAttack")
			{
				BaseAttack = value;
			}
			if (name == "CritRate")
			{
				CritRate = value;
			}
			if (name == "MoveSpeed")
			{
				MoveSpeed = value;
			}
			if (name == "ExpRate")
			{
				ExpRate = value;
			}
			if (name == "Points")
			{
				Points = value;
			}
			if (name == "MaxLevelReached")
			{
				MaxLevelReached = value;
			}
		}
	}

	/// @brief 寫回 player.dat（整個檔案重寫）
	public: void Save()
	{
		List<String^>^ lines = gcnew List<String^>();
		lines->Add("MaxHp=" + MaxHp);
		lines->Add("MaxSp=" + MaxSp);
		lines->Add("BaseAttack=" + BaseAttack);
		lines->Add("CritRate=" + CritRate);
		lines->Add("MoveSpeed=" + MoveSpeed);
		lines->Add("ExpRate=" + ExpRate);
		lines->Add("Points=" + Points);
		lines->Add("MaxLevelReached=" + MaxLevelReached);
		File::WriteAllLines(FileName, lines);
	}
	};
}
