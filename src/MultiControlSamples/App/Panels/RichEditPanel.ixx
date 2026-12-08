export module MultiControlSamples:App.RichEditPanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;
import :App.SamplePanel;

export namespace MultiControlSamples
{
	class RichEditPanel : public SamplePanel
	{
	public:
		RichEditPanel(Win32::HWND parent)
			: SamplePanel{ parent, L"Rich Edit (in progress)" }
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

	private:

		/*TrackBarControl m_trackBar =
			TrackBarControl::CreateArgs{
				.X = 10,
				.Y = 10,
				.Width = 200,
				.Height = 30,
				.Parent = m_panel.GetHwnd()
		};*/
	};
}