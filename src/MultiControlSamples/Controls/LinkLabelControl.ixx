export module MultiControlSamples:Controls.LinkLabelControl;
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
			std::wstring TitleOrText;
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
		LinkLabel(const CreateArgs& args) 
			: m_controlId{args.ControlId} 
		{}

	public:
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
				case Win32::WindowMessages::SetFont:
				{
					auto result = Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
					// SysLink updates its normal and underlined fonts but may not repaint them.
					// This can cause visual corruption and garbled text when moving the window
					// between different monitors.
					if (auto redrawImmediately = lParam == Win32::True; redrawImmediately)
					{
						Win32::InvalidateRect(hwnd, nullptr, true);
					}
					return result;
				}

				case Win32::WindowMessages::ReflectedNotify:
				{
					auto pnmh = reinterpret_cast<Win32::NMHDR*>(lParam);
					if (not pnmh or pnmh->code != Win32::NotificationCodes::Clicked)
					{
						return 0;
					}

					auto pNMLink = reinterpret_cast<Win32::NMLINK*>(lParam);

					// Open URL in default browser
					if (auto url = std::wstring_view{ pNMLink->item.szUrl }; url.size() > 0)
					{
						Win32::ShellExecuteW(nullptr, L"open", pNMLink->item.szUrl, nullptr, nullptr, Win32::ShowWindowFlags::ShowNormal);
					}
					else if (auto id = std::wstring_view{ pNMLink->item.szID }; id == L"settings")
					{
						// Some other internal action based on the controls id
					}
					return 0;
				}
			}
			return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
		}

		auto SetText(this auto&& self, const std::wstring& text) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				Win32::SetWindowTextW(hwnd, text.data());
			return self;
		}

		[[nodiscard]]
		constexpr auto GetId(this const LinkLabel& self) noexcept -> unsigned
		{
			return self.m_controlId;
		}

	protected:
		unsigned m_controlId = 0;
	};

	using LinkLabelControl = ControlWindow<LinkLabel>;
}
