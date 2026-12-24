#pragma once
#include "GameForm.h"   // 遊戲本體的表單（按「開始遊戲」時打開）
#include "UpgradeForm.h" // 升級介面的表單（按「升級」時打開）

namespace CppCLRWinFormsProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// @brief 開始畫面（主選單）
	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		Form1(void)
		{
			InitializeComponent();

			// 設置雙緩衝
			this->DoubleBuffered = true;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~Form1()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Timer^ timer1;
	private: System::Windows::Forms::Label^ labelTitle; ///< 遊戲名稱 label
	private: System::Windows::Forms::Button^ buttonStart; ///< 開始遊戲按鈕
	private: System::Windows::Forms::Button^ buttonUpgrade; ///< 升級按鈕
	private: System::Windows::Forms::Button^ buttonDemo; ///< 右下角：展示按鈕（固定 10 間房間、全武器全技能、不存檔）

	protected:
	private: System::ComponentModel::IContainer^ components;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->labelTitle = (gcnew System::Windows::Forms::Label());
			this->buttonStart = (gcnew System::Windows::Forms::Button());
			this->buttonUpgrade = (gcnew System::Windows::Forms::Button());
			this->buttonDemo = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// timer1
			// 
			this->timer1->Tick += gcnew System::EventHandler(this, &Form1::timer1_Tick);
			// 
			// labelTitle
			// 
			this->labelTitle->BackColor = System::Drawing::Color::Transparent;
			this->labelTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 48, System::Drawing::FontStyle::Bold));
			this->labelTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(230)), static_cast<System::Int32>(static_cast<System::Byte>(190)),
				static_cast<System::Int32>(static_cast<System::Byte>(90)));
			this->labelTitle->Location = System::Drawing::Point(0, 150);
			this->labelTitle->Name = L"labelTitle";
			this->labelTitle->Size = System::Drawing::Size(1500, 120);
			this->labelTitle->TabIndex = 0;
			this->labelTitle->Text = L"Endless Dungeon";
			this->labelTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->labelTitle->Click += gcnew System::EventHandler(this, &Form1::labelTitle_Click);
			// 
			// buttonStart
			// 
			this->buttonStart->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonStart->Location = System::Drawing::Point(630, 400);
			this->buttonStart->Name = L"buttonStart";
			this->buttonStart->Size = System::Drawing::Size(240, 60);
			this->buttonStart->TabIndex = 1;
			this->buttonStart->Text = L"開始遊戲";
			this->buttonStart->UseVisualStyleBackColor = true;
			this->buttonStart->Click += gcnew System::EventHandler(this, &Form1::buttonStart_Click);
			// 
			// buttonUpgrade
			// 
			this->buttonUpgrade->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonUpgrade->Location = System::Drawing::Point(630, 480);
			this->buttonUpgrade->Name = L"buttonUpgrade";
			this->buttonUpgrade->Size = System::Drawing::Size(240, 60);
			this->buttonUpgrade->TabIndex = 2;
			this->buttonUpgrade->Text = L"升級";
			this->buttonUpgrade->UseVisualStyleBackColor = true;
			this->buttonUpgrade->Click += gcnew System::EventHandler(this, &Form1::buttonUpgrade_Click);
			//
			// buttonDemo
			//
			this->buttonDemo->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 11));
			this->buttonDemo->Location = System::Drawing::Point(1362, 693);
			this->buttonDemo->Name = L"buttonDemo";
			this->buttonDemo->Size = System::Drawing::Size(100, 40);
			this->buttonDemo->TabIndex = 3;
			this->buttonDemo->Text = L"展示";
			this->buttonDemo->UseVisualStyleBackColor = true;
			this->buttonDemo->Click += gcnew System::EventHandler(this, &Form1::buttonDemo_Click);
			//
			// Form1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1482, 753);
			this->Controls->Add(this->buttonDemo);
			this->Controls->Add(this->buttonUpgrade);
			this->Controls->Add(this->buttonStart);
			this->Controls->Add(this->labelTitle);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"Form1";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Form1";
			this->Load += gcnew System::EventHandler(this, &Form1::Form1_Load);
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form1::Form1_Paint);
			this->ResumeLayout(false);

		}
#pragma endregion
	
	private: System::Void Form1_Load(System::Object^ sender, System::EventArgs^ e) {}

	
	private: System::Void Form1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		// 背景：由上（深紫）到下（接近黑）的漸層
		Drawing2D::LinearGradientBrush^ bg = gcnew Drawing2D::LinearGradientBrush(
			// 參數：要塗的範圍、起點顏色、終點顏色、方向角度（90 度 = 由上往下）
			// ClientRectangle 就是元件區域的矩形 x,y,w,h
			this->ClientRectangle, Color::FromArgb(30, 20, 45), Color::FromArgb(8, 6, 12), 90.0f 
		);
		e->Graphics->FillRectangle(bg, this->ClientRectangle); // 填滿整個背景
		delete bg; // 釋放筆刷
	}

	/// @brief 開始遊戲：隱藏開始介面 → 打開遊戲表單 → 遊戲表單關閉後再顯示開始介面
	private: System::Void buttonStart_Click(System::Object^ sender, System::EventArgs^ e) {
		EndlessDungeonProject::GameForm^ game = gcnew EndlessDungeonProject::GameForm();
		this->Hide(); // 隱藏主表單
		game->ShowDialog(this); // 開啟遊戲表單 (程式停在這行，直到遊戲表單關閉)
		delete game; // 遊戲表單被關閉時，刪除表單物件，釋放記憶體。
		this->Show(); // 顯示主表單
	}

	/// @brief 升級：和開始遊戲一樣，隱藏開始介面 → 打開升級表單 → 關閉後再顯示開始介面
	private: System::Void buttonUpgrade_Click(System::Object^ sender, System::EventArgs^ e) {
		EndlessDungeonProject::UpgradeForm^ upgrade = gcnew EndlessDungeonProject::UpgradeForm();
		this->Hide();
		upgrade->ShowDialog(this);
		delete upgrade;
		this->Show();
	}

	/// @brief 展示：和開始遊戲一樣，只是在打開前先切成展示模式（固定 10 間房間、全武器全技能、不存檔）
	private: System::Void buttonDemo_Click(System::Object^ sender, System::EventArgs^ e) {
		EndlessDungeonProject::GameForm^ game = gcnew EndlessDungeonProject::GameForm();
		game->StartDemoMode();
		this->Hide();
		game->ShowDialog(this);
		delete game;
		this->Show();
	}

	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
		this->Invalidate();
	}

	private: System::Void labelTitle_Click(System::Object^ sender, System::EventArgs^ e) {}
};
}
