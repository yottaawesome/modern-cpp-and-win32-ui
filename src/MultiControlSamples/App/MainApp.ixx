export module MultiControlSamples:App.MainApp;
import std;
import Win32;
import :CustomWindow;
import :TopLevelWindow;
import :Controls;
import :Panel;
import :Font;
import :Util;
import stdx;

export namespace MultiControlSamples
{
	struct PixelDimensions
	{
		int X = 0;
		int Y = 0;
		unsigned Width = 0;
		unsigned Height = 0;
	};
	struct DipDimensions
	{
		int X = 0;
		int Y = 0;
		unsigned Width = 0;
		unsigned Height = 0;

		[[nodiscard]]
		auto ToPixelDimensions(unsigned dpi) const noexcept -> PixelDimensions
		{
			return PixelDimensions{
				.X = DipToPixels(X, dpi),
				.Y = DipToPixels(Y, dpi),
				.Width = static_cast<unsigned>(DipToPixels(Width, dpi)),
				.Height = static_cast<unsigned>(DipToPixels(Height, dpi))
			};
		}
	};

	class MainApp
	{
	public:
		using MainWindow = CustomWindow<TopLevelWindow>;

		MainApp()
		{
			m_progressBar
				.SetRange(0, 100)
				.SetPosition(0)
				.SetIncrement(10);
			m_panel
				.ResizeToParent(0, 0, 0, 0);

			auto split1 = DipToPixels(m_statusBarParts[0], m_mainWindow.GetDpi());
			m_statusBar
				.Split(split1, -1)
				.SetText(0, L"Ready")
				.SetText(1, L"Not connected");
			m_mainWindow
				.SetFontOnHierarchy();
		}

		MainApp(const MainApp&) = delete;
		MainApp& operator=(const MainApp&) = delete;

	public:
		auto Run() -> int
		{
			auto msg = Win32::MSG{};
			while (Win32::GetMessageW(&msg, nullptr, 0, 0))
			{
				Win32::TranslateMessage(&msg);
				Win32::DispatchMessageW(&msg);
			}
			return static_cast<int>(msg.wParam);
		}

	private:
		inline static auto CommonControlsInitialized = 
			[] -> bool
			{
				Win32::InitCommonControls();
				return true;
			}();

		MainWindow m_mainWindow{ 
			CustomWindowArgs{
				.Title = L"Progress Bar Samples",
				.X = Win32::CreateWindowConstants::UseDefault,
				.Y = Win32::CreateWindowConstants::UseDefault,
				.Width = 800,
				.Height = 600,
				.Parent = nullptr
			},
			TopLevelWindowCallbacks{
				.OnResized = 
					[this](unsigned width, unsigned height)
					{
						m_panel.ResizeToParent(0, 0, 0, 0);
						m_statusBar.Resize();
					},
				.OnDpiChanged =
					[this](Win32::RECT suggested, unsigned dpi)
					{
						auto btnPixelDims = m_buttonDims.ToPixelDimensions(dpi);
						m_button.SetBounds(btnPixelDims.X, btnPixelDims.Y, btnPixelDims.Width, btnPixelDims.Height);
						auto progressPixelDims = m_progressBarDims.ToPixelDimensions(dpi);
						m_progressBar.SetBounds(progressPixelDims.X, progressPixelDims.Y, progressPixelDims.Width, progressPixelDims.Height);
						auto statusBarPixelDims = m_statusBarDims.ToPixelDimensions(dpi);
						m_statusBar.SetBounds(statusBarPixelDims.X, statusBarPixelDims.Y, statusBarPixelDims.Width, statusBarPixelDims.Height);

						auto titlePixelDims = m_titleLabelDims.ToPixelDimensions(dpi);
						m_titleLabel.SetBounds(titlePixelDims.X, titlePixelDims.Y, titlePixelDims.Width, titlePixelDims.Height);

						auto split1 = DipToPixels(m_statusBarParts[0], m_mainWindow.GetDpi());
						m_statusBar.Split(split1, -1);
					}
			}
		};

		PanelWindow m_panel{ 
			CustomWindowArgs{
				.X = 0,
				.Y = 0,
				.Width = 800,
				.Height = 500,
				.Parent = m_mainWindow.GetHwnd()
			}
		};

		DipDimensions m_titleLabelDims{ 150, 150, 300, 30 };
		StaticLabelControl m_titleLabel{
			m_panel.GetHwnd(),
			L"Progress Bar Samples",
			DipToPixels(m_titleLabelDims.X, m_mainWindow.GetDpi()), 
			DipToPixels(m_titleLabelDims.Y, m_mainWindow.GetDpi()), 
			static_cast<unsigned>(DipToPixels(m_titleLabelDims.Width, m_mainWindow.GetDpi())), 
			static_cast<unsigned>(DipToPixels(m_titleLabelDims.Height, m_mainWindow.GetDpi()))
		};

		// We use device independent pixels as much as we can to keep the layout
		// looking consistent across different DPI settings. The actual pixel 
		// dimensions are calculated at runtime based on the current DPI.
		DipDimensions m_progressBarDims{ 10, 10, 300, 30 };
		ProgressBarControl m_progressBar{
			m_panel.GetHwnd(), 
			DipToPixels(m_progressBarDims.X, m_mainWindow.GetDpi()),
			DipToPixels(m_progressBarDims.Y, m_mainWindow.GetDpi()), 
			static_cast<unsigned>(DipToPixels(m_progressBarDims.Width, m_mainWindow.GetDpi())),
			static_cast<unsigned>(DipToPixels(m_progressBarDims.Height, m_mainWindow.GetDpi()))
		};

		DipDimensions m_buttonDims{ 10, 50, 110, 80 };
		ButtonControl m_button{ 
			m_panel.GetHwnd(),
			L"Click Me", 
			DipToPixels(m_buttonDims.X, m_mainWindow.GetDpi()), 
			DipToPixels(m_buttonDims.Y, m_mainWindow.GetDpi()), 
			static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_mainWindow.GetDpi())),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_mainWindow.GetDpi())),
			[this] { m_progressBar.AdvanceIncrement(); } 
		};
		
		DipDimensions m_statusBarDims{ 0, 0, 800, 20 };
		std::array<int, 2> m_statusBarParts = std::array{ 400, -1 };
		StatusBarControl m_statusBar{
			m_panel.GetHwnd(), 
			DipToPixels(m_statusBarDims.X, m_mainWindow.GetDpi()), 
			DipToPixels(m_statusBarDims.Y, m_mainWindow.GetDpi()), 
			static_cast<unsigned>(DipToPixels(m_statusBarDims.Width, m_mainWindow.GetDpi())), 
			static_cast<unsigned>(DipToPixels(m_statusBarDims.Height, m_mainWindow.GetDpi()))
		};
	};
}