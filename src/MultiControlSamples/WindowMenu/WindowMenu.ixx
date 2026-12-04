export module MultiControlSamples:WindowMenu;
import std;
import Win32;
import ModernWin32;

export namespace MultiControlSamples
{
	[[nodiscard]]
	auto NextMenuId() noexcept -> unsigned
	{
		static auto nextId = 0u;
		return nextId++;
	}

	struct Item
	{
		std::wstring Text;
		unsigned Id = NextMenuId();
		std::move_only_function<auto(unsigned)->void> Callback;
	};

	class MenuBuilder
	{
	public:
		class PopupMenuBuilder
		{
		public:
			auto AppendItem(this auto&& self, const Item& item) -> PopupMenuBuilder
			{
				Win32::AppendMenuW(self.m_hMenu, Win32::MenuFlags::String, item.Id, item.Text.data());
				return self;
			}

			auto AppendString(this auto&& self, unsigned id, const std::wstring& text) -> decltype(self)
			{
				Win32::AppendMenuW(self.m_hMenu, Win32::MenuFlags::String, id, text.data());
				return self;
			}

			auto AppendSeparator(this auto&& self) -> decltype(self)
			{
				Win32::AppendMenuW(self.m_hMenu, Win32::MenuFlags::Separator, 0, nullptr);
				return self;
			}

			auto SetExitIconOnItem(this auto&& self, unsigned id) -> decltype(self)
			{
				auto info = Win32::MENUITEMINFOW{
					.cbSize = sizeof(Win32::MENUITEMINFOW),
					.fMask = Win32::MenuItemInfoMask::Bitmap,
					.hbmpItem = Win32::HbmMenu::PopupClose
				};
				Win32::SetMenuItemInfoW(self.m_hMenu, id, false, &info);
				return self;
			}

		private:
			friend class MenuBuilder;
			// Only the outer class can create instances of this class.
			PopupMenuBuilder() = default;

			[[nodiscard]]
			auto GetHMenu() const noexcept -> Win32::HMENU
			{
				return m_hMenu;
			}

			Win32::HMENU m_hMenu = 
				[] -> Win32::HMENU 
				{
					auto menu = Win32::CreatePopupMenu(); 
					return menu ? menu : throw Error::Win32Error{ Win32::GetLastError(), "Failed to create popup menu" };
				}();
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

		[[nodiscard]]
		auto CreatePopupMenu(const std::wstring& title) -> PopupMenuBuilder
		{
			if (not m_hMenu)
				throw Error::RuntimeError{ "No hMenu is present. Have you called Finish() twice?" };

			auto popupMenu = PopupMenuBuilder{ };
			Win32::AppendMenuW(
				m_hMenu,
				Win32::MenuFlags::Popup,
				reinterpret_cast<Win32::UINT_PTR>(popupMenu.GetHMenu()),
				title.data());
			return popupMenu;
		}

		auto Finish(this auto&& self) -> void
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
		}

	private:
		Win32::HWND m_owningWindow = nullptr;
		Win32::HMENU m_hMenu =
			[] -> Win32::HMENU
			{
				auto menu = Win32::CreateMenu();
				return menu ? menu : throw Error::Win32Error{ Win32::GetLastError(), "Failed to create menu" };
			}();
	};
}