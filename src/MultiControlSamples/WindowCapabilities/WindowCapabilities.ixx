export module MultiControlSamples:WindowCapabilities;
import std;
import ModernWin32;

export namespace MultiControlSamples
{
	struct SupportsText
	{
		auto SetText(this auto&& self, const std::wstring& text) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				if (not Win32::SetWindowTextW(hwnd, text.c_str()))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to set window text" };
			return self;
		}

		[[nodiscard]]
		auto GetText(this auto&& self) -> std::wstring
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
			{
				auto length = Win32::GetWindowTextLengthW(hwnd);
				if (length == 0)
					return {};
				auto text = std::wstring(length, '\0');
				if (not Win32::GetWindowTextW(hwnd, text.data(), static_cast<int>(text.size() + 1)))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to get window text" };
				return text;
			}
			return {};
		}

		auto SetFont(this auto&& self, Win32::HFONT font, bool redrawImmediately = true) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				if (not Win32::SendMessageW(hwnd, Win32::WindowMessages::SetFont, reinterpret_cast<Win32::WPARAM>(font), static_cast<Win32::LPARAM>(redrawImmediately)))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to set window font" };
			return self;
		}
	};
}