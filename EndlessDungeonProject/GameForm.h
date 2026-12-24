#pragma once
#include "GameController.h"  // 遊戲控制器（裡面有玩家和地圖）
#include "BackpackForm.h"    // 背包（選要帶在身上的武器）

namespace EndlessDungeonProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// @brief 遊戲畫面
	public ref class GameForm : public System::Windows::Forms::Form
	{
	// ==================== 設計工具產生的變數 ====================
	private: System::Windows::Forms::Timer^ timer1;
	private: System::Windows::Forms::Button^ buttonPause;    ///< 右上角：暫停
	private: System::Windows::Forms::Button^ buttonBackpack; ///< 右上角：背包
	private: System::Windows::Forms::Button^ buttonResume;   ///< 暫停選單：繼續
	private: System::Windows::Forms::Button^ buttonSettle;   ///< 暫停選單：結算並回到主畫面
	private: System::Windows::Forms::Button^ buttonBackToMenu; ///< 結算畫面：回到主畫面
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
			this->components = (gcnew System::ComponentModel::Container());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->buttonPause = (gcnew System::Windows::Forms::Button());
			this->buttonBackpack = (gcnew System::Windows::Forms::Button());
			this->buttonResume = (gcnew System::Windows::Forms::Button());
			this->buttonSettle = (gcnew System::Windows::Forms::Button());
			this->buttonBackToMenu = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			//
			// timer1
			//
			this->timer1->Enabled = true;
			this->timer1->Interval = 15;
			this->timer1->Tick += gcnew System::EventHandler(this, &GameForm::timer1_Tick);
			//
			// buttonPause
			//
			this->buttonPause->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 10));
			this->buttonPause->Location = System::Drawing::Point(1352, 10);
			this->buttonPause->Name = L"buttonPause";
			this->buttonPause->Size = System::Drawing::Size(120, 36);
			this->buttonPause->TabIndex = 0;
			this->buttonPause->TabStop = false;
			this->buttonPause->Text = L"暫停 (Esc)";
			this->buttonPause->UseVisualStyleBackColor = true;
			this->buttonPause->Click += gcnew System::EventHandler(this, &GameForm::buttonPause_Click);
			// 
			// buttonBackpack
			// 
			this->buttonBackpack->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 10));
			this->buttonBackpack->Location = System::Drawing::Point(1222, 10);
			this->buttonBackpack->Name = L"buttonBackpack";
			this->buttonBackpack->Size = System::Drawing::Size(120, 36);
			this->buttonBackpack->TabIndex = 3;
			this->buttonBackpack->TabStop = false;
			this->buttonBackpack->Text = L"背包 (Q)";
			this->buttonBackpack->UseVisualStyleBackColor = true;
			this->buttonBackpack->Click += gcnew System::EventHandler(this, &GameForm::buttonBackpack_Click);
			//
			// buttonResume
			//
			this->buttonResume->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonResume->Location = System::Drawing::Point(591, 330);
			this->buttonResume->Name = L"buttonResume";
			this->buttonResume->Size = System::Drawing::Size(300, 60);
			this->buttonResume->TabIndex = 1;
			this->buttonResume->TabStop = false;
			this->buttonResume->Text = L"繼續";
			this->buttonResume->UseVisualStyleBackColor = true;
			this->buttonResume->Visible = false;
			this->buttonResume->Click += gcnew System::EventHandler(this, &GameForm::buttonResume_Click);
			//
			// buttonSettle
			//
			this->buttonSettle->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonSettle->Location = System::Drawing::Point(591, 410);
			this->buttonSettle->Name = L"buttonSettle";
			this->buttonSettle->Size = System::Drawing::Size(300, 60);
			this->buttonSettle->TabIndex = 2;
			this->buttonSettle->TabStop = false;
			this->buttonSettle->Text = L"結算並回到主畫面";
			this->buttonSettle->UseVisualStyleBackColor = true;
			this->buttonSettle->Visible = false;
			this->buttonSettle->Click += gcnew System::EventHandler(this, &GameForm::buttonSettle_Click);
			//
			// buttonBackToMenu
			//
			this->buttonBackToMenu->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei", 16));
			this->buttonBackToMenu->Location = System::Drawing::Point(591, 580);
			this->buttonBackToMenu->Name = L"buttonBackToMenu";
			this->buttonBackToMenu->Size = System::Drawing::Size(300, 60);
			this->buttonBackToMenu->TabIndex = 4;
			this->buttonBackToMenu->TabStop = false;
			this->buttonBackToMenu->Text = L"回到主畫面 (Enter)";
			this->buttonBackToMenu->UseVisualStyleBackColor = true;
			this->buttonBackToMenu->Visible = false;
			this->buttonBackToMenu->Click += gcnew System::EventHandler(this, &GameForm::buttonBackToMenu_Click);
			//
			// GameForm
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(14)), static_cast<System::Int32>(static_cast<System::Byte>(11)),
				static_cast<System::Int32>(static_cast<System::Byte>(18)));
			this->ClientSize = System::Drawing::Size(1482, 753);
			this->Controls->Add(this->buttonBackToMenu);
			this->Controls->Add(this->buttonSettle);
			this->Controls->Add(this->buttonResume);
			this->Controls->Add(this->buttonPause);
			this->Controls->Add(this->buttonBackpack);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->KeyPreview = true;
			this->MaximizeBox = false;
			this->Name = L"GameForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Endless Dungeon";
			this->Load += gcnew System::EventHandler(this, &GameForm::GameForm_Load);
			this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &GameForm::GameForm_Paint);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &GameForm::GameForm_KeyDown);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &GameForm::GameForm_KeyUp);
			this->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &GameForm::GameForm_MouseDown);
			this->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &GameForm::GameForm_MouseUp);
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &GameForm::GameForm_FormClosing);
			this->ResumeLayout(false);

		}
#pragma endregion

	// ==================== private 變數 ====================
	private:
		GameController^ _controller;                  ///< 遊戲控制器：玩家、地圖都在裡面
		bool _keyUp, _keyDown, _keyLeft, _keyRight;   ///< W A S D 目前是否按著（上、下、左、右）
		bool _mouseLeftHeld;                          ///< 滑鼠左鍵（攻擊）目前是否按著
		bool _useSkillRequested;                      ///< 滑鼠右鍵按了一下（施放技能），下次 Tick 交給遊戲控制器後清掉
		array<Skill^>^ _skillChoices;                 ///< 升級選單的 3 個技能（nullptr = 沒有在選）
		bool _isPaused;                               ///< 是否暫停中
		bool _isSettled;                              ///< 是否已經結算過（結算按鈕和關視窗都會結算，只能算一次）
		bool _isDead;                                 ///< 玩家是否已經倒下（HP 歸零）
		System::Drawing::Font^ _hudFont;              ///< 左上角狀態列的字型
		System::Drawing::Font^ _pauseFont;            ///< 暫停畫面「暫停」兩個字的字型（結算畫面的標題也用它）
		System::Drawing::Font^ _resultFont;           ///< 結算畫面每一行資訊的字型
		System::Drawing::Font^ _noteFont;             ///< 結算畫面最下面小字說明的字型
		int _gainedPoints;                            ///< 結算：這次拿到幾點（> 0 代表突破了歷史最高等級）
		int _historyMaxLevel;                         ///< 結算：結算後的歷史最高等級
		bool _isDemoMode;                             ///< 是否是展示模式（主選單「展示」按鈕開的）：結算時不存檔
		static const int ResultPanelWidth = 520;      ///< 結算畫面中間面板的寬
		static const int ResultPanelHeight = 230;     ///< 結算畫面中間面板的高（4 行）
		static const int ResultPanelTop = 160;        ///< 結算畫面中間面板的上緣（y 座標）
		static const int SkillCardWidth = 300;        ///< 升級選單每張技能卡的寬
		static const int SkillCardHeight = 190;       ///< 升級選單每張技能卡的高
		static const int SkillCardGap = 30;           ///< 技能卡之間的間隔
		static const int SkillCardTop = 210;          ///< 技能卡的上緣（y 座標）

	// ==================== 建構子 / 解構子 ====================
	public:
		GameForm(void)
		{
			InitializeComponent();
			this->DoubleBuffered = true;   // 雙緩衝，避免閃爍

			_controller = gcnew GameController();
			_isPaused = false;
			_isSettled = false;
			_isDead = false;
			_isDemoMode = false;
			_useSkillRequested = false;
			_skillChoices = nullptr;
			this->MouseWheel += gcnew System::Windows::Forms::MouseEventHandler(this, &GameForm::GameForm_MouseWheel);   // 滾輪：切換技能
			_hudFont = gcnew System::Drawing::Font(L"Microsoft JhengHei", 10, FontStyle::Bold);
			_pauseFont = gcnew System::Drawing::Font(L"Microsoft JhengHei", 36, FontStyle::Bold);
			_resultFont = gcnew System::Drawing::Font(L"Microsoft JhengHei", 18, FontStyle::Bold);
			_noteFont = gcnew System::Drawing::Font(L"Microsoft JhengHei", 11);
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~GameForm()
		{
			if (components)
			{
				delete components;
			}
		}

	// ==================== public 方法 ====================
	/// @brief 切換成展示模式（Form1 的「展示」按鈕在 ShowDialog 之前呼叫）：
	///
	/// 固定 10 間房間的地圖、所有武器和技能、HP / SP 99999；結算時不存檔
	public: void StartDemoMode()
	{
		_isDemoMode = true;
		_controller->SetupDemo();
	}

	// ==================== 設計工具產生的方法（事件處理） ====================
	/// @brief 每 15ms：遊戲控制器更新一次（玩家移動、房間、地刺、寶箱、產生房間……），再要求重畫
	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
		// 滑鼠位置：Cursor::Position 是整個螢幕的座標，PointToClient 換成表單裡的座標，再換成世界座標
		Point mouseClient = this->PointToClient(System::Windows::Forms::Cursor::Position);
		Vector2d^ mouseWorld = _controller->ScreenToWorld(mouseClient.X, mouseClient.Y, this->ClientSize.Width, this->ClientSize.Height);

		_controller->Update(_keyUp, _keyDown, _keyLeft, _keyRight, _mouseLeftHeld, _useSkillRequested, mouseWorld, this->ClientSize.Width, this->ClientSize.Height);
		_useSkillRequested = false;   // 右鍵按一下只施放一次
		this->Invalidate();

		// HP 歸零：遊戲結束 → 顯示「你倒下了」結算畫面
		if (_controller->MainPlayer->IsDead())
		{
			GameOver();
			return;
		}

		// 升級了：暫停，跳出技能選單
		if (_controller->MainPlayer->PendingSkillChoices > 0)
		{
			ShowSkillChoices();
		}
	}

	/// @brief 繪圖：遊戲畫面 → 左上角狀態列 →（結算後）結算畫面 /（暫停中）半透明遮罩和「暫停」
	private: System::Void GameForm_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		_controller->Draw(e->Graphics, this->ClientSize.Width, this->ClientSize.Height);
		DrawHud(e->Graphics);
		_controller->DrawMinimap(e->Graphics, this->ClientSize.Width - 230, 50, 220, 160);   // 右上角，按鈕下面
		if (_isSettled)
		{
			DrawResultScreen(e->Graphics);
		}
		else if (_skillChoices != nullptr)
		{
			DrawSkillChoices(e->Graphics);
		}
		else if (_isPaused)
		{
			DrawPauseOverlay(e->Graphics);
		}
	}

	/// @brief 按下 / 放開 W A S D（W 上、S 下、A 左、D 右）：只記錄狀態，真正的移動在 timer1_Tick 裡做
	///
	/// Q：打開背包  
	/// Esc：暫停 / 繼續  
	/// 結算畫面：Enter / Esc 回到主畫面  
	/// （KeyPreview = true：就算按鈕拿到焦點，按鍵也會先送到表單這裡）
	private: System::Void GameForm_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		// 結算畫面：只接受 Enter / Esc（回到主畫面）
		if (_isSettled)
		{
			if (e->KeyCode == Keys::Enter || e->KeyCode == Keys::Escape)
			{
				this->Close();
			}
			return;
		}
		// 升級選單：只接受 1 / 2 / 3（上排數字鍵或右邊的數字鍵）
		if (_skillChoices != nullptr)
		{
			if (e->KeyCode == Keys::D1 || e->KeyCode == Keys::NumPad1)
			{
				ChooseSkill(0);
			}
			if (e->KeyCode == Keys::D2 || e->KeyCode == Keys::NumPad2)
			{
				ChooseSkill(1);
			}
			if (e->KeyCode == Keys::D3 || e->KeyCode == Keys::NumPad3)
			{
				ChooseSkill(2);
			}
			return;
		}
		if (e->KeyCode == Keys::Escape)
		{
			if (_isPaused)
			{
				ResumeGame();
			}
			else
			{
				PauseGame();
			}
			return;
		}
		if (_isPaused)   // 暫停中只接受 Esc
		{
			return;
		}
		if (e->KeyCode == Keys::W)
		{
			_keyUp = true;
		}
		if (e->KeyCode == Keys::S)
		{
			_keyDown = true;
		}
		if (e->KeyCode == Keys::A)
		{
			_keyLeft = true;
		}
		if (e->KeyCode == Keys::D)
		{
			_keyRight = true;
		}
		if (e->KeyCode == Keys::Q)
		{
			OpenBackpack();
			return;
		}
	}

	private: System::Void GameForm_KeyUp(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
		if (e->KeyCode == Keys::W)
		{
			_keyUp = false;
		}
		if (e->KeyCode == Keys::S)
		{
			_keyDown = false;
		}
		if (e->KeyCode == Keys::A)
		{
			_keyLeft = false;
		}
		if (e->KeyCode == Keys::D)
		{
			_keyRight = false;
		}
	}

	private: System::Void GameForm_Load(System::Object^ sender, System::EventArgs^ e) {}

	/// @brief 右上角「暫停」
	private: System::Void buttonPause_Click(System::Object^ sender, System::EventArgs^ e) {
		PauseGame();
	}

	/// @brief 按下 / 放開滑鼠左鍵：攻擊（按住會照武器冷卻一直攻擊，真正的攻擊在 timer1_Tick 裡做）
	///
	/// 按下滑鼠右鍵：施放技能（按一下施放一次）  
	/// 升級選單開著時：左鍵點技能卡 = 選那個技能  
	/// （點在按鈕上時是按鈕收到，表單不會收到，所以按暫停、背包不會順便攻擊）
	private: System::Void GameForm_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (_skillChoices != nullptr)
		{
			for (int index = 0; index < _skillChoices->Length; index++)
			{
				if (e->Button == System::Windows::Forms::MouseButtons::Left && SkillCardRect(index).Contains(e->Location))
				{
					ChooseSkill(index);
					return;
				}
			}
			return;
		}
		if (_isPaused || _isSettled)
		{
			return;
		}
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			_mouseLeftHeld = true;
		}
		if (e->Button == System::Windows::Forms::MouseButtons::Right)
		{
			_useSkillRequested = true;
		}
	}

	/// @brief 滾輪：切換主動技能（往上滾 = 上一個、往下滾 = 下一個）
	private: System::Void GameForm_MouseWheel(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (_isPaused || _isSettled || _skillChoices != nullptr)
		{
			return;
		}
		if (e->Delta > 0)
		{
			_controller->MainPlayer->SwitchSkill(-1);
		}
		if (e->Delta < 0)
		{
			_controller->MainPlayer->SwitchSkill(1);
		}
	}

	private: System::Void GameForm_MouseUp(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			_mouseLeftHeld = false;
		}
	}

	/// @brief Tab：切換武器
	///
	/// Tab 平常是 WinForms 用來「換到下一個按鈕」的鍵，不會送到 KeyDown，  
	/// 所以要改寫 ProcessCmdKey（按鍵送給按鈕之前會先經過這裡）自己攔下來
	protected: virtual bool ProcessCmdKey(Message% msg, Keys keyData) override
	{
		if (keyData == Keys::Tab)
		{
			// 按住不放時系統會一直重複送同一個按鍵；lParam 的第 30 個位元 = 1 代表「這是重複送的」，不切換
			bool isRepeat = ((msg.LParam.ToInt64() >> 30) & 1) == 1;
			if (!isRepeat && !_isPaused && !_isSettled && _skillChoices == nullptr)
			{
				_controller->MainPlayer->SwitchWeapon();
			}
			return true;   // 回傳 true = 這個按鍵處理完了，不要再拿去換焦點
		}
		return Form::ProcessCmdKey(msg, keyData);
	}

	/// @brief 右上角「背包」（和 Q 鍵一樣）
	private: System::Void buttonBackpack_Click(System::Object^ sender, System::EventArgs^ e) {
		OpenBackpack();
	}

	/// @brief 打開背包：遊戲先停下來，選完武器關掉之後繼續
	///
	/// （背包開著時計時器還是會跑，所以要自己停、自己開）
	private: void OpenBackpack()
	{
		timer1->Stop();
		ClearKeys();

		BackpackForm^ backpack = gcnew BackpackForm(_controller->MainPlayer);
		backpack->ShowDialog(this);   // 程式停在這行，直到背包關閉
		delete backpack;

		this->ActiveControl = nullptr;   // 焦點還給表單
		this->Invalidate();
		timer1->Start();
	}

	/// @brief 暫停選單「繼續」
	private: System::Void buttonResume_Click(System::Object^ sender, System::EventArgs^ e) {
		ResumeGame();
	}

	/// @brief 暫停選單「結算並回到主畫面」：顯示結算畫面
	private: System::Void buttonSettle_Click(System::Object^ sender, System::EventArgs^ e) {
		SettleAndShowResult();
	}

	/// @brief 結算畫面「回到主畫面」：關閉遊戲表單（Form1 會再顯示出來）
	private: System::Void buttonBackToMenu_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}

	/// @brief 表單要關閉時（視窗右上角的 X、Alt+F4、回到主畫面）：
	///
	/// 還沒結算 → 先不要關（e->Cancel = true），改成顯示結算畫面，看完按「回到主畫面」才真的關  
	/// 已經結算 → 照常關閉
	private: System::Void GameForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
		if (!_isSettled)
		{
			e->Cancel = true;
			SettleAndShowResult();
		}
	}

	// ==================== private 方法 ====================
	/// @brief 暫停：停止計時器（遊戲不再更新），顯示暫停選單
	private: void PauseGame()
	{
		_isPaused = true;
		timer1->Stop();
		ClearKeys();
		buttonPause->Visible = false;
		buttonBackpack->Visible = false;
		buttonResume->Visible = true;
		buttonSettle->Visible = true;
		this->Invalidate();   // 計時器停了，要自己叫它重畫一次，才會畫出暫停遮罩
	}

	/// @brief 繼續：隱藏暫停選單，重新啟動計時器
	private: void ResumeGame()
	{
		_isPaused = false;
		ClearKeys();   // 暫停期間放開的鍵可能沒收到，全部當作放開，避免角色自己一直走
		buttonPause->Visible = true;
		buttonBackpack->Visible = true;
		buttonResume->Visible = false;
		buttonSettle->Visible = false;
		this->ActiveControl = nullptr;   // 焦點還給表單
		timer1->Start();
	}

	/// @brief 結算並顯示結算畫面（只會做一次）：停止遊戲、算點數存檔、記下要顯示的數字、換成結算畫面的按鈕
	private: void SettleAndShowResult()
	{
		if (_isSettled)
		{
			return;
		}
		_isSettled = true;
		timer1->Stop();   // 結算畫面時遊戲不要繼續跑
		ClearKeys();

		// 展示模式不存檔：不拿點數、不改歷史最高等級
		if (_isDemoMode)
		{
			_gainedPoints = 0;
		}
		else
		{
			_gainedPoints = _controller->Settle();
		}

		// 結算後的歷史最高等級（存檔裡的）
		PlayerData^ saveData = gcnew PlayerData();
		saveData->Load();
		_historyMaxLevel = saveData->MaxLevelReached;

		// 其他按鈕都藏起來，只留「回到主畫面」
		buttonPause->Visible = false;
		buttonBackpack->Visible = false;
		buttonResume->Visible = false;
		buttonSettle->Visible = false;
		buttonBackToMenu->Visible = true;

		// 按鈕放在面板下面、水平置中
		// （設計工具裡設的位置會被 AutoScale 縮放，和自己畫的面板對不齊，所以在這裡用程式重新擺）
		buttonBackToMenu->Left = (this->ClientSize.Width - buttonBackToMenu->Width) / 2;
		buttonBackToMenu->Top = ResultPanelTop + ResultPanelHeight + 60;
		this->ActiveControl = nullptr;   // 焦點留在表單，Enter / Esc 才會進 KeyDown
		this->Invalidate();              // 計時器停了，要自己叫它重畫，結算畫面才會出現
	}

	/// @brief 升級：遊戲停下來，抽 3 個技能顯示在畫面上（右上角按鈕先藏起來，避免按背包又讓遊戲開始跑）
	private: void ShowSkillChoices()
	{
		timer1->Stop();
		ClearKeys();
		_skillChoices = _controller->MainPlayer->RollSkillChoices();
		buttonPause->Visible = false;
		buttonBackpack->Visible = false;
		this->Invalidate();   // 計時器停了，要自己叫它重畫，選單才會出現
	}

	/// @brief 選了第 index 個技能：學會它；如果一次升了好幾級，再抽下一組；都選完了就繼續遊戲
	private: void ChooseSkill(int index)
	{
		if (index >= _skillChoices->Length)
		{
			return;
		}
		Player^ player = _controller->MainPlayer;
		player->LearnSkill(_skillChoices[index]);
		if (player->PendingSkillChoices > 0)
		{
			_skillChoices = player->RollSkillChoices();
			this->Invalidate();
			return;
		}
		_skillChoices = nullptr;
		buttonPause->Visible = true;
		buttonBackpack->Visible = true;
		this->ActiveControl = nullptr;   // 焦點還給表單
		timer1->Start();
	}

	/// @brief 第 index 張技能卡的位置：3 張排一排、水平置中
	private: Rectangle SkillCardRect(int index)
	{
		int totalWidth = SkillCardWidth * 3 + SkillCardGap * 2;
		int firstLeft = (this->ClientSize.Width - totalWidth) / 2;
		return Rectangle(firstLeft + index * (SkillCardWidth + SkillCardGap), SkillCardTop, SkillCardWidth, SkillCardHeight);
	}

	/// @brief 升級選單：半透明遮罩 + 標題 + 3 張技能卡（按鍵、名稱、主動 / 被動、說明）
	private: void DrawSkillChoices(Graphics^ graphics)
	{
		SolidBrush^ maskBrush = gcnew SolidBrush(Color::FromArgb(160, 0, 0, 0));
		graphics->FillRectangle(maskBrush, 0, 0, this->ClientSize.Width, this->ClientSize.Height);
		delete maskBrush;

		StringFormat^ center = gcnew StringFormat();
		center->Alignment = StringAlignment::Center;
		graphics->DrawString(L"升級！選一個技能", _pauseFont, Brushes::Gold, RectangleF(0, 90, (float)this->ClientSize.Width, 70), center);
		graphics->DrawString(L"按 1 / 2 / 3 或用滑鼠點選", _noteFont, Brushes::Silver, RectangleF(0, 160, (float)this->ClientSize.Width, 30), center);

		SolidBrush^ cardBrush = gcnew SolidBrush(Color::FromArgb(230, 30, 24, 40));
		Pen^ borderPen = gcnew Pen(Color::FromArgb(230, 190, 80), 3);
		for (int index = 0; index < _skillChoices->Length; index++)
		{
			Skill^ skill = _skillChoices[index];
			Rectangle card = SkillCardRect(index);
			graphics->FillRectangle(cardBrush, card);
			graphics->DrawRectangle(borderPen, card);

			String^ typeText = L"被動強化";
			if (skill->IsActive)
			{
				typeText = L"主動技能　SP " + skill->SpCost + L"　冷卻 " + (skill->CooldownTicks * 15 / 1000.0).ToString("0.#") + L" 秒";
			}
			graphics->DrawString((index + 1).ToString(), _resultFont, Brushes::Gold, (float)(card.X + 14), (float)(card.Y + 12));
			graphics->DrawString(skill->DisplayName, _resultFont, Brushes::White, RectangleF((float)card.X, (float)(card.Y + 12), (float)card.Width, 40), center);
			graphics->DrawString(typeText, _hudFont, Brushes::LightSkyBlue, RectangleF((float)card.X, (float)(card.Y + 58), (float)card.Width, 24), center);
			graphics->DrawString(skill->Description, _noteFont, Brushes::White, RectangleF((float)(card.X + 20), (float)(card.Y + 92), (float)(card.Width - 40), 90));
		}
		delete cardBrush;
		delete borderPen;
		delete center;
	}

	/// @brief 遊戲結束（玩家倒下）：顯示「你倒下了」的結算畫面
	private: void GameOver()
	{
		_isDead = true;
		SettleAndShowResult();
	}

	/// @brief 把四個方向鍵都當作放開
	private: void ClearKeys()
	{
		_keyUp = false;
		_keyDown = false;
		_keyLeft = false;
		_keyRight = false;
		_mouseLeftHeld = false;
		_useSkillRequested = false;
	}

	/// @brief 左上角的狀態列：直接讀遊戲控制器裡的玩家和目前房間
	private: void DrawHud(Graphics^ graphics)
	{
		Player^ player = _controller->MainPlayer;

		DrawBar(graphics, 10, 10, 220, 22, player->Hp, player->MaxHp,
			Color::FromArgb(210, 45, 45), L"HP  " + player->Hp + L" / " + player->MaxHp);      // 紅：血量
		DrawBar(graphics, 10, 38, 220, 22, player->Sp, player->MaxSp,
			Color::FromArgb(50, 110, 230), L"SP  " + player->Sp + L" / " + player->MaxSp);     // 藍：魔力
		DrawBar(graphics, 10, 66, 220, 22, player->Exp, player->ExpToNextLevel(),
			Color::FromArgb(220, 180, 40), L"Lv." + player->Level + L"  EXP " + player->Exp + L" / " + player->ExpToNextLevel());   // 金：經驗值

		graphics->DrawString(L"區域 Lv." + _controller->CurrentRoom->ZoneLevel, _hudFont, Brushes::White, 10, 96);

		// 手上的武器：「武器 1/2：生鏽的劍（攻擊 3）　左鍵攻擊　Tab 切換」
		Weapon^ weapon = player->CurrentWeapon();
		String^ weaponText = L"武器：無（右上角「背包」選武器）";
		if (weapon != nullptr)
		{
			weaponText = L"武器 " + (player->CurrentSlot + 1) + L"/2：" + weapon->DisplayName + L"（攻擊 " + weapon->Attack;
			if (weapon->SpCost > 0)
			{
				weaponText = weaponText + L"，耗 SP " + weapon->SpCost;
			}
			weaponText = weaponText + L"）　左鍵攻擊　Tab 切換";
		}
		graphics->DrawString(weaponText, _hudFont, Brushes::White, 10, 116);

		// 主動技能：「技能 1/2：土牆術（SP 4）　右鍵施放　滾輪切換」，冷卻中顯示剩幾秒
		Skill^ skill = player->CurrentSkill();
		String^ skillText = L"技能：還沒有（升級時選）";
		if (skill != nullptr)
		{
			skillText = L"技能 " + (player->CurrentSkillIndex + 1) + L"/" + player->ActiveSkills->Count + L"：" + skill->DisplayName + L"（SP " + skill->SpCostNow() + L"）";
			if (!skill->IsReady())
			{
				skillText = skillText + L" 冷卻 " + (skill->RemainingCooldown * 15 / 1000.0).ToString("0.0") + L" 秒";
			}
			skillText = skillText + skill->StatusText() + L"　右鍵施放　滾輪切換";
		}
		graphics->DrawString(skillText, _hudFont, Brushes::White, 10, 136);

		// 學過的被動強化（同名的會重複列出，例如「攻擊強化、攻擊強化」= 學了兩次）
		if (player->PassiveSkills->Count > 0)
		{
			String^ passiveText = L"被動：";
			for (int index = 0; index < player->PassiveSkills->Count; index++)
			{
				if (index > 0)
				{
					passiveText = passiveText + L"、";
				}
				passiveText = passiveText + player->PassiveSkills[index]->DisplayName;
			}
			graphics->DrawString(passiveText, _hudFont, Brushes::White, 10, 156);
		}
	}

	/// @brief 畫一條狀態條：深色底 → 依照 value / maxValue 的比例畫彩色部分 → 白框 → 文字
	private: void DrawBar(Graphics^ graphics, int left, int top, int width, int height, int value, int maxValue, Color color, String^ text)
	{
		SolidBrush^ backBrush = gcnew SolidBrush(Color::FromArgb(160, 20, 20, 20));   // 半透明深灰底
		SolidBrush^ fillBrush = gcnew SolidBrush(color);

		int fillWidth = 0;
		if (maxValue > 0)
		{
			fillWidth = width * value / maxValue;   // 例如 3 / 5 的血 → 填滿 60% 的寬度
		}

		graphics->FillRectangle(backBrush, left, top, width, height);
		graphics->FillRectangle(fillBrush, left, top, fillWidth, height);
		graphics->DrawRectangle(Pens::White, left, top, width, height);
		graphics->DrawString(text, _hudFont, Brushes::White, (float)(left + 6), (float)(top + 2));

		delete backBrush;
		delete fillBrush;
	}

	/// @brief 暫停畫面：整個視窗蓋一層半透明黑色，中間上方寫「暫停」（按鈕是控制項，會自己畫在上面）
	private: void DrawPauseOverlay(Graphics^ graphics)
	{
		SolidBrush^ maskBrush = gcnew SolidBrush(Color::FromArgb(150, 0, 0, 0));
		graphics->FillRectangle(maskBrush, 0, 0, this->ClientSize.Width, this->ClientSize.Height);
		delete maskBrush;

		StringFormat^ center = gcnew StringFormat();
		center->Alignment = StringAlignment::Center;   // 水平置中
		graphics->DrawString(L"暫停", _pauseFont, Brushes::White, RectangleF(0, 200, (float)this->ClientSize.Width, 80), center);
		delete center;
	}

	/// @brief 結算畫面：半透明遮罩（倒下是暗紅色、自己結算是黑色）+ 標題 + 中間一塊面板寫這場的資訊
	private: void DrawResultScreen(Graphics^ graphics)
	{
		int width = this->ClientSize.Width;
		int height = this->ClientSize.Height;
		Player^ player = _controller->MainPlayer;

		// 遮罩
		Color maskColor = Color::FromArgb(170, 0, 0, 0);
		String^ title = L"結算";
		if (_isDead)
		{
			maskColor = Color::FromArgb(170, 80, 0, 0);
			title = L"你倒下了";
		}
		SolidBrush^ maskBrush = gcnew SolidBrush(maskColor);
		graphics->FillRectangle(maskBrush, 0, 0, width, height);
		delete maskBrush;

		StringFormat^ center = gcnew StringFormat();
		center->Alignment = StringAlignment::Center;   // 水平置中

		// 標題
		graphics->DrawString(title, _pauseFont, Brushes::White, RectangleF(0, 70, (float)width, 70), center);

		// 中間的面板：深色底 + 金色邊框，水平置中
		int panelWidth = ResultPanelWidth;
		int panelHeight = ResultPanelHeight;
		int panelLeft = (width - panelWidth) / 2;
		int panelTop = ResultPanelTop;
		SolidBrush^ panelBrush = gcnew SolidBrush(Color::FromArgb(220, 30, 24, 40));
		Pen^ borderPen = gcnew Pen(Color::FromArgb(230, 190, 80), 3);
		graphics->FillRectangle(panelBrush, panelLeft, panelTop, panelWidth, panelHeight);
		graphics->DrawRectangle(borderPen, panelLeft, panelTop, panelWidth, panelHeight);
		delete panelBrush;
		delete borderPen;

		// 每一行：左邊項目名稱（白色）、右邊數字（靠右對齊）
		int rowTop = panelTop + 25;
		DrawResultRow(graphics, L"本次最高等級", L"Lv." + player->Level, Brushes::White, panelLeft, rowTop, panelWidth);
		DrawResultRow(graphics, L"到達區域", L"Lv." + _controller->HighestZoneLevel, Brushes::White, panelLeft, rowTop + 50, panelWidth);
		DrawResultRow(graphics, L"擊敗怪物", _controller->MonstersKilled + L" 隻", Brushes::White, panelLeft, rowTop + 100, panelWidth);

		// 歷史最高等級：這場有突破（拿到點數）就用金色，沒有就用白色
		Brush^ historyBrush = Brushes::White;
		if (_gainedPoints > 0)
		{
			historyBrush = Brushes::Gold;
		}
		DrawResultRow(graphics, L"歷史最高等級", L"Lv." + _historyMaxLevel, historyBrush, panelLeft, rowTop + 150, panelWidth);

		// 最下面的小字說明
		graphics->DrawString(L"只有超過歷史最高等級的部分會變成升級點數", _noteFont, Brushes::Silver,
			RectangleF(0, (float)(panelTop + panelHeight + 15), (float)width, 30), center);
		delete center;
	}

	/// @brief 結算畫面的一行：項目名稱靠左、數值靠右（左右各留 40 像素）
	private: void DrawResultRow(Graphics^ graphics, String^ label, String^ value, Brush^ valueBrush, int panelLeft, int rowTop, int panelWidth)
	{
		graphics->DrawString(label, _resultFont, Brushes::White, (float)(panelLeft + 40), (float)rowTop);

		StringFormat^ right = gcnew StringFormat();
		right->Alignment = StringAlignment::Far;   // 靠右
		graphics->DrawString(value, _resultFont, valueBrush, RectangleF((float)(panelLeft + 40), (float)rowTop, (float)(panelWidth - 80), 40), right);
		delete right;
	}
	};
}
