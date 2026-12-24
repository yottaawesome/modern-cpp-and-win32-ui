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

		auto SetCaretPosition(this auto&& self, int position) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				if (not Win32::SendMessageW(hwnd, Win32::EditControl::Messages::SetSelection, position, position))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to set caret position" };
			return self;
		}

		auto SetCaretPositionToBeginning(this auto&& self) -> decltype(self)
		{
			return self.SetCaretPosition(0);
		}

		auto SetCaretPositionToEnd(this auto&& self) -> decltype(self)
		{
			if (auto hwnd = self.GetHwnd(); hwnd)
				return self.SetCaretPosition(Win32::GetWindowTextLengthW(hwnd));
			return self;
		}

		[[nodiscard]]
		auto GetCurrentSelection(this auto&& self) -> std::pair<unsigned, unsigned>
		{
			auto start = Win32::DWORD{};
			auto end = Win32::DWORD{};
			if (auto hwnd = self.GetHwnd(); hwnd)
			{
				SendMessageW(hwnd, Win32::EditControl::Messages::GetSelection, reinterpret_cast<Win32::WPARAM>(&start), reinterpret_cast<Win32::LPARAM>(&end));
			}
			return { start, end };
		}

	protected:
		// MSFT rich edit control does not support the WM_CTLCOLORSTATIC message, so we use this mechanism to set the background color.
		auto OnControlCreated(this auto&& self, const CreateArgs& args) -> decltype(self)
		{
			return self;
		}
	};

	using RichEditControl = ControlWindow<Edit>;
}
