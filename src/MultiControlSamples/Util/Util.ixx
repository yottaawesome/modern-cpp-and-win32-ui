export module MultiControlSamples:Util;
import std;
import Win32;

export namespace MultiControlSamples
{
	[[nodiscard]]
	constexpr auto DipToPixels(int value, unsigned dpi) noexcept -> int
	{
		return Win32::MulDiv(value, static_cast<int>(dpi), 96);
	}
}