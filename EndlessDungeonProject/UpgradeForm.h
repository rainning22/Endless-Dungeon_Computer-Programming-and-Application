#pragma once
#include "PlayerData.h"   // 存檔：讀取、修改、寫回 player.dat
// =============================================================================
/**
@file UpgradeForm.h
@brief 升級介面（從開始畫面的「升級」按鈕打開）

@verbatim
用升級點數永久提升基礎屬性，結果存在 player.dat，下次進入遊戲時生效。
  血量上限 +1／級、魔力上限 +5／級、基礎攻擊力 +1／級、
  爆擊率 +1%／級、移動速度 +1／級、經驗值加成倍率 +10%／級
每項最多 10 級；從 Lv.n 升到 Lv.n+1 要花 n+1 點（1、2、3……）。
等級不另外存，直接用「目前數值和預設值差多少」算回來。
「重置」：所有屬性回到預設值，花掉的點數全部退回。
@endverbatim
*/
// =============================================================================

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// @brief 升級介面（從開始畫面的「升級」按鈕打開）
	///
	/// 詳細說明見檔案 UpgradeForm.h
	public ref class UpgradeForm : public System::Windows::Forms::Form
	{
	// ==================== 設計工具產生的變數 ====================
	private: System::Windows::Forms::Label^ labelTitle;     ///< 標題「升級」
	private: System::Windows::Forms::Label^ labelPoints;    ///< 剩餘點數
	private: System::Windows::Forms::Label^ labelHp;       ///< 血量上限：名稱和等級
	private: System::Windows::Forms::Button^ buttonHp;     ///< 血量上限：升級按鈕
	private: System::Windows::Forms::Label^ labelSp;       ///< 魔力上限：名稱和等級
	private: System::Windows::Forms::Button^ buttonSp;     ///< 魔力上限：升級按鈕
	private: System::Windows::Forms::Label^ labelAttack;       ///< 基礎攻擊力：名稱和等級
	private: System::Windows::Forms::Button^ buttonAttack;     ///< 基礎攻擊力：升級按鈕
	private: System::Windows::Forms::Label^ labelCrit;       ///< 爆擊率：名稱和等級
	private: System::Windows::Forms::Button^ buttonCrit;     ///< 爆擊率：升級按鈕
	private: System::Windows::Forms::Label^ labelSpeed;       ///< 移動速度：名稱和等級
	private: System::Windows::Forms::Button^ buttonSpeed;     ///< 移動速度：升級按鈕
	private: System::Windows::Forms::Label^ labelExp;       ///< 經驗值加成：名稱和等級
	private: System::Windows::Forms::Button^ buttonExp;     ///< 經驗值加成：升級按鈕
	private: System::Windows::Forms::Button^ buttonBack;     ///< 返回開始畫面
	private: System::Windows::Forms::Button^ buttonReset;    ///< 重置：退回所有點數
	private: System::ComponentModel::IContainer^ components;

	// ==================== 設計工具產生的 InitializeComponent ====================
	private:
#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->labelTitle = (gcnew System::Windows::Forms::Label());
			this->labelPoints = (gcnew System::Windows::Forms::Label());
			this->labelHp = (gcnew System::Windows::Forms::Label());
			this->buttonHp = (gcnew System::Windows::Forms::Button());
			this->labelSp = (gcnew System::Windows::Forms::Label());
			this->buttonSp = (gcnew System::Windows::Forms::Button());
			this->labelAttack = (gcnew System::Windows::Forms::Label());
			this->buttonAttack = (gcnew System::Windows::Forms::Button());
			this->labelCrit = (gcnew System::Windows::Forms::Label());
			this->buttonCrit = (gcnew System::Windows::Forms::Button());
			this->labelSpeed = (gcnew System::Windows::Forms::Label());
			this->buttonSpeed = (gcnew System::Windows::Forms::Button());
			this->labelExp = (gcnew System::Windows::Forms::Label());
			this->buttonExp = (gcnew System::Windows::Forms::Button());
			this->buttonBack = (gcnew System::Windows::Forms::Button());
			this->buttonReset = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// labelTitle
			// 
			this->labelTitle->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 28, System::Drawing::FontStyle::Bold));
			this->labelTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(230)), static_cast<System::Int32>(static_cast<System::Byte>(190)),
				static_cast<System::Int32>(static_cast<System::Byte>(90)));
			this->labelTitle->Location = System::Drawing::Point(0, 30);
			this->labelTitle->Name = L"labelTitle";
			this->labelTitle->Size = System::Drawing::Size(1482, 70);
			this->labelTitle->TabIndex = 0;
			this->labelTitle->Text = L"升級";
			this->labelTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// labelPoints
			// 
			this->labelPoints->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelPoints->ForeColor = System::Drawing::Color::White;
			this->labelPoints->Location = System::Drawing::Point(0, 105);
			this->labelPoints->Name = L"labelPoints";
			this->labelPoints->Size = System::Drawing::Size(1482, 40);
			this->labelPoints->TabIndex = 1;
			this->labelPoints->Text = L"剩餘點數：0";
			this->labelPoints->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// labelHp
			// 
			this->labelHp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelHp->ForeColor = System::Drawing::Color::White;
			this->labelHp->Location = System::Drawing::Point(300, 170);
			this->labelHp->Name = L"labelHp";
			this->labelHp->Size = System::Drawing::Size(580, 50);
			this->labelHp->TabIndex = 2;
			this->labelHp->Text = L"血量上限";
			this->labelHp->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonHp
			// 
			this->buttonHp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->buttonHp->Location = System::Drawing::Point(940, 170);
			this->buttonHp->Name = L"buttonHp";
			this->buttonHp->Size = System::Drawing::Size(240, 50);
			this->buttonHp->TabIndex = 3;
			this->buttonHp->Text = L"升級";
			this->buttonHp->UseVisualStyleBackColor = true;
			this->buttonHp->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonHp_Click);
			// 
			// labelSp
			// 
			this->labelSp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelSp->ForeColor = System::Drawing::Color::White;
			this->labelSp->Location = System::Drawing::Point(300, 240);
			this->labelSp->Name = L"labelSp";
			this->labelSp->Size = System::Drawing::Size(580, 50);
			this->labelSp->TabIndex = 4;
			this->labelSp->Text = L"魔力上限";
			this->labelSp->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonSp
			// 
			this->buttonSp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->buttonSp->Location = System::Drawing::Point(940, 240);
			this->buttonSp->Name = L"buttonSp";
			this->buttonSp->Size = System::Drawing::Size(240, 50);
			this->buttonSp->TabIndex = 5;
			this->buttonSp->Text = L"升級";
			this->buttonSp->UseVisualStyleBackColor = true;
			this->buttonSp->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonSp_Click);
			// 
			// labelAttack
			// 
			this->labelAttack->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelAttack->ForeColor = System::Drawing::Color::White;
			this->labelAttack->Location = System::Drawing::Point(300, 310);
			this->labelAttack->Name = L"labelAttack";
			this->labelAttack->Size = System::Drawing::Size(580, 50);
			this->labelAttack->TabIndex = 6;
			this->labelAttack->Text = L"基礎攻擊力";
			this->labelAttack->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonAttack
			// 
			this->buttonAttack->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->buttonAttack->Location = System::Drawing::Point(940, 310);
			this->buttonAttack->Name = L"buttonAttack";
			this->buttonAttack->Size = System::Drawing::Size(240, 50);
			this->buttonAttack->TabIndex = 7;
			this->buttonAttack->Text = L"升級";
			this->buttonAttack->UseVisualStyleBackColor = true;
			this->buttonAttack->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonAttack_Click);
			// 
			// labelCrit
			// 
			this->labelCrit->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelCrit->ForeColor = System::Drawing::Color::White;
			this->labelCrit->Location = System::Drawing::Point(300, 380);
			this->labelCrit->Name = L"labelCrit";
			this->labelCrit->Size = System::Drawing::Size(580, 50);
			this->labelCrit->TabIndex = 8;
			this->labelCrit->Text = L"爆擊率";
			this->labelCrit->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonCrit
			// 
			this->buttonCrit->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->buttonCrit->Location = System::Drawing::Point(940, 380);
			this->buttonCrit->Name = L"buttonCrit";
			this->buttonCrit->Size = System::Drawing::Size(240, 50);
			this->buttonCrit->TabIndex = 9;
			this->buttonCrit->Text = L"升級";
			this->buttonCrit->UseVisualStyleBackColor = true;
			this->buttonCrit->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonCrit_Click);
			// 
			// labelSpeed
			// 
			this->labelSpeed->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelSpeed->ForeColor = System::Drawing::Color::White;
			this->labelSpeed->Location = System::Drawing::Point(300, 450);
			this->labelSpeed->Name = L"labelSpeed";
			this->labelSpeed->Size = System::Drawing::Size(580, 50);
			this->labelSpeed->TabIndex = 10;
			this->labelSpeed->Text = L"移動速度";
			this->labelSpeed->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonSpeed
			// 
			this->buttonSpeed->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->buttonSpeed->Location = System::Drawing::Point(940, 450);
			this->buttonSpeed->Name = L"buttonSpeed";
			this->buttonSpeed->Size = System::Drawing::Size(240, 50);
			this->buttonSpeed->TabIndex = 11;
			this->buttonSpeed->Text = L"升級";
			this->buttonSpeed->UseVisualStyleBackColor = true;
			this->buttonSpeed->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonSpeed_Click);
			// 
			// labelExp
			// 
			this->labelExp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->labelExp->ForeColor = System::Drawing::Color::White;
			this->labelExp->Location = System::Drawing::Point(300, 520);
			this->labelExp->Name = L"labelExp";
			this->labelExp->Size = System::Drawing::Size(580, 50);
			this->labelExp->TabIndex = 12;
			this->labelExp->Text = L"經驗值加成";
			this->labelExp->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// buttonExp
			// 
			this->buttonExp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->buttonExp->Location = System::Drawing::Point(940, 520);
			this->buttonExp->Name = L"buttonExp";
			this->buttonExp->Size = System::Drawing::Size(240, 50);
			this->buttonExp->TabIndex = 13;
			this->buttonExp->Text = L"升級";
			this->buttonExp->UseVisualStyleBackColor = true;
			this->buttonExp->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonExp_Click);
			// 
			// buttonBack
			// 
			this->buttonBack->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonBack->Location = System::Drawing::Point(621, 620);
			this->buttonBack->Name = L"buttonBack";
			this->buttonBack->Size = System::Drawing::Size(240, 60);
			this->buttonBack->TabIndex = 14;
			this->buttonBack->Text = L"返回";
			this->buttonBack->UseVisualStyleBackColor = true;
			this->buttonBack->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonBack_Click);
			// 
			// buttonReset
			// 
			this->buttonReset->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonReset->Location = System::Drawing::Point(940, 620);
			this->buttonReset->Name = L"buttonReset";
			this->buttonReset->Size = System::Drawing::Size(300, 60);
			this->buttonReset->TabIndex = 15;
			this->buttonReset->Text = L"重置";
			this->buttonReset->UseVisualStyleBackColor = true;
			this->buttonReset->Click += gcnew System::EventHandler(this, &UpgradeForm::buttonReset_Click);
			// 
			// UpgradeForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(18)),
				static_cast<System::Int32>(static_cast<System::Byte>(34)));
			this->ClientSize = System::Drawing::Size(1482, 753);
			this->Controls->Add(this->buttonReset);
			this->Controls->Add(this->buttonBack);
			this->Controls->Add(this->buttonExp);
			this->Controls->Add(this->labelExp);
			this->Controls->Add(this->buttonSpeed);
			this->Controls->Add(this->labelSpeed);
			this->Controls->Add(this->buttonCrit);
			this->Controls->Add(this->labelCrit);
			this->Controls->Add(this->buttonAttack);
			this->Controls->Add(this->labelAttack);
			this->Controls->Add(this->buttonSp);
			this->Controls->Add(this->labelSp);
			this->Controls->Add(this->buttonHp);
			this->Controls->Add(this->labelHp);
			this->Controls->Add(this->labelPoints);
			this->Controls->Add(this->labelTitle);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"UpgradeForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"升級";
			this->ResumeLayout(false);

		}
#pragma endregion

	// ==================== public 變數 ====================
	public:
		static const int MaxLevel = 10;   ///< 每項屬性最多升到幾級

	// ==================== private 變數 ====================
	private:
		PlayerData^ _saveData;   ///< 存檔資料

	// ==================== 建構子 / 解構子 ====================
	public:
		UpgradeForm(void)
		{
			InitializeComponent();
			this->DoubleBuffered = true;   // 雙緩衝，避免閃爍

			_saveData = gcnew PlayerData();
			_saveData->Load();     // 讀 player.dat
			RefreshAll();       // 把目前的等級、點數顯示出來
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~UpgradeForm()
		{
			if (components)
			{
				delete components;
			}
		}

	// ==================== 設計工具產生的方法（事件處理） ====================
	/// @brief 升級血量上限 +1
	private: System::Void buttonHp_Click(System::Object^ sender, System::EventArgs^ e) {
		if (TrySpendPoints(HpLevel()))
		{
			_saveData->MaxHp += 1;
			SaveAndRefresh();
		}
	}

	/// @brief 升級魔力上限 +5
	private: System::Void buttonSp_Click(System::Object^ sender, System::EventArgs^ e) {
		if (TrySpendPoints(SpLevel()))
		{
			_saveData->MaxSp += 5;
			SaveAndRefresh();
		}
	}

	/// @brief 升級基礎攻擊力 +1
	private: System::Void buttonAttack_Click(System::Object^ sender, System::EventArgs^ e) {
		if (TrySpendPoints(AttackLevel()))
		{
			_saveData->BaseAttack += 1;
			SaveAndRefresh();
		}
	}

	/// @brief 升級爆擊率 +1％
	private: System::Void buttonCrit_Click(System::Object^ sender, System::EventArgs^ e) {
		if (TrySpendPoints(CritLevel()))
		{
			_saveData->CritRate += 1;
			SaveAndRefresh();
		}
	}

	/// @brief 升級移動速度 +1
	private: System::Void buttonSpeed_Click(System::Object^ sender, System::EventArgs^ e) {
		if (TrySpendPoints(SpeedLevel()))
		{
			_saveData->MoveSpeed += 1;
			SaveAndRefresh();
		}
	}

	/// @brief 升級經驗值加成倍率 +10％
	private: System::Void buttonExp_Click(System::Object^ sender, System::EventArgs^ e) {
		if (TrySpendPoints(ExpLevel()))
		{
			_saveData->ExpRate += 10;
			SaveAndRefresh();
		}
	}
	/// @brief 返回：關閉升級介面（開始畫面會重新顯示）
	private: System::Void buttonBack_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

	/// @brief 重置：把每項屬性升級花掉的點數加回剩餘點數，屬性全部回到預設值
	private: System::Void buttonReset_Click(System::Object^ sender, System::EventArgs^ e) {
		_saveData->Points += TotalSpentPoints();

		_saveData->MaxHp = PlayerData::DefaultMaxHp;
		_saveData->MaxSp = PlayerData::DefaultMaxSp;
		_saveData->BaseAttack = PlayerData::DefaultBaseAttack;
		_saveData->CritRate = PlayerData::DefaultCritRate;
		_saveData->MoveSpeed = PlayerData::DefaultMoveSpeed;
		_saveData->ExpRate = PlayerData::DefaultExpRate;

		SaveAndRefresh();
	}

	// ==================== private 方法 ====================
	/// @brief 每項屬性目前是第幾級 = (目前數值 - 預設值) / 每級加多少
	private: int HpLevel()
	{
		return _saveData->MaxHp - PlayerData::DefaultMaxHp;
	}

	private: int SpLevel()
	{
		return (_saveData->MaxSp - PlayerData::DefaultMaxSp) / 5;
	}

	private: int AttackLevel()
	{
		return _saveData->BaseAttack - PlayerData::DefaultBaseAttack;
	}

	private: int CritLevel()
	{
		return _saveData->CritRate - PlayerData::DefaultCritRate;
	}

	private: int SpeedLevel()
	{
		return _saveData->MoveSpeed - PlayerData::DefaultMoveSpeed;
	}

	private: int ExpLevel()
	{
		return (_saveData->ExpRate - PlayerData::DefaultExpRate) / 10;
	}

	/// @brief 從 Lv.level 升一級要花的點數：Lv.0 → 1 點、Lv.1 → 2 點……
	private: int UpgradeCost(int level)
	{
		return level + 1;
	}

	/// @brief 從 Lv.0 升到 Lv.level 總共花了幾點：Lv.0 → Lv.1 的費用 + Lv.1 → Lv.2 的費用 + ……
	///
	/// 例如 Lv.3 = 1 + 2 + 3 = 6 點
	private: int SpentPoints(int level)
	{
		int total = 0;
		for (int fromLevel = 0; fromLevel < level; fromLevel++)
		{
			total += UpgradeCost(fromLevel);
		}
		return total;
	}

	/// @brief 六項屬性總共花了幾點（重置時要退回的點數）
	private: int TotalSpentPoints()
	{
		return SpentPoints(HpLevel())
			+ SpentPoints(SpLevel())
			+ SpentPoints(AttackLevel())
			+ SpentPoints(CritLevel())
			+ SpentPoints(SpeedLevel())
			+ SpentPoints(ExpLevel());
	}

	/// @brief 試著付點數升一級：已滿級或點數不夠就回傳 false（不扣點數）
	private: bool TrySpendPoints(int level)
	{
		if (level >= MaxLevel)
		{
			return false;
		}
		if (_saveData->Points < UpgradeCost(level))
		{
			return false;
		}
		_saveData->Points -= UpgradeCost(level);
		return true;
	}

	/// @brief 升級成功後：存檔，並更新畫面
	private: void SaveAndRefresh()
	{
		_saveData->Save();
		RefreshAll();
	}

	/// @brief 依照目前的存檔資料，更新所有文字和按鈕
	private: void RefreshAll()
	{
		labelPoints->Text = L"剩餘點數：" + _saveData->Points;
		UpdateRow(labelHp, buttonHp, L"血量上限", HpLevel(), _saveData->MaxHp.ToString());
		UpdateRow(labelSp, buttonSp, L"魔力上限", SpLevel(), _saveData->MaxSp.ToString());
		UpdateRow(labelAttack, buttonAttack, L"基礎攻擊力", AttackLevel(), _saveData->BaseAttack.ToString());
		UpdateRow(labelCrit, buttonCrit, L"爆擊率", CritLevel(), _saveData->CritRate + L"%");
		UpdateRow(labelSpeed, buttonSpeed, L"移動速度", SpeedLevel(), _saveData->MoveSpeed.ToString());
		UpdateRow(labelExp, buttonExp, L"經驗值加成", ExpLevel(), _saveData->ExpRate + L"%");

		// 重置按鈕：顯示會退回幾點；沒有升級過就不能按
		int spentPoints = TotalSpentPoints();
		buttonReset->Text = L"重置（退回 " + spentPoints + L" 點）";
		buttonReset->Enabled = (spentPoints > 0);
	}

	/// @brief 更新一列：「名稱  Lv.3 / 10（目前 8）」＋「升級（4 點）」按鈕
	private: void UpdateRow(Label^ label, Button^ button, String^ name, int level, String^ value)
	{
		label->Text = name + L"  Lv." + level + L" / " + MaxLevel + L"（目前 " + value + L"）";

		if (level >= MaxLevel)
		{
			button->Text = L"已滿級";
			button->Enabled = false;
		}
		else
		{
			button->Text = L"升級（" + UpgradeCost(level) + L" 點）";
			button->Enabled = (_saveData->Points >= UpgradeCost(level));   // 點數不夠就不能按
		}
	}
	};
}
