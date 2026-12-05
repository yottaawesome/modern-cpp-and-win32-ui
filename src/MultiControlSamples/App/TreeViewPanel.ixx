export module MultiControlSamples:App.TreeViewPanel;

import std;
import ModernWin32;
import :Panel;
import :Controls;

export namespace MultiControlSamples
{
	class TreeViewPanel
	{
	public:
		TreeViewPanel(Win32::HWND parent)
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
					WindowLayout::GridTrack::Dip(200), // progress bar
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
				.Add(self.m_titleLabel.GetHwnd(), 0, 0, 1, 4)

				//.Add(self.m_progressBar.GetHwnd(), 1, 0, 1, 3)

				.Add(self.m_groupBox.GetHwnd(), 4, 0, 1, 3)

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
				.TitleOrText = L"Tree View (in progress)",
				.X = 0,
				.Y = 0,
				.Width = 300,
				.Height = 15,
				.Parent = m_panel.GetHwnd()
		};

		/*TrackBarControl m_trackBar =
			TrackBarControl::CreateArgs{
				.X = 10,
				.Y = 10,
				.Width = 200,
				.Height = 30,
				.Parent = m_panel.GetHwnd()
		};*/

		LinkLabelControl m_descriptionLabel =
			LinkLabelControl::CreateArgs{
				.TitleOrText = std::wstring{ L"This is in progress" },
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