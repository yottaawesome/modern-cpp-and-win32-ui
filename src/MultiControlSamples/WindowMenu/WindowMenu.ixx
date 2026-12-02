export module MultiControlSamples:WindowMenu;
import std;
import Win32;
import ModernWin32;

export namespace MultiControlSamples
{
	class PopupMenuBuilder
	{
	public:
		~PopupMenuBuilder() noexcept
		{
			if (HMenu)
				Win32::DestroyMenu(HMenu);
		}

		PopupMenuBuilder() = default;
		PopupMenuBuilder(const PopupMenuBuilder&) = delete;
		auto operator=(const PopupMenuBuilder&) -> PopupMenuBuilder & = delete;

		PopupMenuBuilder(PopupMenuBuilder&& other) noexcept
			: HMenu{ std::exchange(other.HMenu, nullptr) }
			, Title{ std::move(other.Title) }
		{ }

		PopupMenuBuilder(const std::wstring& title) noexcept
			: HMenu{ Win32::CreatePopupMenu() }
			, Title{ title }
		{}

		auto AppendString(this auto&& self, unsigned id, const std::wstring& text) -> decltype(self)
		{
			Win32::AppendMenuW(self.HMenu, Win32::MenuFlags::String, id, text.data());
			return self;
		}

		auto AppendSeparator(this auto&& self) -> decltype(self)
		{
			Win32::AppendMenuW(HMenu, Win32::MenuFlags::Separator, 0, nullptr);
			return self;
		}

		auto SetExitIconOnItem(this auto&& self, unsigned id) -> decltype(self)
		{
			auto info = Win32::MENUITEMINFOW{
				.cbSize = sizeof(Win32::MENUITEMINFOW),
				.fMask = Win32::MenuItemInfoMask::Bitmap,
				.hbmpItem = Win32::HbmMenu::PopupClose
			};
			Win32::SetMenuItemInfoW(self.HMenu, id, false, &info);
			return self;
		}

		[[nodiscard]]
		auto Detach(this auto&& self) -> Win32::HMENU
		{
			return std::exchange(self.HMenu, nullptr);
		}

		[[nodiscard]]
		auto GetHMenu() const -> Win32::HMENU
		{
			return HMenu;
		}

		[[nodiscard]]
		auto GetTitle(this auto&& self) -> decltype(auto)
		{
			return std::forward_like<decltype(self)>(self.Title);
		}

	protected:
		Win32::HMENU HMenu = Win32::CreatePopupMenu();
		std::wstring Title = L"Untitled";
	};

	class MenuBuilder
	{
	public:
		~MenuBuilder() noexcept
		{
			if (HMenu)
				Win32::DestroyMenu(HMenu);
		}

		Win32::HMENU HMenu = Win32::CreateMenu();
		std::vector<PopupMenuBuilder> PopupMenus;

		auto Attach(this auto&& self, PopupMenuBuilder&& popupMenu) -> decltype(self)
		{
			Win32::AppendMenuW(
				self.HMenu, 
				Win32::MenuFlags::Popup, 
				reinterpret_cast<Win32::UINT_PTR>(popupMenu.GetHMenu()), 
				popupMenu.GetTitle().data());
			self.PopupMenus.push_back(std::move(popupMenu));
			return self;
		}

		auto AttachToWindow(this auto&& self, Win32::HWND hwnd) -> decltype(self)
		{
			if (not hwnd)
				throw Error::RuntimeError{ "Invalid window handle passed to Menu::AttachToWindow()" };
			if (not Win32::SetMenu(hwnd, self.HMenu))
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to attach menu to window in Menu::AttachToWindow()" };

			/*auto info = Win32::MENUINFO{
				.cbSize = sizeof(Win32::MENUINFO),
				.fMask = Win32::MenuInfoMask::BackgroundColor | Win32::MenuInfoMask::ApplyToSubMenus,
				.hbrBack = static_cast<Win32::HBRUSH>(Win32::GetStockObject(Win32::StockBrushes::GrayBrush)),
			};
			Win32::SetMenuInfo(self.HMenu, &info);*/

			// Once attached to a window, the menu is owned by the window 
			// and will be destroyed when the window is destroyed.
			for (auto&& submenu : self.PopupMenus)
				auto dummy = submenu.Detach();
			self.PopupMenus.clear();
			self.HMenu = nullptr;
			return self;
		}
	};
}