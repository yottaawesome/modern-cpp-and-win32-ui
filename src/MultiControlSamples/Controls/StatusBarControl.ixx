export module MultiControlSamples:Controls.StatusBarControl;
import std;
import Win32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class StatusBar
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
			std::wstring ClassName = Win32::WindowClasses::StatusBar;
			Win32::DWORD Style = Win32::StatusBar::Styles::SizeGrip;
			Win32::DWORD ExtendedStyle = 0;
		};

		StatusBar(const CreateArgs&) {};
		StatusBar() = default;

		auto Split(this auto&& self, std::same_as<int> auto...sizes) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				Win32::SendMessageW(hwnd, Win32::StatusBar::Messages::SetParts, sizeof...(sizes), reinterpret_cast<Win32::LPARAM>(std::array{ sizes... }.data()));
			return self;
		}

		auto SetText(this auto&& self, int partIndex, std::wstring_view text) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				Win32::SendMessageW(hwnd, Win32::StatusBar::Messages::SetText, partIndex, reinterpret_cast<Win32::LPARAM>(text.data()));
			return self;
		}

		auto Resize(this auto&& self) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				Win32::SendMessageW(hwnd, Win32::WindowMessages::Size, 0, 0);
			return self;
		}

		auto HandleMessage(
			this auto&& self, 
			Win32::HWND hwnd, 
			Win32::UINT msg, 
			Win32::WPARAM wParam, 
			Win32::LPARAM lParam
		) -> std::optional<Win32::LRESULT>
		{
			return std::nullopt;
		}
	};
	using StatusBarControl = ControlWindow<StatusBar>;
}