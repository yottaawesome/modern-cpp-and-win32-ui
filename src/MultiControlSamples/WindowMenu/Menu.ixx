export module MultiControlSamples:WindowMenu.Menu;
import std;
import :WindowMenu.MenuCallbacks;

export namespace MultiControlSamples
{
	class Menu
	{
	public:
		Menu() = default;
		Menu(const Menu&) = delete;
		Menu& operator=(const Menu&) = delete;
		Menu(Menu&&) noexcept = default;
		Menu& operator=(Menu&&) noexcept = default;

		auto Invoke(unsigned commandId) -> void
		{
			m_callbacks.Invoke(commandId);
		}

	private:
		friend class MenuBuilder;

		explicit Menu(MenuCallbacks&& callbacks) noexcept
			: m_callbacks{ std::move(callbacks) }
		{}

		MenuCallbacks m_callbacks;
	};
}