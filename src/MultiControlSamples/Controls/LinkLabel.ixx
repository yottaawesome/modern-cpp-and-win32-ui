export module MultiControlSamples:Controls.LinkLabel;
import std;
import Win32;
import ModernWin32;
import :Controls.ControlWindow;

export namespace  MultiControlSamples
{
	class LinkLabel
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
			std::wstring ClassName = Win32::WindowClasses::LinkLabel;
			Win32::DWORD Style = 0;
			Win32::DWORD ExtendedStyle = 0;
		};

	public:
		LinkLabel(const CreateArgs&) {}

	public:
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

		auto SetText(this auto&& self, const std::wstring& text) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				Win32::SetWindowTextW(hwnd, text.data());
			return self;
		}
	};

	using LinkLabelControl = ControlWindow<LinkLabel>;
}
