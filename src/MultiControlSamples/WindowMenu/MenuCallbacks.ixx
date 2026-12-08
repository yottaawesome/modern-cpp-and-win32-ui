export module MultiControlSamples:WindowMenu.MenuCallbacks;
import std;
import Win32;
import ModernWin32;
import :WindowMenu.Common;

namespace MultiControlSamples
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