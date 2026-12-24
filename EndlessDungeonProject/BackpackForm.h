#pragma once
#include "Player.h"   // 背包裡的武器、帶在身上的武器都在 Player 裡
// =============================================================================
/**
@file BackpackForm.h
@brief 背包（遊戲中按右上角「背包」打開）

@verbatim
列出玩家擁有的所有武器，勾選最多兩把帶在身上；按「確定」才會套用，「取消」不改。
遊戲中按滑鼠左鍵攻擊、按 Tab 在這兩把之間切換。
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

	/// @brief 背包（遊戲中按右上角「背包」打開）
	///
	/// 詳細說明見檔案 BackpackForm.h
	public ref class BackpackForm : public System::Windows::Forms::Form
	{
	// ==================== 設計工具產生的變數 ====================
	private: System::Windows::Forms::Label^ labelTitle;                  ///< 標題「背包」
	private: System::Windows::Forms::Label^ labelHint;                   ///< 說明文字
	private: System::Windows::Forms::CheckedListBox^ checkedListWeapons; ///< 武器列表（可勾選）
	private: System::Windows::Forms::Button^ buttonOk;                   ///< 確定
	private: System::Windows::Forms::Button^ buttonCancel;               ///< 取消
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
			this->labelHint = (gcnew System::Windows::Forms::Label());
			this->checkedListWeapons = (gcnew System::Windows::Forms::CheckedListBox());
			this->buttonOk = (gcnew System::Windows::Forms::Button());
			this->buttonCancel = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			//
			// labelTitle
			//
			this->labelTitle->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 28, System::Drawing::FontStyle::Bold));
			this->labelTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(230)), static_cast<System::Int32>(static_cast<System::Byte>(190)),
				static_cast<System::Int32>(static_cast<System::Byte>(80)));
			this->labelTitle->Location = System::Drawing::Point(0, 30);
			this->labelTitle->Name = L"labelTitle";
			this->labelTitle->Size = System::Drawing::Size(1482, 70);
			this->labelTitle->TabIndex = 0;
			this->labelTitle->Text = L"背包";
			this->labelTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			//
			// labelHint
			//
			this->labelHint->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 14));
			this->labelHint->ForeColor = System::Drawing::Color::White;
			this->labelHint->Location = System::Drawing::Point(0, 105);
			this->labelHint->Name = L"labelHint";
			this->labelHint->Size = System::Drawing::Size(1482, 40);
			this->labelHint->TabIndex = 1;
			this->labelHint->Text = L"勾選要帶在身上的武器（最多兩把）。遊戲中左鍵攻擊、Tab 切換、Q 打開背包";
			this->labelHint->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			//
			// checkedListWeapons
			//
			this->checkedListWeapons->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(40)), static_cast<System::Int32>(static_cast<System::Byte>(32)),
				static_cast<System::Int32>(static_cast<System::Byte>(56)));
			this->checkedListWeapons->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->checkedListWeapons->CheckOnClick = true;
			this->checkedListWeapons->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->checkedListWeapons->ForeColor = System::Drawing::Color::White;
			this->checkedListWeapons->Location = System::Drawing::Point(300, 170);
			this->checkedListWeapons->Name = L"checkedListWeapons";
			this->checkedListWeapons->Size = System::Drawing::Size(882, 420);
			this->checkedListWeapons->TabIndex = 2;
			this->checkedListWeapons->ItemCheck += gcnew System::Windows::Forms::ItemCheckEventHandler(this, &BackpackForm::checkedListWeapons_ItemCheck);
			//
			// buttonOk
			//
			this->buttonOk->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonOk->Location = System::Drawing::Point(481, 620);
			this->buttonOk->Name = L"buttonOk";
			this->buttonOk->Size = System::Drawing::Size(240, 60);
			this->buttonOk->TabIndex = 3;
			this->buttonOk->Text = L"確定";
			this->buttonOk->UseVisualStyleBackColor = true;
			this->buttonOk->Click += gcnew System::EventHandler(this, &BackpackForm::buttonOk_Click);
			//
			// buttonCancel
			//
			this->buttonCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->buttonCancel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonCancel->Location = System::Drawing::Point(761, 620);
			this->buttonCancel->Name = L"buttonCancel";
			this->buttonCancel->Size = System::Drawing::Size(240, 60);
			this->buttonCancel->TabIndex = 4;
			this->buttonCancel->Text = L"取消";
			this->buttonCancel->UseVisualStyleBackColor = true;
			//
			// BackpackForm
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(18)),
				static_cast<System::Int32>(static_cast<System::Byte>(34)));
			this->CancelButton = this->buttonCancel;
			this->ClientSize = System::Drawing::Size(1482, 753);
			this->Controls->Add(this->buttonCancel);
			this->Controls->Add(this->buttonOk);
			this->Controls->Add(this->checkedListWeapons);
			this->Controls->Add(this->labelHint);
			this->Controls->Add(this->labelTitle);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"BackpackForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"背包";
			this->ResumeLayout(false);

		}
#pragma endregion

	// ==================== private 變數 ====================
	private:
		Player^ _player;   ///< 要設定武器的玩家

	// ==================== 建構子 / 解構子 ====================
	public:
		/// @brief player = 遊戲中的玩家（GameController::MainPlayer）
		BackpackForm(Player^ player)
		{
			InitializeComponent();
			_player = player;

			// 列出背包裡的每一把武器；身上帶著的先打勾
			// （列表的第 i 行 = _player->Weapons[i]，確定時用同一個順序找回武器）
			for each (Weapon^ weapon in _player->Weapons)
			{
				int index = checkedListWeapons->Items->Add(WeaponText(weapon));
				bool equipped = (weapon == _player->EquippedWeapons[0] || weapon == _player->EquippedWeapons[1]);
				checkedListWeapons->SetItemChecked(index, equipped);
			}
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~BackpackForm()
		{
			if (components)
			{
				delete components;
			}
		}

	// ==================== 設計工具產生的方法（事件處理） ====================
	/// @brief 勾選之前會先觸發這裡：已經勾了兩把，就不讓再勾第三把
	///
	/// （ItemCheck 發生在勾選「生效之前」，所以 CheckedItems 還不包含這次要勾的那一把）
	private: System::Void checkedListWeapons_ItemCheck(System::Object^ sender, System::Windows::Forms::ItemCheckEventArgs^ e) {
		if (e->NewValue == CheckState::Checked && checkedListWeapons->CheckedItems->Count >= 2)
		{
			e->NewValue = CheckState::Unchecked;
		}
	}

	/// @brief 確定：把勾選的武器（最多兩把）帶在身上，關閉背包
	private: System::Void buttonOk_Click(System::Object^ sender, System::EventArgs^ e) {
		Weapon^ first = nullptr;
		Weapon^ second = nullptr;
		for each (int index in checkedListWeapons->CheckedIndices)
		{
			Weapon^ weapon = _player->Weapons[index];
			if (first == nullptr)
			{
				first = weapon;
			}
			else
			{
				second = weapon;
			}
		}
		_player->EquipWeapons(first, second);
		this->Close();
	}

	// ==================== private 方法 ====================
	/// @brief 列表上一行的文字：「生鏽的劍　Lv.1　近戰　攻擊 3　冷卻 0.45 秒」（法杖多顯示耗 SP）
	private: String^ WeaponText(Weapon^ weapon)
	{
		double cooldownSeconds = weapon->CooldownTicks * 0.015;   // 1 Tick = 15ms
		String^ text = weapon->DisplayName
			+ L"　Lv." + weapon->Tier
			+ L"　" + weapon->TypeText()
			+ L"　攻擊 " + weapon->Attack
			+ L"　冷卻 " + cooldownSeconds.ToString("0.00") + L" 秒";
		if (weapon->SpCost > 0)
		{
			text = text + L"　耗 SP " + weapon->SpCost;
		}
		return text;
	}
	};
}
