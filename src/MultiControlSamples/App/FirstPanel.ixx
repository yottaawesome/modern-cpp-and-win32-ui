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

			constexpr auto Columns = 6;
			GridLayout{ self.m_panel.GetHwnd(), LayoutBounds::Client }
				.Rows({
					GridTrack::Dip(15),
					GridTrack::Dip(30),
					GridTrack::Dip(60)
				})
				.Columns({
					GridTrack::Star(),
					GridTrack::Star(),
					GridTrack::Star(),
					GridTrack::Star(),
					GridTrack::Star(),
					GridTrack::Star(),
				})
				.PaddingDip({ .Left = 10, .Top = 10, .Right = 10, .Bottom = 10 })
				.RowGapDip(10)
				.Add(self.m_titleLabel.GetHwnd(),			0, 0, 1, Columns, GridItemOptions{})
				.Add(self.m_progressBar.GetHwnd(),			1, 0, 1, Columns, GridItemOptions{})
				.Add(self.m_incrementButton.GetHwnd(),		2, 0, 1, 1, GridItemOptions{})
				.Add(self.m_decrementButton.GetHwnd(),		2, 1, 1, 1, GridItemOptions{})
				.Add(self.m_marqueeModeButton.GetHwnd(),	2, 2, 1, 1, GridItemOptions{})

				.Add(self.m_setErrorButton.GetHwnd(), 2, 3, 1, 1, GridItemOptions{})
				.Add(self.m_setPausedButton.GetHwnd(), 2, 4, 1, 1, GridItemOptions{})
				.Add(self.m_setNormalButton.GetHwnd(), 2, 5, 1, 1, GridItemOptions{})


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
				.TitleOrText = L"Progress Bar Samples",
				.X = 0,
				.Y = 0,
				.Width = 300,
				.Height = 15,
				.Parent = m_panel.GetHwnd()
			};

		ProgressBarControl m_progressBar =
			ProgressBarControl::CreateArgs{
				.X = DipToPixels(10, m_panel.GetDpi()),
				.Y = DipToPixels(10, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(300, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(30, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd()
			};

		DipDimensions m_buttonDims{ 10, 50, 110, 80 };
		ButtonControl m_incrementButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Increment",
				.X = DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick = 
					[this] 
					{ 
						m_progressBar.AdvanceIncrement(); 
					}
			};

		ButtonControl m_decrementButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Decrement",
				.X = DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick = 
					[this] 
					{ 
						m_progressBar.Decrement(10); 
					}
			};

		ButtonControl m_marqueeModeButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Marquee Mode",
				.X = DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick = 
					[this] 
					{ 
						auto isMarqueeEnabled = m_progressBar.IsMarqueeEnabled();
						m_progressBar.SetMarquee(not isMarqueeEnabled, 30); 
						m_marqueeModeButton.SetText(isMarqueeEnabled ? L"Set Marquee Mode" : L"Disable Marquee Mode");
					}
			};

		ButtonControl m_setErrorButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Set Error",
				.X = DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						m_progressBar.SetErrorState();
					}
			};

		ButtonControl m_setPausedButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Set Paused",
				.X = DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						m_progressBar.SetPausedState();
					}
		};

		ButtonControl m_setNormalButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Set Normal",
				.X = DipToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = DipToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(DipToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(DipToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						m_progressBar.SetNormalState();
					}
		};
	};
}