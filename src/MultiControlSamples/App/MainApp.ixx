export module MultiControlSamples:App.MainApp;
import std;
import Win32;
import ModernWin32;
import stdx;
import :CustomWindow;
import :TopLevelWindow;
import :Controls;
import :Panel;
import :WindowMenu;
import :App.Panels;

namespace MultiControlSamples
{
	constexpr auto AboutText = std::wstring_view{
LR"(Modern C++ and Win32 Controls
Copyright (c) 2026 by Vasilios Magriplis
All rights reserved.
This software is provided 'as-is', without any express or implied warranty.
In no event will the authors be held liable for any damages arising from the use of this software.)"
	};
}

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
		auto BuildContextMenu() -> ContextMenuBuilder
		{
			if (auto isInSamplePanel = m_allPanels.IsInSamplePanel(); isInSamplePanel)
			{
				return ContextMenuBuilder{ m_mainWindow.GetHwnd() }
					.Item(L"&Index", [this] { m_allPanels.BackToIntroPanel(); })
					.Separator()
					.Item(L"&Progress Bar", [this] { m_allPanels.SwitchToPanel<ProgressBarPanel>(m_mainWindow.GetHwnd()); })
					.Item(L"&Track Bar", [this] { m_allPanels.SwitchToPanel<TrackBarPanel>(m_mainWindow.GetHwnd()); })
					.Item(L"&Rich Edit", [this] { m_allPanels.SwitchToPanel<RichEditPanel>(m_mainWindow.GetHwnd()); })
					.Item(L"&List View", [this] { m_allPanels.SwitchToPanel<ListViewPanel>(m_mainWindow.GetHwnd()); })
					.Item(L"T&ree View", [this] { m_allPanels.SwitchToPanel<TreeViewPanel>(m_mainWindow.GetHwnd()); })
					.Item(L"&Edit", [this] { /*m_allPanels.SwitchToPanel<EditPanel>(m_mainWindow.GetHwnd());*/ })
					.Separator()
					.Item(L"&Exit", [] { Win32::PostQuitMessage(0); }, { .Bitmap = Win32::HbmMenu::PopupClose })
					;
			}
			else
			{
				return ContextMenuBuilder{ m_mainWindow.GetHwnd() }.Item(L"&Exit", [] { Win32::PostQuitMessage(0); }, { .Bitmap = Win32::HbmMenu::PopupClose });
			}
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
						[this](unsigned width, unsigned height) { m_allPanels.OnResized(width, height); },
					.OnRestoreOrResizing =
						[this](unsigned width, unsigned height) { m_allPanels.OnResized(width, height); },
					.OnDpiChanged =
						[this](Win32::RECT suggested, unsigned dpi) 
						{
							auto scaledSystemFont = Fonts::SystemFont{ dpi };
							m_mainWindow.SetFontOnHierarchy(scaledSystemFont.GetFont());
							m_allPanels.OnDpiChanged(suggested, dpi); 
							m_systemFont = std::move(scaledSystemFont);
						},
					.OnMenuCommand = 
						[this](unsigned commandId) { m_menu.Invoke(commandId); },
					.OnContextMenu =
						[this](Win32::HWND, int x, int y) { BuildContextMenu().Track({ .X = x, .Y = y }); }
				}
			};

		Fonts::SystemFont m_systemFont{ m_mainWindow.GetDpi() };

		Menu m_menu =
			[this] -> Menu
			{
				auto menu = MenuBuilder{ m_mainWindow.GetHwnd() };
				menu.Popup(
					L"&File",
					[this](MenuBuilder::PopupMenuBuilder& file)
					{
						file.Item(L"&Return to Samples Index", [this] { m_allPanels.BackToIntroPanel(); });
						file.Item(L"&Exit", [] { Win32::PostQuitMessage(0); }, { .Bitmap = Win32::HbmMenu::PopupClose });
					});
				menu.Popup(
					L"&Samples",
					[this](MenuBuilder::PopupMenuBuilder& samples)
					{
						samples
							.Item(L"&Index", [this] { m_allPanels.BackToIntroPanel(); })
							.Item(L"&Progress Bar", [this] { m_allPanels.SwitchToPanel<ProgressBarPanel>(m_mainWindow.GetHwnd()); })
							.Item(L"&Track Bar", [this] { m_allPanels.SwitchToPanel<TrackBarPanel>(m_mainWindow.GetHwnd()); })
							.Item(L"&Rich Edit", [this] { m_allPanels.SwitchToPanel<RichEditPanel>(m_mainWindow.GetHwnd()); })
							.Item(L"&List View", [this] { m_allPanels.SwitchToPanel<ListViewPanel>(m_mainWindow.GetHwnd()); })
							.Item(L"&Tree View", [this] { m_allPanels.SwitchToPanel<TreeViewPanel>(m_mainWindow.GetHwnd()); })
							.Item(L"&Edit", [this] { /*m_allPanels.SwitchToPanel<EditPanel>(m_mainWindow.GetHwnd());*/ })
							;
					});
				menu.Popup(
					L"&Help",
					[this](MenuBuilder::PopupMenuBuilder& help)
					{
						help
						.Item(
							L"&Help",
							[]
							{
								Win32::MessageBoxW(
									nullptr,
									L"Not implemented yet!",
									L"Help",
									Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconInformation);
							})
						.Item(
							L"&About",
							[this]
							{
								Win32::MessageBoxW(
									m_mainWindow.GetHwnd(),
									AboutText.data(),
									L"About",
									Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconInformation);
							});
					});

				return menu.Finish();
			}();

		AllPanels m_allPanels{ m_mainWindow.GetHwnd(), [this] { m_mainWindow.SetFontOnHierarchy(m_systemFont.GetFont()); } };
	};
}