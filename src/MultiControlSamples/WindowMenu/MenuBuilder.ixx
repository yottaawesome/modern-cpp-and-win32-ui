export module MultiControlSamples:WindowMenu.MenuBuilder;
import std;
import Win32;
import ModernWin32;
import :WindowMenu.Common;
import :WindowMenu.MenuCallbacks;
import :WindowMenu.Menu;

export namespace MultiControlSamples
{
	class MenuBuilder
	{
	public:
		class PopupMenuBuilder
		{
		public:
			auto Item(
				this auto&& self,
				std::wstring_view text,
				MenuCallback callback,
				MenuItemOptions options = {}) -> decltype(self)
			{
				self.m_owner.m_callbacks.AppendItem(self.m_hMenu, text, std::move(callback), options);
				return self;
			}

			auto Separator(this auto&& self) -> decltype(self)
			{
				if (not Win32::AppendMenuW(self.m_hMenu, Win32::MenuFlags::Separator, 0, nullptr))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to append menu separator" };
				return self;
			}

		private:
			friend class MenuBuilder;

			PopupMenuBuilder(MenuBuilder& owner, Win32::HMENU menu) noexcept
				: m_owner{ owner }, m_hMenu{ menu }
			{}

			MenuBuilder& m_owner;
			Win32::HMENU m_hMenu = nullptr;
		};

	public:
		~MenuBuilder() noexcept
		{
			if (m_hMenu)
				Win32::DestroyMenu(m_hMenu);
		}

		MenuBuilder(Win32::HWND owningWindow)
			: m_owningWindow{ owningWindow }
		{
			if (not m_owningWindow)
				throw Error::RuntimeError{ "Invalid owning window" };
		}

		MenuBuilder(const MenuBuilder&) = delete;
		MenuBuilder& operator=(const MenuBuilder&) = delete;

		auto Popup(
			this auto&& self,
			std::wstring_view title,
			std::invocable<PopupMenuBuilder&> auto&& configure) -> decltype(self)
		{
			if (not self.m_hMenu)
				throw Error::RuntimeError{ "No hMenu is present. Have you called Finish() twice?" };

			auto popupTitle = std::wstring{ title };
			auto popupMenu = Win32::CreatePopupMenu();
			if (not popupMenu)
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to create popup menu" };

			if (not Win32::AppendMenuW(
				self.m_hMenu,
				Win32::MenuFlags::Popup,
				reinterpret_cast<Win32::UINT_PTR>(popupMenu),
				popupTitle.data()))
			{
				auto error = Win32::GetLastError();
				Win32::DestroyMenu(popupMenu);
				throw Error::Win32Error{ error, "Failed to append popup menu" };
			}

			auto popupBuilder = PopupMenuBuilder{ self, popupMenu };
			std::invoke(
				std::forward<decltype(configure)>(configure),
				popupBuilder);
			return self;
		}

		[[nodiscard]]
		auto Finish(this auto&& self) -> Menu
		{
			if (not self.m_hMenu)
				throw Error::RuntimeError{ "No hMenu is present. Have you called Finish() twice?" };

			if (not self.m_owningWindow)
				throw Error::RuntimeError{ "Invalid window handle passed to Menu::AttachToWindow()" };
			if (not Win32::SetMenu(self.m_owningWindow, self.m_hMenu))
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to attach menu to window in Menu::AttachToWindow()" };
			// Once attached to a window, the menu is owned by the window
			self.m_hMenu = nullptr;
			self.m_owningWindow = nullptr;
			return Menu{ std::move(self.m_callbacks) };
		}

	private:
		Win32::HWND m_owningWindow = nullptr;
		Win32::HMENU m_hMenu =
			[] -> Win32::HMENU
			{
				auto menu = Win32::CreateMenu();
				return menu ? menu : throw Error::Win32Error{ Win32::GetLastError(), "Failed to create menu" };
			}();
		MenuCallbacks m_callbacks;
	};
}
