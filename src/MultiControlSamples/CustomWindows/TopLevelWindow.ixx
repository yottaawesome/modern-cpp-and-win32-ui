export module MultiControlSamples:TopLevelWindow;
import std;
import Win32;
import ModernWin32;
import :CustomWindow;
import :WindowMenu;

export namespace MultiControlSamples
{
	template<typename...TArgs>
	using CallbackFn = std::move_only_function<auto(TArgs...)->void>;

	struct TopLevelWindowCallbacks
	{
		CallbackFn<unsigned, unsigned> OnResizeFinished;
		CallbackFn<unsigned, unsigned> OnMaximized;
		CallbackFn<> OnMinimized;
		CallbackFn<unsigned, unsigned> OnRestoreOrResizing;
		CallbackFn<Win32::RECT, unsigned> OnDpiChanged;
		CallbackFn<unsigned> OnMenuCommand;
		CallbackFn<HWND, int, int> OnContextMenu;
	};

	class TopLevelWindow
	{
	public:
		struct CreateArgs
		{
			std::wstring ClassName = L"ProgressBarSamplesMainWindow";
			Win32::DWORD Style = Win32::WindowStyles::OverlappedWindow | Win32::WindowStyles::Visible;
			Win32::DWORD ExtendedStyle = 0;
			std::wstring Title = L"";
			int X = 0;
			int Y = 0;
			unsigned Width = 0;
			unsigned Height = 0;
			TopLevelWindowCallbacks Callbacks;
		};

	public:
		TopLevelWindow(CreateArgs&& args)
			: m_callbacks(std::move(args.Callbacks)) 
		{}

		//
		// No copy semantics
		TopLevelWindow(const TopLevelWindow&) = delete;
		auto operator=(const TopLevelWindow&) -> TopLevelWindow & = delete;

		//
		// Move semantics
		TopLevelWindow(TopLevelWindow&& other) noexcept = default;
		auto operator=(TopLevelWindow&& other) noexcept -> TopLevelWindow& = default;

		//
		// Public methods
	public:
		constexpr auto SetCallbacks(this auto&& self, TopLevelWindowCallbacks callbacks) noexcept -> decltype(self)
		{

			self.m_callbacks = std::move(callbacks);
			return self;
		}

		auto SetFontOnHierarchy(this auto&& self, Win32::HFONT font) -> decltype(self)
		{
			if (not self.GetHwnd())
				return self;

			Win32::SendMessageW(
				self.GetHwnd(),
				Win32::WindowMessages::SetFont,
				reinterpret_cast<Win32::WPARAM>(font),
				true
			);
			Win32::EnumChildWindows(
				self.GetHwnd(),
				[](Win32::HWND child, Win32::LPARAM fontValue) -> Win32::BOOL
				{
					Win32::SendMessageW(
						child, Win32::WindowMessages::SetFont, static_cast<Win32::WPARAM>(fontValue), true);
					return true;
				},
				reinterpret_cast<Win32::LPARAM>(font)
			);
			return self;
		}

		auto SetFontOnHierarchy(this auto&& self, unsigned dpi) -> decltype(self)
		{
			if (not self.GetHwnd())
				return self;

			auto font = Fonts::SystemFont.Get(dpi);
			self.SetFontOnHierarchy(font.get());
			self.m_font = std::move(font);
			return self;
		}

		auto SetFontOnHierarchy(this auto&& self) -> decltype(self)
		{
			if (not self.GetHwnd())
				return self;

			auto dpi = Win32::GetDpiForWindow(self.GetHwnd());
			auto font = Fonts::SystemFont.Get(dpi);
			self.SetFontOnHierarchy(font.get());
			self.m_font = std::move(font);
			return self;
		}

	protected:
		auto HandleMessage(
			this auto&& self, 
			Win32::HWND hwnd, 
			Win32::UINT msg, 
			Win32::WPARAM wParam, 
			Win32::LPARAM lParam
		) -> Win32::LRESULT
		{
			switch (msg)
			{
				case Win32::WindowMessages::UnhandledException:
				{
					Win32::PostQuitMessage(1);
					return 0;
				}

				case Win32::WindowMessages::Command:
				{
					if (auto originatingWindow = reinterpret_cast<Win32::HWND>(lParam); originatingWindow)
					{
						Win32::SendMessageW(originatingWindow, Win32::WindowMessages::ReflectedCommand, wParam, lParam);
						return 0;
					}
					// menu command
					else if (self.m_callbacks.OnMenuCommand)
					{
						self.m_callbacks.OnMenuCommand(static_cast<unsigned>(wParam));
					}
					return Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
				}

				case Win32::WindowMessages::ContextMenu:
				{
					auto x = static_cast<std::int16_t>(Win32::LoWord(lParam));
					auto y = static_cast<std::int16_t>(Win32::HiWord(lParam));
					auto originatingWindow = reinterpret_cast<Win32::HWND>(wParam);
					if (self.m_callbacks.OnContextMenu)
					{
						self.m_callbacks.OnContextMenu(originatingWindow, static_cast<int>(x), static_cast<int>(y));
						return 0;
					}
					return Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
				}

				case Win32::WindowMessages::Notify:
				{
					if (auto notification = reinterpret_cast<const Win32::NMHDR*>(lParam); notification and notification->hwndFrom)
						return Win32::SendMessageW(notification->hwndFrom, Win32::WindowMessages::ReflectedNotify, wParam, lParam);
					return Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
				}

				// End the application when the main window is destroyed
				case Win32::WindowMessages::Destroy:
				{
					Win32::PostQuitMessage(0);
					return 0;
				}

				case Win32::WindowMessages::Size:
				{
					auto newWidth = Win32::LoWord(lParam);
					auto newHeight = Win32::HiWord(lParam);

					switch (static_cast<Win32::WindowSizeType>(wParam))
					{
						case Win32::WindowSizeType::Restored:
						{
							self.m_callbacks.OnRestoreOrResizing ? self.m_callbacks.OnRestoreOrResizing(newWidth, newHeight) : void();
							break;
						}

						case Win32::WindowSizeType::Minimized:
						{
							self.m_callbacks.OnMinimized ? self.m_callbacks.OnMinimized() : void();
							break;
						}

						case Win32::WindowSizeType::Maximized:
						{
							self.m_callbacks.OnMaximized ? self.m_callbacks.OnMaximized(newWidth, newHeight) : void();
							break;
						}
					}
					return 0;
				}

				case Win32::WindowMessages::ExitSizeMove:
				{
					if (self.m_callbacks.OnResizeFinished)
					{
						auto rect = Win32::RECT{};
						Win32::GetClientRect(hwnd, &rect);
						self.m_callbacks.OnResizeFinished(static_cast<unsigned>(rect.right - rect.left), static_cast<unsigned>(rect.bottom - rect.top));
					}
					return 0;
				}

				case Win32::WindowMessages::Paint:
				{
					auto ps = Win32::PAINTSTRUCT{};
					auto hdc = Win32::BeginPaint(hwnd, &ps);
					Win32::EndPaint(hwnd, &ps);
					return 0;
				}

				case Win32::WindowMessages::DpiChanged:
				{
					auto dpi = Win32::HiWord(wParam);
					const auto suggested = reinterpret_cast<const Win32::RECT*>(lParam);

					Win32::SetWindowPos(
						hwnd,
						nullptr,
						suggested->left,
						suggested->top,
						suggested->right - suggested->left,
						suggested->bottom - suggested->top,
						Win32::SetWindowPosFlags::NoZOrder | Win32::SetWindowPosFlags::NoActivate);

					self.SetFontOnHierarchy(dpi);
					if (self.m_callbacks.OnDpiChanged)
						self.m_callbacks.OnDpiChanged(*suggested, dpi);
					return 0;
				}
			}

			return Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
		}

	protected:
		TopLevelWindowCallbacks m_callbacks;
		Raii::FontUniquePtr m_font;
	};
}