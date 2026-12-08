export module ModernWin32:Concepts;
import std;

export namespace ModernWin32
{
	template<typename TToMatch, typename...TArgs>
	concept OneOf = (std::same_as<TToMatch, TArgs> or ...);

	template<typename T>
	struct FalseType : std::false_type 
	{
		[[nodiscard]]
		consteval operator bool() const noexcept { return false; }
	};

	template<typename T>
	struct TagType
	{
		[[nodiscard]]
		consteval auto operator==(TagType<T>) const noexcept -> bool { return true; }
		[[nodiscard]]
		consteval auto operator==(auto) const noexcept -> bool { return false; }
	};

	template<typename...TArgs>
	struct Overload : TArgs...
	{
		using TArgs::operator()...;
	};
}