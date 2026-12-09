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
			this->ApplyLayout();
		}

		[[nodiscard]]
		auto GetMainControl(this auto&& self) noexcept -> Win32::HWND
		{
			return nullptr;// self.m_progressBar.GetHwnd();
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