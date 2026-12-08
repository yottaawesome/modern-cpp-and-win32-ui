export module MultiControlSamples:WindowMenu.ContextMenuBuilder;
import std;
import Win32;
import ModernWin32;
import :WindowMenu.Common;
import :WindowMenu.MenuCallbacks;

export namespace MultiControlSamples
{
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
		MenuCallbacks m_callbacks;
	};
}
