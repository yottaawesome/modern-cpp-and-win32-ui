export module MultiControlSamples:CustomWindow;
import std;
import Win32;
import :Error;

export namespace MultiControlSamples
{
	struct CustomWindowParams
	{
		std::wstring ClassName;
		Win32::DWORD Style = 0;
		Win32::DWORD ExtendedStyle = 0;
	};

	struct CustomWindowArgs
	{
		std::wstring Title;
		int X;
		int Y;
		unsigned Width;
		unsigned Height;
		Win32::HWND Parent;
	};

	struct CreateWindowArgs
	{
		std::wstring ClassName = L"";
		std::wstring Title = L"";
		Win32::DWORD ExtendedStyle = 0;
		Win32::DWORD Style = 0;
		int X = 0;
		int Y = 0;
		unsigned Width = 0;
		unsigned Height = 0;
		Win32::HWND Parent = nullptr;
	};

	template<typename TWindow> // GetWindowClassName() must be defined in TWindow
	class CustomWindow : public TWindow
	{
	public:
		using CreateArgs = typename TWindow::CreateArgs;

		~CustomWindow()
		{
			if (m_hwnd)
				Win32::DestroyWindow(m_hwnd);
		}

		CustomWindow(CreateArgs&& args, auto&&...additionalArgs)
			: TWindow{ std::forward<decltype(args)>(args), std::forward<decltype(additionalArgs)>(additionalArgs)... }
		{ 
			auto optionals =
				[](const auto& args) -> std::tuple<std::wstring, HWND>
				{
					auto tuple = std::tuple<std::wstring, HWND>{};
					if constexpr (requires { args.Title; })
						std::get<0>(tuple) = args.Title;
					if constexpr (requires { args.Parent; })
						std::get<1>(tuple) = args.Parent;
					return tuple;
				}(args);

			Initialize({
				.ClassName = args.ClassName,
				.Title = std::get<0>(optionals),
				.ExtendedStyle = args.ExtendedStyle,
				.Style = args.Style,
				.X = args.X,
				.Y = args.Y,
				.Width = args.Width,
				.Height = args.Height,
				.Parent = std::get<1>(optionals)
			});
		}

		CustomWindow(const CreateArgs& args, auto&&...additionalArgs)
			: TWindow{ std::forward<decltype(additionalArgs)>(additionalArgs)... }
		{
			auto defaultArgs = this->GetDefaultParams();

			auto optionals = 
				[](const auto& args) -> std::tuple<std::wstring, HWND>
				{
					auto tuple = std::tuple<std::wstring, HWND>{};
					if constexpr (requires { args.Title; })
						std::get<0>(tuple) = args.Title;
					if constexpr (requires { args.Parent; })
						std::get<1>(tuple) = args.Parent;
					return tuple;
				}(args);

			Initialize({
				.ClassName = args.ClassName,
				.Title = std::get<0>(optionals),
				.ExtendedStyle = args.ExtendedStyle,
				.Style = args.Style,
				.X = args.X,
				.Y = args.Y,
				.Width = args.Width,
				.Height = args.Height,
				.Parent = std::get<1>(optionals)
			});
		}

		// The window procedure retains this object's address in GWLP_USERDATA.
		CustomWindow(const CustomWindow&) = delete;
		auto operator=(const CustomWindow&) -> CustomWindow& = delete;
		CustomWindow(CustomWindow&&) = delete;
		auto operator=(CustomWindow&&) -> CustomWindow& = delete;

		//
		// Public methods
	public:
		[[nodiscard]]
		auto GetHwnd(this auto&& self) noexcept -> Win32::HWND
		{
			return self.m_hwnd;
		}

		[[nodiscard]]
		auto GetDpi(this auto&& self) -> unsigned
		{
			if (not self.m_hwnd)
				throw Error::RuntimeError{ "Cannot get DPI for a window that has not been created yet" };
			return Win32::GetDpiForWindow(self.m_hwnd);
		}

	protected:
		auto Initialize(this auto&& self, const CreateWindowArgs& args) -> decltype(self)
		{
			if (self.m_hwnd)
				return self;

			self.RegisterClass(args.ClassName).CreateWindow(args);
			return self;
		}

		auto RegisterClass(this auto&& self, const std::wstring& className) -> decltype(self)
		{
			using TWindowInstance = std::remove_cvref_t<decltype(self)>;

			constexpr auto WndProc =
				[](Win32::HWND hwnd, Win32::UINT msg, Win32::WPARAM wParam, Win32::LPARAM lParam) -> Win32::LRESULT
				{
					switch (msg)
					{
						// Attach the window instance to the window handle on creation, and detach it on destruction
						case Win32::WindowMessages::NonClientCreate:
						{
							auto createStruct = reinterpret_cast<Win32::CREATESTRUCTW*>(lParam);
							if (auto ptr = reinterpret_cast<TWindowInstance*>(createStruct->lpCreateParams); ptr)
							{
								Win32::SetWindowLongPtrW(hwnd, Win32::Gwlp::UserData, reinterpret_cast<Win32::LONG_PTR>(ptr));
								ptr->m_hwnd = hwnd;
							}
							return Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
						}

						// Detach the window instance from the window handle when the window is destroyed
						case Win32::WindowMessages::NonClientDestroy:
						{
							if (auto ptr = reinterpret_cast<TWindowInstance*>(Win32::GetWindowLongPtrW(hwnd, Win32::Gwlp::UserData)); ptr)
							{
								ptr->m_hwnd = nullptr;
								Win32::SetWindowLongPtrW(hwnd, Win32::Gwlp::UserData, 0);
							}
							return Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
						}

						case Win32::WindowMessages::UnhandledException:
						{
							auto ancestor = Win32::GetAncestor(hwnd, Win32::GetAncestorFlags::Root);
							// We're the top-level window, so we can handle the exception here
							if (ancestor and ancestor == hwnd) 
							{
								auto ptr = reinterpret_cast<TWindowInstance*>(Win32::GetWindowLongPtrW(hwnd, Win32::Gwlp::UserData));
								if (ptr)
								{
									return ptr->HandleMessage(hwnd, msg, wParam, lParam);
								}
								else
								{
									Win32::PostQuitMessage(1);
									return 0;
								}
							}
							// Pass the exception to the top-level window for handling
							else if (ancestor) 
							{
								Win32::SendMessageW(ancestor, msg, wParam, lParam);
								return 0;
							}
							// No ancestor found, so we can't handle the exception, post to quit the message loop
							else 
							{
								Win32::PostQuitMessage(1);
								return 0;
							}
						}

						default:
						{
							auto ptr = reinterpret_cast<TWindowInstance*>(Win32::GetWindowLongPtrW(hwnd, Win32::Gwlp::UserData));
							return ptr
								? ptr->HandleMessage(hwnd, msg, wParam, lParam)
								: Win32::DefWindowProcW(hwnd, msg, wParam, lParam);
						}
					}
				};

			auto wndclassEx = Win32::WNDCLASSEXW{
				.cbSize = sizeof(Win32::WNDCLASSEXW),
				.lpfnWndProc = WndProc,
				.hInstance = Win32::GetModuleHandleW(nullptr),
				.hCursor = Win32::LoadCursorW(nullptr, Win32::IdcArrow),
				.hbrBackground = (Win32::HBRUSH)(Win32::ColorWindow + 1),
				.lpszClassName = className.data()
			};
			if (not Win32::RegisterClassExW(&wndclassEx))
				if (auto errorCode = Win32::GetLastError(); errorCode != Win32::ErrorCodes::ClassAlreadyExists)
					throw Error::Win32Error{ errorCode, "Failed to register window class" };

			return self;
		}

		auto CreateWindow(this auto&& self, const CreateWindowArgs& args) -> decltype(self)
		{
			if (self.m_hwnd)
				return self;
			Win32::CreateWindowExW(
				args.ExtendedStyle,
				args.ClassName.data(),
				args.Title.data(),
				args.Style,
				args.X,
				args.Y,
				args.Width,
				args.Height,
				args.Parent,
				nullptr,
				Win32::GetModuleHandleW(nullptr),
				&self
			);
			if (not self.m_hwnd)
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to create window" };
			return self;
		}

	protected:
		Win32::HWND m_hwnd = nullptr;
	};
}
