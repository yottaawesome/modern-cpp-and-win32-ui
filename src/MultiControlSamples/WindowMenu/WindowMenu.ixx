export module MultiControlSamples:WindowMenu;
import std;
import Win32;
import ModernWin32;

export namespace MultiControlSamples
{
	class PopupMenu
	{
	public:
		~PopupMenu() noexcept
		{
			if (HMenu)
				Win32::DestroyMenu(HMenu);
		}

		PopupMenu() = default;
		PopupMenu(const PopupMenu&) = delete;
		auto operator=(const PopupMenu&) -> PopupMenu & = delete;

		PopupMenu(PopupMenu&& other) noexcept
			: HMenu{ std::exchange(other.HMenu, nullptr) }
			, Title{ std::move(other.Title) }
		{ }

		std::wstring Title = L"Untitled";
		Win32::HMENU HMenu = Win32::CreatePopupMenu();

		auto AppendString(this auto&& self, unsigned id, const std::wstring& text) -> decltype(self)
		{
			Win32::AppendMenuW(HMenu, Win32::MenuFlags::String, id, text.data());
			return self;
		}

		auto AppendSeparator(this auto&& self) -> decltype(self)
		{
			Win32::AppendMenuW(HMenu, Win32::MenuFlags::Separator, 0, nullptr);
			return self;
		}

		auto Attach(this auto&& self, PopupMenu&& popupMenu) -> decltype(self)
		{
			Win32::AppendMenuW(HMenu, Win32::MenuFlags::Popup, reinterpret_cast<unsigned>(popupMenu.HMenu), popupMenu.Title.data());
			return self;
		}

		auto Detach(this auto&& self) -> decltype(self)
		{
			HMenu = nullptr;
			return self;
		}
	};

	class Menu
	{
	public:
		~Menu() noexcept
		{
			if (HMenu)
				Win32::DestroyMenu(HMenu);
		}

		Win32::HMENU HMenu = Win32::CreateMenu();
		std::vector<PopupMenu> PopupMenus;

		auto Attach(this auto&& self, PopupMenu&& popupMenu) -> decltype(self)
		{
			Win32::AppendMenuW(HMenu, Win32::MenuFlags::Popup, reinterpret_cast<unsigned>(popupMenu.HMenu), popupMenu.Title.data());
			PopupMenus.push_back(std::move(popupMenu));
			return self;
		}

		auto AttachToWindow(this auto&& self, Win32::HWND hwnd) -> decltype(self)
		{
			if (not hwnd)
				throw Error::RuntimeError{ "Invalid window handle passed to Menu::AttachToWindow()" };
			if (not Win32::SetMenu(hwnd, HMenu))
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to attach menu to window in Menu::AttachToWindow()" };

			// Once attached to a window, the menu is owned by the window 
			// and will be destroyed when the window is destroyed.
			for (auto&& submenu : PopupMenus)
				submenu.Detach();
			PopupMenus.clear();
			HMenu = nullptr;
			return self;
		}
	};
}