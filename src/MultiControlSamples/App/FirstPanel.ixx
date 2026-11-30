export module MultiControlSamples:App.FirstPanel;
import stdx;
import Win32;
import :Panel;
import :Layout;
import :Controls;

export namespace MultiControlSamples
{
	class FirstPanel
	{
	public:
		FirstPanel(Win32::HWND parent)
			: m_parent{ parent }
		{
			ApplyLayout();
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.m_panel.ResizeToParent(0, 0, 0, 0);

			auto dpi = self.m_panel.GetDpi();
			auto paddingDims = DipDimensions{ 10, 10, 10, 10 }.ToPixelRect(dpi);

			constexpr auto Columns = 3;
			GridLayout{ self.m_panel.GetHwnd(), LayoutBounds::Client }
				.Rows(3)
				.Columns(Columns)
				.Padding({ 
					.Left = paddingDims.Left, 
					.Top = paddingDims.Top, 
					.Right = paddingDims.Right, 
					.Bottom = paddingDims.Bottom })
				.RowGap(DipToPixels(10, dpi))
				.RowSizing(GridRowSizing::Content)
				.Add(self.m_titleLabel.GetHwnd(),			0, 0, 1, Columns, GridItemOptions{})
				.Add(self.m_progressBar.GetHwnd(),			1, 0, 1, Columns, GridItemOptions{})
				.Add(self.m_incrementButton.GetHwnd(),		2, 0, 1, 1, GridItemOptions{})
				.Add(self.m_decrementButton.GetHwnd(),		2, 1, 1, 1, GridItemOptions{})
				.Add(self.m_marqueeModeButton.GetHwnd(),	2, 2, 1, 1, GridItemOptions{})
				.Apply();

			return self;
		}

		auto Show(this auto&& self) -> decltype(self)
		{
			self.m_panel.Show();
			return self;
		}

		auto Hide(this auto&& self) -> decltype(self)
		{
			self.m_panel.Hide();
			return self;
		}

	private:
		Win32::HWND m_parent = nullptr;

		PanelWindow m_panel{
			PanelWindow::CreateArgs{
				.X = 0,
				.Y = 0,
				.Width = 800,
				.Height = 500,
				.Parent = m_parent
			}
		};

		StaticLabelControl m_titleLabel{
			m_panel.GetHwnd(),
			L"Progress Bar Samples",
			0,
			0,
			300, 
			30
		};

		ProgressBarControl m_progressBar{
			m_panel.GetHwnd(), 
			DipToPixels(10, m_panel.GetDpi()),
			DipToPixels(10, m_panel.GetDpi()), 
			static_cast<unsigned>(DipToPixels(300, m_panel.GetDpi())),
			static_cast<unsigned>(DipToPixels(30, m_panel.GetDpi()))
		};

		DipDimensions m_buttonDims{ 10, 50, 110, 80 };
		ButtonControl m_incrementButton{
			m_panel.GetHwnd(),
			L"Increment", 
			DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
			DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
			[this] { m_progressBar.AdvanceIncrement(); } 
		};

		ButtonControl m_decrementButton{
			m_panel.GetHwnd(),
			L"Decrement",
			DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
			DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
			[this] { m_progressBar.Decrement(10); }
		};

		ButtonControl m_marqueeModeButton{
			m_panel.GetHwnd(),
			L"Marquee Mode",
			DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
			DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
			static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
			[this] { m_progressBar.SetMarquee(not m_progressBar.IsMarqueeEnabled(), 30); }
		};
	};
}