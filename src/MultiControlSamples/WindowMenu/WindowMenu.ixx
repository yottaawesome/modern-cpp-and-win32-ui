export module MultiControlSamples:WindowMenu;
import std;
import Win32;
import ModernWin32;

export namespace MultiControlSamples
{
	using MenuCallback = std::move_only_function<auto()->void>;

	struct MenuItemOptions
	{
		Win32::HBITMAP Bitmap = nullptr;
	};

	namespace Detail
	{
		class MenuCallbacks
		{
		public:
			auto AppendItem(
				Win32::HMENU menu,
				std::wstring_view text,
				MenuCallback callback,
				MenuItemOptions options) -> void
			{
				if (not callback)
					throw Error::RuntimeError{ "Cannot append a menu item without a callback" };
				if (m_callbacks.size() >= 0xffffu)
					throw Error::RuntimeError{ "Too many menu commands" };

				auto commandId = static_cast<unsigned>(m_callbacks.size() + 1);
				auto itemText = std::wstring{ text };
				if (not Win32::AppendMenuW(menu, Win32::MenuFlags::String, commandId, itemText.data()))
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to append menu item" };

				if (options.Bitmap)
				{
					auto info = Win32::MENUITEMINFOW{
						.cbSize = sizeof(Win32::MENUITEMINFOW),
						.fMask = Win32::MenuItemInfoMask::Bitmap,
						.hbmpItem = options.Bitmap
					};
					if (not Win32::SetMenuItemInfoW(menu, commandId, false, &info))
						throw Error::Win32Error{ Win32::GetLastError(), "Failed to set menu item bitmap" };
				}

				m_callbacks.emplace_back(std::move(callback));
			}

			auto Invoke(unsigned commandId) -> void
			{
				if (commandId == 0 or commandId > m_callbacks.size())
					throw Error::RuntimeError{ "Unknown menu command ID" };

				auto& callback = m_callbacks.at(commandId - 1);
				if (not callback)
					throw Error::RuntimeError{ "No callback registered for menu command" };

				callback();
			}

		private:
			std::vector<MenuCallback> m_callbacks;
		};
	}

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

		explicit Menu(Detail::MenuCallbacks&& callbacks) noexcept
			: m_callbacks{ std::move(callbacks) }
		{}

		Detail::MenuCallbacks m_callbacks;
	};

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
				throw Error::RuntimeError{"Invalid owning window"};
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
		Detail::MenuCallbacks m_callbacks;
	};

	class ContextMenuBuilder
	{
	public:
		struct TrackOptions
		{
			Win32::DWORD Flags = Win32::TrackPopupMenuFlags::LeftButton;
			int X = 0;
			int Y = 0;
		};

		explicit ContextMenuBuilder(Win32::HWND owningWindow)
			: m_owningWindow{ owningWindow }
		{
			if (not m_owningWindow)
				throw Error::RuntimeError{ "Invalid owning window" };

			m_hMenu = Win32::CreatePopupMenu();
			if (not m_hMenu)
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to create context menu" };
		}

		~ContextMenuBuilder() noexcept
		{
			if (m_hMenu)
				Win32::DestroyMenu(m_hMenu);
		}

		ContextMenuBuilder(const ContextMenuBuilder&) = delete;
		ContextMenuBuilder& operator=(const ContextMenuBuilder&) = delete;

		auto Item(
			this auto&& self,
			std::wstring_view text,
			MenuCallback callback,
			MenuItemOptions options = {}) -> decltype(self)
		{
			self.m_callbacks.AppendItem(self.m_hMenu, text, std::move(callback), options);
			return self;
		}

		auto Separator(this auto&& self) -> decltype(self)
		{
			if (not Win32::AppendMenuW(self.m_hMenu, Win32::MenuFlags::Separator, 0, nullptr))
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to append context menu separator" };
			return self;
		}

		auto Track(this auto&& self, TrackOptions options = {}) -> void
		{
			auto commandId = Win32::TrackPopupMenu(
				self.m_hMenu,
				options.Flags | Win32::TrackPopupMenuFlags::ReturnCommand,
				options.X, options.Y, 0,
				self.m_owningWindow,
				nullptr);

			if (commandId == 0)
				return;
			self.m_callbacks.Invoke(commandId);
		}

	private:
		Win32::HWND m_owningWindow = nullptr;
		Win32::HMENU m_hMenu = nullptr;
		Detail::MenuCallbacks m_callbacks;
	};
}
