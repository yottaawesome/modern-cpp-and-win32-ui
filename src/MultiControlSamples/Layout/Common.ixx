export module MultiControlSamples:Layout.Common;
import std;
import Win32;
import :Error;

export namespace MultiControlSamples
{
	enum class HorizontalAlignment
	{
		Stretch,
		Left,
		Center,
		Right
	};

	struct Margins
	{
		std::int32_t Left = 0;
		std::int32_t Top = 0;
		std::int32_t Right = 0;
		std::int32_t Bottom = 0;
	};

	enum class LayoutBounds
	{
		Client,
		Outer
	};

	[[nodiscard]]
	auto MapBounds(Win32::RECT rect, Win32::HWND from, Win32::HWND to) -> Win32::RECT
	{
		Win32::SetLastError(0);
		if (Win32::MapWindowPoints(from, to, reinterpret_cast<Win32::POINT*>(&rect), 2) == 0)
			if (auto lastError = Win32::GetLastError(); lastError != 0)
				throw Error::Win32Error{ lastError, "Failed to map layout bounds" };
		return rect;
	}

	[[nodiscard]]
	auto GetBounds(Win32::HWND window, LayoutBounds bounds, Win32::HWND parent) -> Win32::RECT
	{
		auto rect = Win32::RECT{};
		auto coordinateWindow = Win32::HWND{};
		if (bounds == LayoutBounds::Client)
		{
			if (not Win32::GetClientRect(window, &rect))
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to retrieve layout client bounds" };
			coordinateWindow = window;
		}
		else if (not Win32::GetWindowRect(window, &rect))
			throw Error::Win32Error{ Win32::GetLastError(), "Failed to retrieve layout window bounds" };

		return MapBounds(rect, coordinateWindow, parent);
	}

	[[nodiscard]]
	auto ClampSize(std::int64_t value) noexcept -> std::int64_t
	{
		return std::clamp<std::int64_t>(value, 0, std::numeric_limits<int>::max());
	}

	[[nodiscard]]
	auto ClampPosition(std::int64_t value) noexcept -> int
	{
		return static_cast<int>(std::clamp<std::int64_t>(
			value, std::numeric_limits<int>::min(), std::numeric_limits<int>::max()));
	}
}