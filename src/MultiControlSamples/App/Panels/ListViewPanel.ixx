export module MultiControlSamples:App.ListViewPanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;
import :App.SamplePanel;

namespace MultiControlSamples::ListViewStrings
{
	const auto SampleTitle = std::wstring{
LR"(List View (in progress))"
	};

	const auto AboutTextLabel = std::wstring{
LR"(List View (in progress))"
	};

	const auto TextDescription = std::wstring{
LR"(About list views.)"
	};
}

export namespace MultiControlSamples
{
	class ListViewPanel : public SamplePanel
	{
	public:
		ListViewPanel(Win32::HWND parent)
			: SamplePanel{
				parent,
				ListViewStrings::SampleTitle,
				ListViewStrings::TextDescription,
				ListViewStrings::AboutTextLabel
			}
		{
			ApplyLayout();
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.SamplePanel::ApplyLayout(250);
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

		[[nodiscard]]
		auto GetMainControl(this auto&& self) noexcept -> Win32::HWND
		{
			return self.m_mainControl.GetHwnd();
		}

	private:
		ListViewControl m_mainControl =
			ListViewControl::CreateArgs{
				.X = 10,
				.Y = 10,
				.Width = 200,
				.Height = 30,
				.Parent = m_panel.GetHwnd()
		};
	};
}