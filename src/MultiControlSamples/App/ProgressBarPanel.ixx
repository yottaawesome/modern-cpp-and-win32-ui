export module MultiControlSamples:App.ProgressBarPanel;
import stdx;
import Win32;
import ModernWin32;
import :Panel;
import :Controls;

namespace MultiControlSamples
{
	// Proper rendering of the bullet characters requires the source file to be saved with UTF-8+BOM,
	// or have the /utf-8 addititional compiler option set. Otherwise, the bullet characters will 
	// render as garbage text.
	constexpr auto ProgressBarDescription = std::wstring_view{ 
LR"(Progress Bars display a bar representing progress in a task. They can be typical bars that fill, or indeterminate (marquee) bars that animate continuously. They can be set to an error or paused states, which changes their visual style. Note that Win32 also offers vertical progress bars (displayed to the right); these behave mostly the same, except for marquee mode, which fills the vertical bar instead of animating continuously.

<a href="https://learn.microsoft.com/en-us/windows/win32/controls/progress-bar-control-reference">Read the official docs on Progress Bars.</a>

Reference source code files:
• <a href="https://github.com/yottaawesome/modern-cpp-and-win32-ui/blob/main/src/MultiControlSamples/Controls/ControlWindow.ixx">ControlWindow.ixx</a>: the policy derived type.
• <a href="https://github.com/yottaawesome/modern-cpp-and-win32-ui/blob/main/src/MultiControlSamples/Controls/ProgressBarControl.ixx">ProgressBarControl.ixx</a>: the main progress bar control implementation.)"
	};
}

export namespace MultiControlSamples
{
	class ProgressBarPanel
	{
	public:
		ProgressBarPanel(Win32::HWND parent)
			: m_parent{ parent }
		{
			ApplyLayout();
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.m_panel.ResizeToParent(0, 0, 0, 0);

			WindowLayout::GridLayout{ self.m_panel.GetHwnd(), WindowLayout::Bounds::Client }
				.Region({
					.Width = WindowLayout::LayoutLength::Percent(100),
					.Height = WindowLayout::LayoutLength::Percent(100)
				})
				.Rows({
					WindowLayout::GridTrack::Dip(20), // title
					WindowLayout::GridTrack::Dip(30), // progress bar
					WindowLayout::GridTrack::Dip(50), // buttons 1
					WindowLayout::GridTrack::Dip(50), // buttons 2
					WindowLayout::GridTrack::Star()
				})
				.Columns({
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Dip(30)
				})
				.PaddingDip({ .Left = 10, .Top = 10, .Right = 10, .Bottom = 10 })
				.RowGapsDip({ 3, 3, 3, 3 })
				.ColumnGapsDip({ 3, 3, 3 })
				.Add(self.m_titleLabel.GetHwnd(),			0, 0, 1, 4)

				.Add(self.m_progressBar.GetHwnd(),			1, 0, 1, 3)
				
				.Add(self.m_incrementButton.GetHwnd(),		2, 0)
				.Add(self.m_decrementButton.GetHwnd(),		2, 1)
				.Add(self.m_marqueeModeButton.GetHwnd(),	2, 2)

				.Add(self.m_setErrorButton.GetHwnd(),		3, 0)
				.Add(self.m_setPausedButton.GetHwnd(),		3, 1)
				.Add(self.m_setNormalButton.GetHwnd(),		3, 2)

				.Add(self.m_groupBox.GetHwnd(),				4, 0, 1, 3)
				.Add(self.m_verticalProgressBar.GetHwnd(),	1, 3, 4, 1)

				.Apply();

			WindowLayout::GridLayout{ self.m_groupBox.GetHwnd(), WindowLayout::Bounds::Client }
				.PaddingDip({
					.Left = 8,
					.Top = 20,    // Caption height plus spacing.
					.Right = 8,
					.Bottom = 8 
				})
				.Add(self.m_descriptionLabel.GetHwnd(), 0, 0)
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

		PanelWindow m_panel =
			PanelWindow::CreateArgs{
				.X = 0,
				.Y = 0,
				.Width = 800,
				.Height = 500,
				.Parent = m_parent
			};

		StaticLabelControl m_titleLabel =
			StaticLabelControl::CreateArgs{
				.TitleOrText = L"Progress Bars",
				.X = 0,
				.Y = 0,
				.Width = 300,
				.Height = 15,
				.Parent = m_panel.GetHwnd()
			};

		ProgressBarControl m_progressBar =
			ProgressBarControl::CreateArgs{
				.X = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(300, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(30, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd()
			};

		ProgressBarControl m_verticalProgressBar =
			ProgressBarControl::CreateArgs{
				.X = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(300, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(30, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.Style = Win32::ProgressBar::Styles::Smooth | Win32::ProgressBar::Styles::Vertical
		};

		Dpi::Dimensions m_buttonDims{ 10, 50, 110, 80 };
		ButtonControl m_incrementButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Increment",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick = 
					[this] 
					{ 
						m_progressBar.AdvanceIncrement(); 
						m_verticalProgressBar.AdvanceIncrement();
					}
			};

		ButtonControl m_decrementButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Decrement",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick = 
					[this] 
					{ 
						m_progressBar.Decrement(10); 
						m_verticalProgressBar.Decrement(10);
					}
			};

		ButtonControl m_marqueeModeButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Marquee Mode",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick = 
					[this] 
					{ 
						auto isMarqueeEnabled = m_progressBar.IsMarqueeEnabled();
						m_progressBar.SetMarquee(not isMarqueeEnabled, 30); 
						m_verticalProgressBar.SetMarquee(not isMarqueeEnabled, 30);
						m_marqueeModeButton.SetText(isMarqueeEnabled ? L"Set Marquee" : L"Disable Marquee");
					}
			};

		ButtonControl m_setErrorButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Set Error",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						m_progressBar.SetErrorState();
						m_verticalProgressBar.SetErrorState();
					}
			};

		ButtonControl m_setPausedButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Set Paused",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						m_progressBar.SetPausedState();
						m_verticalProgressBar.SetPausedState();
					}
		};

		ButtonControl m_setNormalButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Set Normal",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						m_progressBar.SetNormalState();
						m_verticalProgressBar.SetNormalState();
					}
		};

		// Declared here to fix a z-order issue with the group box below
		LinkLabelControl m_descriptionLabel =
			LinkLabelControl::CreateArgs{
				.TitleOrText = std::wstring{ ProgressBarDescription },
				.X = 25,
				.Y = 25,
				.Width = 300,
				.Height = 25,
				.Parent = m_panel.GetHwnd()
		};
		GroupBoxControl m_groupBox =
			GroupBoxControl::CreateArgs{
				.TitleOrText = L"About progress bars",
				.X = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(10, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(300, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(100, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd()
		};
		
	};
}