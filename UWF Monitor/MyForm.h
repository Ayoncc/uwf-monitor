#include "resource.h"
#include <Windows.h>
#pragma once

int loadMgr();
HICON loadIcon();

namespace UWFMonitor {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (uwfMon != nullptr)
			{
				uwfMon->Visible = false;
			}
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::NotifyIcon^ uwfMon;
		System::Windows::Forms::Timer^ refreshTimer;
		System::Windows::Forms::ContextMenuStrip^ trayMenu;
		System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
			this->uwfMon = (gcnew System::Windows::Forms::NotifyIcon(this->components));
			this->refreshTimer = (gcnew System::Windows::Forms::Timer(this->components));
			this->trayMenu = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			this->SuspendLayout();

			// trayMenu
			this->trayMenu->Items->Add(L"Refresh Status", nullptr, gcnew System::EventHandler(this, &MyForm::OnRefreshClick));
			this->trayMenu->Items->Add(L"Open UWF Manager", nullptr, gcnew System::EventHandler(this, &MyForm::OnManagerClick));
			this->trayMenu->Items->Add(gcnew System::Windows::Forms::ToolStripSeparator());
			this->trayMenu->Items->Add(L"Exit", nullptr, gcnew System::EventHandler(this, &MyForm::OnExitClick));

			// uwfMon
			this->uwfMon->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"uwfMon.Icon")));
			this->uwfMon->Text = L"Unified Write Filter Monitor";
			this->uwfMon->ContextMenuStrip = this->trayMenu;
			this->uwfMon->Visible = true;
			this->uwfMon->DoubleClick += gcnew System::EventHandler(this, &MyForm::uwfMon_DoubleClick);

			// refreshTimer (checks status every 5 seconds)
			this->refreshTimer->Interval = 5000;
			this->refreshTimer->Tick += gcnew System::EventHandler(this, &MyForm::refreshTimer_Tick);

			// MyForm
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->AutoValidate = System::Windows::Forms::AutoValidate::Disable;
			this->ClientSize = System::Drawing::Size(10, 10);
			this->ControlBox = false;
			this->Cursor = System::Windows::Forms::Cursors::Default;
			this->Enabled = false;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
			this->Name = L"MyForm";
			this->Opacity = 0;
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->SizeGripStyle = System::Windows::Forms::SizeGripStyle::Hide;
			this->Text = L"UWF Monitor";
			this->WindowState = System::Windows::Forms::FormWindowState::Minimized;
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->ResumeLayout(false);
		}
#pragma endregion

	private:
		void UpdateTrayIcon()
		{
			HICON hIcon = loadIcon();
			if (hIcon != NULL)
			{
				System::Drawing::Icon^ tempIcon = System::Drawing::Icon::FromHandle((IntPtr)hIcon);
				System::Drawing::Icon^ oldIcon = this->uwfMon->Icon;
				this->uwfMon->Icon = (System::Drawing::Icon^)tempIcon->Clone();
				delete tempIcon;
				DestroyIcon(hIcon);
				if (oldIcon != nullptr)
				{
					delete oldIcon;
				}
			}
		}

		System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e)
		{
			UpdateTrayIcon();
			this->refreshTimer->Start();
		}

		System::Void refreshTimer_Tick(System::Object^ sender, System::EventArgs^ e)
		{
			UpdateTrayIcon();
		}

		System::Void uwfMon_DoubleClick(System::Object^ sender, System::EventArgs^ e)
		{
			loadMgr();
			UpdateTrayIcon();
		}

		System::Void OnRefreshClick(System::Object^ sender, System::EventArgs^ e)
		{
			UpdateTrayIcon();
		}

		System::Void OnManagerClick(System::Object^ sender, System::EventArgs^ e)
		{
			loadMgr();
		}

		System::Void OnExitClick(System::Object^ sender, System::EventArgs^ e)
		{
			this->refreshTimer->Stop();
			this->uwfMon->Visible = false;
			Application::Exit();
		}
	};
}
