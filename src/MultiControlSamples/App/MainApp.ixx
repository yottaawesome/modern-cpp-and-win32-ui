export module MultiControlSamples:App.MainApp;
import std;
import Win32;
import ModernWin32;
import stdx;
import :App.AllPanels;
import :CustomWindow;
import :TopLevelWindow;
import :Controls;
import :Panel;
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
						[this](unsigned commandId)
						{
							m_menuItems.at(commandId).Callback(commandId);
						}
				}
			};

		// We can't use an initializer list unfortunately, as they are const, which conflicts
		// with std::move_only_function.
		std::vector<Item> m_menuItems =
			[this] -> std::vector<Item>
			{
				auto items = std::vector<Item>{};
				items.emplace_back(
					L"&Return to Samples Index",
					NextMenuId(),
					[this](unsigned id) { m_allPanels.BackToIntroPanel(); });
				items.emplace_back(L"&Exit", NextMenuId(), [](unsigned id) { Win32::PostQuitMessage(0); });
				items.emplace_back(L"&Index", NextMenuId(), [this](unsigned id) { m_allPanels.BackToIntroPanel(); });
				items.emplace_back(
					L"&Progress Bar",
					NextMenuId(),
					[this](unsigned id) { m_allPanels.SwitchToPanel<ProgressBarPanel>(m_mainWindow.GetHwnd()); }
				);
				items.emplace_back(
					L"&Track Bar",
					NextMenuId(),
					[this](unsigned id)
					{
						Win32::MessageBoxW(
							m_mainWindow.GetHwnd(),
							L"This sample is not yet implemented! Check back later.",
							L"Sorry!",
							Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconExclamation);
					});
				items.emplace_back(
					L"&Help",
					NextMenuId(),
					[](unsigned id)
					{
						Win32::MessageBoxW(
							nullptr,
							L"Not implemented yet!",
							L"Help",
							Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconInformation);
					}
				);
				items.emplace_back(
					L"&About",
					NextMenuId(),
					[this](unsigned id)
					{
						Win32::MessageBoxW(
							m_mainWindow.GetHwnd(),
							L"Modern C++ and Win32 Controls\n\n"
							L"Copyright (c) 2026 by Vasilios Magriplis\n"
							L"All rights reserved.\n\n"
							L"This software is provided 'as-is', without any express or implied warranty. "
							L"In no event will the authors be held liable for any damages arising from the use of this software.",
							L"About",
							Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconInformation);
					});

				auto menu = MenuBuilder{ m_mainWindow.GetHwnd() };
				menu.CreatePopupMenu(L"&File")
					.AppendItem(m_menuItems.at(0))
					.AppendItem(m_menuItems.at(1))
					.SetExitIconOnItem(m_menuItems.at(1).Id)
					;
				menu.CreatePopupMenu(L"&Samples")
					.AppendItem(m_menuItems.at(2))
					.AppendItem(m_menuItems.at(3))
					.AppendItem(m_menuItems.at(4))
					;
				menu.CreatePopupMenu(L"&Help")
					.AppendItem(m_menuItems.at(5))
					.AppendItem(m_menuItems.at(6))
					;
				menu.Finish();

				return items;
			}();

		AllPanels m_allPanels{ 
			m_mainWindow.GetHwnd(), 
			[this] 
			{ 
				m_mainWindow.SetFontOnHierarchy();
			} 
		};
	};
}