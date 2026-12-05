export module MultiControlSamples:Controls.TrackBarControl;
import std;
import Win32;
import ModernWin32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class TrackBar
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
			std::wstring ClassName = Win32::WindowClasses::TrackBar;
			Win32::DWORD Style = 0;
			Win32::DWORD ExtendedStyle = 0;
		};

	public:
		TrackBar(const CreateArgs& args)
			: m_controlId{ args.ControlId }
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
			return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
		}

		[[nodiscard]]
		constexpr auto GetId(this const TrackBar& self) noexcept -> unsigned
		{
			return self.m_controlId;
		}

	protected:
		unsigned m_controlId = 0;
	};

	using TrackBarControl = ControlWindow<TrackBar>;
}