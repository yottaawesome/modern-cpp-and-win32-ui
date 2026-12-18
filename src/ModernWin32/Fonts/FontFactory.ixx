export module ModernWin32:Fonts.FontFactory;
import std;
import Win32;
import :Raii;

export namespace Fonts
{
	template<std::invocable<unsigned> CreateFn>
	struct FontFactory
	{
		constexpr FontFactory(CreateFn fn) noexcept                                              { }

		[[nodiscard]]
		constexpr auto Get(unsigned dpi) const -> Raii::FontUniquePtr
		{
			return Raii::FontUniquePtr{ std::invoke(CreateFn(), dpi) };
		}

		[[nodiscard]]
		constexpr auto operator()(unsigned dpi) const -> Raii::FontUniquePtr
		{
			return Get(dpi);
		}
	};
}
