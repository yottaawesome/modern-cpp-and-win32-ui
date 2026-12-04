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
							m_menu.Invoke(commandId);
						}
				}
			};

		Menu m_menu =
			[this] -> Menu
			{
				auto menu = MenuBuilder{ m_mainWindow.GetHwnd() };
				menu.Popup(
					L"&File",
					[this](MenuBuilder::PopupMenuBuilder& file)
					{
						file.Item(
							L"&Return to Samples Index",
							[this] { m_allPanels.BackToIntroPanel(); });
						file.Item(
							L"&Exit",
							[] { Win32::PostQuitMessage(0); },
							{ .Bitmap = Win32::HbmMenu::PopupClose });
					});
				menu.Popup(
					L"&Samples",
					[this](MenuBuilder::PopupMenuBuilder& samples)
					{
						samples.Item(
							L"&Index",
							[this] { m_allPanels.BackToIntroPanel(); });
						samples.Item(
							L"&Progress Bar",
							[this]
							{
								m_allPanels.SwitchToPanel<ProgressBarPanel>(m_mainWindow.GetHwnd());
							});
						samples.Item(
							L"&Track Bar",
							[this]
							{
								Win32::MessageBoxW(
									m_mainWindow.GetHwnd(),
									L"This sample is not yet implemented! Check back later.",
									L"Sorry!",
									Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconExclamation);
							});
					});
				menu.Popup(
					L"&Help",
					[this](MenuBuilder::PopupMenuBuilder& help)
					{
						help.Item(
							L"&Help",
							[]
							{
								Win32::MessageBoxW(
									nullptr,
									L"Not implemented yet!",
									L"Help",
									Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconInformation);
							});
						help.Item(
							L"&About",
							[this]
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
					});

				return menu.Finish();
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