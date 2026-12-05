export module MultiControlSamples:Font.FontFactory;
import std;
import ModernWin32;
import Win32;

export namespace MultiControlSamples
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
