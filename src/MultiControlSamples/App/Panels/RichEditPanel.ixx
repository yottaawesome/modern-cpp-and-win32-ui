export module MultiControlSamples:App.RichEditPanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;
import :App.SamplePanel;

namespace MultiControlSamples::RichEditStrings
{
	const auto SampleTitle = std::wstring{
LR"(Rich Edit (in progress))"
	};

	const auto AboutTextLabel = std::wstring{
LR"(Track Bar (in progress))"
	};

	const auto TextDescription = std::wstring{ 
LR"(There are <a href="https://github.com/MicrosoftDocs/win32/blob/docs/desktop-src/Controls/about-rich-edit-controls.md">four different kinds</a> of rich edit controls; this sample only demonstrates the Rich Edit 4.1 (MSFTEDIT_CLASS) class from Msftedit.dll. This is the modern Unicode-enabled rich edit control.)" 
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
				RichEditStrings::SampleTitle, 
				RichEditStrings::TextDescription,
				RichEditStrings::AboutTextLabel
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