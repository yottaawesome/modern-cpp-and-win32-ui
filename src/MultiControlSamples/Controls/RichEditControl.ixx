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
		static inline constexpr auto DefaultBackgroundColor = Win32::ToRgb(240, 240, 240);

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
			Win32::COLORREF BackgroundColor = DefaultBackgroundColor;
		};

		constexpr RichEdit(const CreateArgs& args) noexcept 
			: m_backgroundColor{args.BackgroundColor} 
		{};

		constexpr auto SetBackgroundColor(this auto&& self, Win32::COLORREF color) noexcept -> void
		{
			self.m_backgroundColor = color;
			if not consteval
			{
				self.SetBackgroundColor();
			}
		}

		[[nodiscard]]
		constexpr auto GetBackgroundColor() const noexcept -> Win32::COLORREF
		{
			return m_backgroundColor;
		}

	protected:
		auto SetBackgroundColor(this auto&& self) noexcept -> void
		{
			Win32::SendMessageW(
				self.GetHwnd(),
				Win32::RichEdit::Messages::SetBackgroundColor,
				Win32::False,
				static_cast<Win32::LPARAM>(self.m_backgroundColor)
			);
		}

		// MSFT rich edit control does not support the WM_CTLCOLORSTATIC message, so we use this mechanism to set the background color.
		auto OnControlCreated(this auto&& self, const CreateArgs& args) -> decltype(self)
		{
			self.SetBackgroundColor();
			return self;
		}

		Win32::COLORREF m_backgroundColor = Win32::ToRgb(240, 240, 240);
	};

	using RichEditControl = ControlWindow<RichEdit>;
}

namespace
{
	template<typename T>
	struct Test : T
	{
		constexpr Test(const typename T::CreateArgs& args)
			: T{ args }
		{}

		constexpr auto GetHwnd() const noexcept -> Win32::HWND
		{
			return nullptr;
		}
	};

	using TestRichEdit = Test<MultiControlSamples::RichEdit>;

	static_assert(
		[] -> bool 
		{
			auto richEdit = TestRichEdit{ MultiControlSamples::RichEdit::CreateArgs{ .ControlId = 1 } };

			if (richEdit.GetBackgroundColor() != MultiControlSamples::RichEdit::DefaultBackgroundColor)
				throw "Expected default background color to be light gray";

			richEdit.SetBackgroundColor(Win32::ToRgb(255, 0, 0));
			if (richEdit.GetBackgroundColor() != Win32::ToRgb(255, 0, 0))
				throw "Expected background color to be red";

			return true;
		}()
	);
}