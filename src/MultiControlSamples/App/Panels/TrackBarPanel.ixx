export module MultiControlSamples:App.TrackBarPanel;
import std;
import Win32;
import :Panel;
import :Controls;
import :App.SamplePanel;

namespace MultiControlSamples::TrackBarStrings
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
	class TrackBarPanel : public SamplePanel
	{
	public:
		TrackBarPanel(Win32::HWND parent)
			: SamplePanel{
				parent,
				TrackBarStrings::SampleTitle,
				TrackBarStrings::TextDescription,
				TrackBarStrings::AboutTextLabel
			}
		{
			ApplyLayout();
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.SamplePanel::ApplyLayout();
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
			return self.m_trackBar.GetHwnd();
		}

	private:
		TrackBarControl m_trackBar =
			TrackBarControl::CreateArgs{
				.X = 10,
				.Y = 10,
				.Width = 200,
				.Height = 30,
				.Parent = m_panel.GetHwnd()
			};
	};
}