export module MultiControlSamples:WindowMenu.Common;
import std;
import Win32;

export namespace MultiControlSamples
{
	using MenuCallback = std::move_only_function<auto()->void>;

	struct MenuItemOptions
	{
		Win32::HBITMAP Bitmap = nullptr;
	};
}