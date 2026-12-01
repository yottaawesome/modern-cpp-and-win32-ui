export module MultiControlSamples:App.MainApp;
import std;
import Win32;
import stdx;
import :App.AllPanels;
import :CustomWindow;
import :TopLevelWindow;
import :Controls;
import :Panel;
import :Error;
import :Font;
import :Util;

export namespace MultiControlSamples
{
	class MainApp
	{
	public:
		using MainWindow = CustomWindow<TopLevelWindow>;

		MainApp() = default;

		MainApp(const MainApp&) = delete;
		MainApp& operator=(const MainApp&) = delete;

	public:
		auto Run() -> int
		{
			auto msg = Win32::MSG{};
			while (true)
			{
				auto result = Win32::GetMessageW(&msg, nullptr, 0, 0);
				if (not result)
					break;
				if (result == -1)
					throw Error::RuntimeError{ "Error retrieving message from the message queue" };
				Win32::TranslateMessage(&msg);
				Win32::DispatchMessageW(&msg);
			}

			return static_cast<int>(msg.wParam);
		}

	private:
		inline static auto CommonControlsInitialized = [] -> bool { return Win32::InitCommonControls(), true; }();

		MainWindow m_mainWindow =
			MainWindow::CreateArgs{
				.Title = L"Progress Bar Samples",
				.X = Win32::CreateWindowConstants::UseDefault,
				.Y = Win32::CreateWindowConstants::UseDefault,
				.Width = 800,
				.Height = 600,
				.Callbacks{
					.OnResized =
						[this](unsigned width, unsigned height)
						{
							m_allPanels.OnResized(width, height);
						},
					.OnDpiChanged =
						[this](Win32::RECT suggested, unsigned dpi)
						{
							m_allPanels.OnDpiChanged(suggested, dpi);
						}
				}
			};

		AllPanels m_allPanels{ m_mainWindow.GetHwnd() };
	};
}