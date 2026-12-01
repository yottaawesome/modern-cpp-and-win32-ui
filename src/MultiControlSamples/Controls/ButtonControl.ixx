export module MultiControlSamples:Controls.ButtonControl;
import std;
import Win32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class Button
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
			std::wstring ClassName = Win32::WindowClasses::Button;
			Win32::DWORD Style = Win32::Button::Styles::DefPushButton;
			Win32::DWORD ExtendedStyle = 0;

			std::move_only_function<auto()->void> OnClick;
		};

		std::move_only_function<auto()->void> OnClick;
		
		Button(CreateArgs&& args) 
			: OnClick{ std::move(args.OnClick) }
		{ }

		Button(std::move_only_function<auto()->void> onClick)
			: OnClick{ std::move(onClick) }
		{ }

		auto HandleMessage(this auto&& self, Win32::HWND hwnd, Win32::UINT msg, Win32::WPARAM wParam, Win32::LPARAM lParam) -> Win32::LRESULT
		{
			switch (msg)
			{
				case Win32::WindowMessages::ReflectedCommand:
				{
					self.OnClick ? self.OnClick() : void();
					return 0;
				}

				case Win32::WindowMessages::DpiChangedAfterParent:
				{
					return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);;
				}
			}
			return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
		}
	};

	using ButtonControl = ControlWindow<Button>;
}