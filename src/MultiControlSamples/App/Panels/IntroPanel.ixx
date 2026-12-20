export module MultiControlSamples:App.IntroPanel;
import std;
import Win32;
import ModernWin32;
import :Panel;
import :Controls;
import :App.PanelId;

export namespace MultiControlSamples
{
	using PanelSwitchFn = std::move_only_function<auto(PanelId)->void>;

	class IntroPanel
	{
	public:
		IntroPanel(Win32::HWND parent, std::convertible_to<PanelSwitchFn> auto&& onSampleSelection)
			: m_parent{ parent }
			, OnSampleSelection{std::move(onSampleSelection)}
		{
			ApplyLayout();
		}

		IntroPanel(const IntroPanel&) = delete;
		auto operator=(const IntroPanel&) = delete;

		PanelSwitchFn OnSampleSelection;

	public:
		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.m_panel.ResizeToParent(0, 0, 0, 0);

			WindowLayout::UniformRowLayout{ self.m_panel.GetHwnd(), WindowLayout::Bounds::Client }
				.Region({
					.Width = WindowLayout::LayoutLength::Percent(100),
					.Height = WindowLayout::LayoutLength::Percent(100) })
				.Rows({
					WindowLayout::GridTrack::Dip(20),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star(),
					WindowLayout::GridTrack::Star()
				})
				.Columns({ 1, 1, 1, 1, 1, 1, 1 })
				.PaddingDip({ .Left = 10, .Top = 10, .Right = 10, .Bottom = 10 })
				.RowGapDip(3)
				.ColumnGapDip(3)
				.Add(self.m_titleLabel.GetHwnd(), 0, 0)
				.Add(self.m_progressBarSamplesButton.GetHwnd(), 1, 0)
				.Add(self.m_trackBarSamplesButton.GetHwnd(), 2, 0)
				.Add(self.m_richEditSamplesButton.GetHwnd(), 3, 0)
				.Add(self.m_treeViewSamplesButton.GetHwnd(), 4, 0)
				.Add(self.m_listViewSamplesButton.GetHwnd(), 5, 0)
				.Add(self.m_editSamplesButton.GetHwnd(), 6, 0)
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
				.TitleOrText = L"Please choose a sample to view",
				.X = 0,
				.Y = 0,
				.Width = 300,
				.Height = 15,
				.Parent = m_panel.GetHwnd()
		};

		Dpi::Dimensions m_buttonDims{ 10, 50, 110, 80 };
		ButtonControl m_progressBarSamplesButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Progress Bar Sample",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						OnSampleSelection(PanelId::ProgressBarPanel);
					}
		};

		ButtonControl m_trackBarSamplesButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Track Bar Sample",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						OnSampleSelection(PanelId::TrackBarPanel);
					}
		};

		ButtonControl m_richEditSamplesButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Rich Edit Sample",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						OnSampleSelection(PanelId::RichEditPanel);
					}
		};

		ButtonControl m_treeViewSamplesButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Tree View Sample",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						OnSampleSelection(PanelId::TreeViewPanel);
					}
		};

		ButtonControl m_listViewSamplesButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"List View Sample",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						OnSampleSelection(PanelId::ListViewPanel);
					}
		};

		ButtonControl m_editSamplesButton =
			ButtonControl::CreateArgs{
				.TitleOrText = L"Edit Sample",
				.X = Dpi::ToPixels(m_buttonDims.X, m_panel.GetDpi()),
				.Y = Dpi::ToPixels(m_buttonDims.Y, m_panel.GetDpi()),
				.Width = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Width, m_panel.GetDpi())),
				.Height = static_cast<unsigned>(Dpi::ToPixels(m_buttonDims.Height, m_panel.GetDpi())),
				.Parent = m_panel.GetHwnd(),
				.OnClick =
					[this]
					{
						OnSampleSelection(PanelId::EditPanel);
					}
		};
	};
}