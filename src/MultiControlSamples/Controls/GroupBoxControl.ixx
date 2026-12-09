export module MultiControlSamples:Controls.GroupBoxControl;
import std;
import Win32;
import :Controls.ControlWindow;
import :WindowCapabilities;

export namespace MultiControlSamples
{
	struct GroupBox
	{
		struct CreateArgs
		{
			unsigned ControlId = NextControlId();
			std::wstring TitleOrText;
			int X = 0;
			int Y = 0;
			unsigned Width = 0;
			unsigned Height = 0;
			Win32::HWND Parent = nullptr;
			std::wstring ClassName = Win32::WindowClasses::Button;
			Win32::DWORD Style = 
				Win32::Button::Styles::GroupBox 
				// This style is required to ensure that the group box does not 
				// overpaint with other controls in the same parent window.
				// Group boxes are generally for visual organisation than true
				// functional grouping, so this style is appropriate.
				| Win32::WindowStyles::ClipSiblings;
			Win32::DWORD ExtendedStyle = 0;
		};

		GroupBox(auto&&)
		{}

		auto HandleMessage(
			this auto&& self, 
			Win32::HWND hwnd, 
			Win32::UINT msg, 
			Win32::WPARAM wParam, 
			Win32::LPARAM lParam
		) -> Win32::LRESULT
		{
			switch (msg)
			{
				case Win32::WindowMessages::EraseBackground:
				{
					auto rect = Win32::RECT{};
					Win32::GetClientRect(hwnd, &rect);

					auto hdc = reinterpret_cast<Win32::HDC>(wParam);
					if (Win32::Succeeded(Win32::DrawThemeParentBackground(hwnd, hdc, &rect)))
						return 1;

					// Fall back to filling with the panel's background brush.
					return 0;
				}
			}

			return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
		}
	};

	using GroupBoxControl = ControlWindow<GroupBox, SupportsText>;
}
