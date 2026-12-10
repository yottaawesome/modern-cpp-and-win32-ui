export module MultiControlSamples:App.RichEditPanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;
import :App.SamplePanel;

namespace MultiControlSamples::RichEditStrings
{
	constexpr auto RichTextDescription = std::wstring_view{ 
LR"(There are <a href="https://github.com/MicrosoftDocs/win32/blob/docs/desktop-src/Controls/about-rich-edit-controls.md">four different kinds</a> of rich edit controls; we only deal with Rich Edit 4.1 (MSFTEDIT_CLASS) from Msftedit.dll. This is the modern Unicode-enabled rich edit control.)" 
	};
}

export namespace MultiControlSamples
{
	class RichEditPanel : public SamplePanel
	{
	public:
		RichEditPanel(Win32::HWND parent)
			: SamplePanel{ 
				parent, 
				L"Rich Edit (in progress)", 
				std::wstring{RichEditStrings::RichTextDescription},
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