export module MultiControlSamples:Concepts;
import std;

export namespace MultiControlSamples
{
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