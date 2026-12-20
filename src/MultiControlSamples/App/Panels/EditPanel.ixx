export module MultiControlSamples:App.EditPanel;
import std;
import Win32;
import ModernWin32;
import :App.SamplePanel;
import :Panel;

namespace MultiControlSamples::EditStrings
{
	const auto SampleTitle = std::wstring{
LR"(Track Bar (in progress))"
	};

	const auto AboutTextLabel = std::wstring{
LR"(Track Bar (in progress))"
	};

	const auto TextDescription = std::wstring{
LR"(About track bars.)"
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
			/*self.m_panel
				.Add(self.m_titleLabel.GetHwnd(), 0, 0)
				.Add(self.m_groupBox.GetHwnd(), 0, 0);*/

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
	};
}
