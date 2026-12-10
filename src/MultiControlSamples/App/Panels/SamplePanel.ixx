export module MultiControlSamples:App.SamplePanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;

export namespace MultiControlSamples
{
	class SamplePanel
	{
	public:
		SamplePanel(
			Win32::HWND parent, 
			const std::wstring& title,
			const std::wstring& description,
			const std::wstring& groupBoxTitle
		) : m_parent{ parent }
		{
			m_titleLabel.SetText(title);
			m_descriptionLabel.SetText(description);
			m_groupBox.SetText(groupBoxTitle);
		}

		auto ApplyLayout(this auto&& self, int optionalElementDip = 50) -> decltype(self)
		{
			self.m_panel.ResizeToParent(0, 0, 0, 0);

			auto layout = WindowLayout::GridLayout{ self.m_panel.GetHwnd(), WindowLayout::Bounds::Client }
				.Region({
					.Width = WindowLayout::LayoutLength::Percent(100),
					.Height = WindowLayout::LayoutLength::Percent(100)
					})
				.Rows({
					WindowLayout::GridTrack::Dip(20), // title
					WindowLayout::GridTrack::Dip(optionalElementDip), // Where the main control resides
					WindowLayout::GridTrack::Star()
				})
				.Columns({
					WindowLayout::GridTrack::Star(),
				})
				.PaddingDip({ .Left = 10, .Top = 10, .Right = 10, .Bottom = 10 })
				.RowGapDip(3)
				.ColumnGapDip(3)
				.Add(self.m_titleLabel.GetHwnd(), 0, 0)
				// element added below
				.Add(self.m_groupBox.GetHwnd(), 2, 0)
				;

			if (auto mainControl = self.GetMainControl(); mainControl)
				layout.Add(mainControl, 1, 0);
			layout.Apply();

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

	protected:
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
				.TitleOrText = L"Rich Edit (in progress)",
				.X = 0,
				.Y = 0,
				.Width = 300,
				.Height = 15,
				.Parent = m_panel.GetHwnd()
		};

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
