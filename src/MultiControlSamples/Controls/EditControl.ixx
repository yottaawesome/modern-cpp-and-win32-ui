export module MultiControlSamples:Controls.EditControl;
import std;
import Win32;
import ModernWin32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class Edit
	{
	public:
		struct CreateArgs
		{
			unsigned ControlId = NextControlId();
			int X = 0;
			int Y = 0;
			unsigned Width = 0;
			unsigned Height = 0;
			Win32::HWND Parent = nullptr;
			std::wstring ClassName = Win32::WindowClasses::Edit;
			Win32::DWORD Style = 
				Win32::WindowStyles::VScroll
				| Win32::WindowStyles::Visible
				| Win32::EditControl::Styles::Left
				| Win32::EditControl::Styles::Multiline;;
			Win32::DWORD ExtendedStyle = Win32::WindowStylesExtended::ClientEdge;
		};

		constexpr Edit(const CreateArgs& args) noexcept
		{};


	protected:
		// MSFT rich edit control does not support the WM_CTLCOLORSTATIC message, so we use this mechanism to set the background color.
		auto OnControlCreated(this auto&& self, const CreateArgs& args) -> decltype(self)
		{
			return self;
		}
	};

	using RichEditControl = ControlWindow<Edit>;
}
