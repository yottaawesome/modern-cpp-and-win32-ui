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
			: SamplePanel{ 
				parent, 
				L"Rich Edit (in progress)", 
				L"Rich Edit (in progress)",
				L"About Rich Edit"
			}
		{
			ApplyLayout();
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.SamplePanel::ApplyLayout(250);
			return self;
		}

		[[nodiscard]]
		auto GetMainControl(this auto&& self) noexcept -> Win32::HWND
		{
			return self.m_richEdit.GetHwnd();
		}

	private:
		RichEditControl m_richEdit =
			RichEditControl::CreateArgs{
				.X = 10,
				.Y = 10,
				.Width = 200,
				.Height = 30,
				.Parent = m_panel.GetHwnd()
			};
	};
}