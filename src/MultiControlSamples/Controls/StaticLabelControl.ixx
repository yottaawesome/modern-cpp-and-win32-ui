export module MultiControlSamples:Controls.StaticLabelControl;
import std;
import Win32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class StaticLabel
	{
	public:
		static inline constexpr auto HasTitleOrText = true;

		constexpr auto GetDefaultParams(this auto&&) noexcept -> ControlParams
		{
			return ControlParams{
				.ClassName = Win32::WindowClasses::Static,
				.Style = 0,
				.ExtendedStyle = 0
			};
		}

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

	using StaticLabelControl = ControlWindow<StaticLabel>;
}
