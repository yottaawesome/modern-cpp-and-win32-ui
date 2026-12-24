export module MultiControlSamples:WindowCapabilities.SupportsFonts;
import std;
import ModernWin32;

export namespace WindowCapabilities
{
	// Note that custom windows do not support font tracking by default, but standard controls do. If you want to support font tracking in a custom window, you need to handle the WM_GETFONT message and return the current font handle.
	struct SupportsFonts
	{
		auto SetFont(this auto&& self, Win32::HFONT font, bool redrawImmediately = true) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				if (not Win32::SendMessageW(hwnd, Win32::WindowMessages::SetFont, reinterpret_cast<Win32::WPARAM>(font), static_cast<Win32::LPARAM>(redrawImmediately)))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to set window font" };
			return self;
		}

		[[nodiscard]]
		auto GetFont(this auto&& self) noexcept -> Win32::HFONT
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
			{
				auto font = reinterpret_cast<Win32::HFONT>(Win32::SendMessageW(hwnd, Win32::WindowMessages::GetFont, 0, 0));
				// lack of a font indicates that the window is using the system font
				if (not font)
					return static_cast<Win32::HFONT>(Win32::GetStockObject(Win32::SystemFont));
				return font;
			}
			return nullptr;
		}
	};
}