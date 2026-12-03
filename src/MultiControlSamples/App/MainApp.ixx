export module MultiControlSamples:App.MainApp;
import std;
import Win32;
import stdx;
import :App.AllPanels;
import :CustomWindow;
import :TopLevelWindow;
import :Controls;
import :Panel;
import ModernWin32.Error;
import :Font;
import :Util;
import :WindowMenu;

export namespace MultiControlSamples
{
	class MainApp
	{
	public:
		MainApp() = default;
		MainApp(const MainApp&) = delete;
		MainApp& operator=(const MainApp&) = delete;

	public:
		auto Run() -> int
		{
			[this] -> void
			{
				auto menu = MenuBuilder{ m_mainWindow.GetHwnd() };
				menu.CreatePopupMenu(L"&File")
					.AppendString(1, L"&Exit")
					.SetExitIconOnItem(1);
				menu.CreatePopupMenu(L"&Help")
					.AppendString(2, L"&About");
				menu.Finish();
			}();

			auto msg = Win32::MSG{};
			while (auto result = Win32::GetMessageW(&msg, nullptr, 0, 0))
			{
				if (result == -1)
					throw Error::Win32Error{ Win32::GetLastError(), "Error retrieving message from the message queue" };
				Win32::TranslateMessage(&msg);
				Win32::DispatchMessageW(&msg);
				m_allPanels.SwitchToPanelDeferred();
			}

			return static_cast<int>(msg.wParam);
		}

	private:
		inline static auto CommonControlsInitialized = [] -> bool { return Win32::InitCommonControls(), true; }();

		using MainWindow = CustomWindow<TopLevelWindow>;
		MainWindow m_mainWindow =
			MainWindow::CreateArgs{
				.Title = L"Modern C++ and Win32 Controls",
				.X = Win32::CreateWindowConstants::UseDefault,
				.Y = Win32::CreateWindowConstants::UseDefault,
				.Width = 1000,
				.Height = 1000,
				.Callbacks{
					.OnMaximized =
						[this](unsigned width, unsigned height)
						{
							m_allPanels.OnResized(width, height);
						},
					.OnRestoreOrResizing =
						[this](unsigned width, unsigned height)
						{
							m_allPanels.OnResized(width, height);
						},
					.OnDpiChanged =
						[this](Win32::RECT suggested, unsigned dpi)
						{
							m_allPanels.OnDpiChanged(suggested, dpi);
						},
					.OnMenuCommand = 
						[](unsigned commandId)
						{
							switch (commandId)
							{
								case 1: // Exit
									Win32::PostQuitMessage(0);
									break;
							}
						}
				}
			};

		AllPanels m_allPanels{ 
			m_mainWindow.GetHwnd(), 
			[this] 
			{ 
				m_mainWindow.SetFontOnHierarchy();
			} 
		};
	};
}