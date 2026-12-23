export module MultiControlSamples:App.EditPanel;
import std;
import Win32;
import ModernWin32;
import :App.SamplePanel;
import :Panel;
import :Controls;

namespace MultiControlSamples::EditStrings
{
	const auto SampleTitle = std::wstring{
LR"(Edit (in progress))"
	};

	const auto AboutTextLabel = std::wstring{
LR"(Edit (in progress))"
	};

	const auto TextDescription = std::wstring{
LR"(About edit controls.)"
	};
}

export namespace MultiControlSamples
{
	class EditPanel
	{
	public:
		EditPanel(Win32::HWND parent)
			: m_parent{ parent }
		{
			if (not m_parent)
				throw Error::RuntimeError{ "Parent window cannot be nullptr" };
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

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.m_panel.ResizeToParent();
			
			WindowLayout::GridLayout{ self.m_panel.GetHwnd(), WindowLayout::Bounds::Client }
				.Region({
					.Width = WindowLayout::LayoutLength::Percent(100),
					.Height = WindowLayout::LayoutLength::Percent(100)
					})
				.Rows({
					WindowLayout::GridTrack::Dip(20), // title
					WindowLayout::GridTrack::Star()
					})
				.Columns({
					WindowLayout::GridTrack::Star(),
					})
					.PaddingDip({ .Left = 10, .Top = 10, .Right = 10, .Bottom = 10 })
				.RowGapDip(3)
				.ColumnGapDip(3)
				.Add(self.m_titleLabel.GetHwnd(), 0, 0)
				//.Add(self.m_groupBox.GetHwnd(), 2, 0)
				.Apply()
				;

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
				.TitleOrText = EditStrings::SampleTitle,
				.X = 10,
				.Y = 10,
				.Width = 400,
				.Height = 30,
				.Parent = m_panel.GetHwnd()
		};
	};
}
