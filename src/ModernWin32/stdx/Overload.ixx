export module stdx:Overload;

export namespace stdx
{
	template<typename...Ts>
	struct Overload : public Ts...
	{
		using Ts::operator()...;
	};
}
