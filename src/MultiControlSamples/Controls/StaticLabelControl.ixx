export module MultiControlSamples:Controls.StaticLabelControl;
import std;
import Win32;
import ModernWin32;
import :WindowCapabilities;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class StaticLabel
	{
	public:
		struct CreateArgs
		{
			unsigned ControlId = NextControlId();
			std::wstring TitleOrText;
			int X = 0;
			int Y = 0;
			Win32::DWORD Width = 0;
			Win32::DWORD Height = 0;
			Win32::HWND Parent = nullptr;
			std::wstring ClassName = Win32::WindowClasses::Static;
			Win32::DWORD Style = 0;
			Win32::DWORD ExtendedStyle = 0;
		};

		StaticLabel(const CreateArgs&) {};

		auto HandleMessage(
			this auto&& self, 
			Win32::HWND hwnd, 
			Win32::UINT msg, 
			Win32::WPARAM wParam, 
			Win32::LPARAM lParam
		) -> Win32::LRESULT
		{
			return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
		}
	};

	using StaticLabelControl = ControlWindow<StaticLabel, SupportsText>;
}
