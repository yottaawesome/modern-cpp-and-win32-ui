export module MultiControlSamples:Controls.RichEditControl;
import std;
import Win32;
import ModernWin32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class RichEdit
	{
	private:
		inline static const auto RichEditDllLoaded = 
			[] static -> bool
			{
				if (auto lib = Win32::LoadLibraryW(L"Msftedit.dll"); not lib)
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to load Msftedit.dll" };
				return true;
			}();
			
	public:
		struct CreateArgs
		{
			unsigned ControlId = NextControlId();
			int X = 0;
			int Y = 0;
			unsigned Width = 0;
			unsigned Height = 0;
			Win32::HWND Parent = nullptr;
			std::wstring ClassName = Win32::WindowClasses::RichEdit;
			Win32::DWORD Style = Win32::RichEdit::Styles::AutoVerticalScroll | Win32::RichEdit::Styles::Multiline;
			Win32::DWORD ExtendedStyle = Win32::WindowStylesExtended::ClientEdge;
		};

		RichEdit() = default;
		RichEdit(const CreateArgs&) {};

	protected:
		// MSFT rich edit control does not support the WM_CTLCOLORSTATIC message, so we use this mechanism to set the background color.
		auto OnControlCreated(this auto&& self) -> decltype(self)
		{
			Win32::SendMessageW(
				self.GetHwnd(),
				Win32::RichEdit::Messages::SetBackgroundColor,
				Win32::False,
				static_cast<Win32::LPARAM>(Win32::ToRgb(240, 240, 240))
			);
			return self;
		}
	};

	using RichEditControl = ControlWindow<RichEdit>;
}