export module MultiControlSamples:Controls.ControlWindow;
import std;
import Win32;
import ModernWin32;

export namespace MultiControlSamples
{
	auto NextControlId() -> unsigned
	{
		static auto s_nextControlId = 1u;
		return s_nextControlId++;
	}

	struct ControlParams
	{
		std::wstring ClassName;
		Win32::DWORD Style = 0;
		Win32::DWORD ExtendedStyle = 0;
	};

	template<typename T>
	concept CreateArgsLike = requires(T t)
	{
		{ t.ControlId } -> std::convertible_to<unsigned>;
		{ t.X } -> std::convertible_to<int>;
		{ t.Y } -> std::convertible_to<int>;
		{ t.Width } -> std::convertible_to<Win32::DWORD>;
		{ t.Height } -> std::convertible_to<Win32::DWORD>;
		{ t.Parent } -> std::convertible_to<Win32::HWND>;
	};

	template<typename T>
	concept ControlBaseType = requires(T t)
	{
		{ t.HandleMessage(
			std::declval<Win32::HWND>(), 
			std::declval<Win32::UINT>(), 
			std::declval<Win32::WPARAM>(), 
			std::declval<Win32::LPARAM>()) 
		} -> std::same_as<Win32::LRESULT>;
		typename T::CreateArgs;
		requires CreateArgsLike<typename T::CreateArgs>;
	};

	template<ControlBaseType TDerived, typename... TCapabilities>
	class ControlWindow : public TDerived, public TCapabilities...
	{
	public:
		using CreateArgs = typename TDerived::CreateArgs;

	public:
		~ControlWindow()
		{
			if (m_hwnd)
				Win32::DestroyWindow(m_hwnd);
		}

		// The subclass callback retains this object's address.
		ControlWindow(const ControlWindow&) = delete;
		auto operator=(const ControlWindow&) -> ControlWindow& = delete;
		ControlWindow(ControlWindow&&) = delete;
		auto operator=(ControlWindow&&) -> ControlWindow& = delete;

		ControlWindow(CreateArgs&& args, auto&&... additionalArgs) 
			requires std::constructible_from<TDerived, decltype(args), decltype(additionalArgs)...>
			: TDerived{ std::forward<decltype(args)>(args), std::forward<decltype(additionalArgs)>(additionalArgs)... }
		{
			Initialize(
				args.ControlId,
				args.ClassName,
				[](CreateArgs& args) static noexcept -> std::wstring
				{
					if constexpr (requires { args.TitleOrText; })
						return args.TitleOrText;
					return {};
				}(args),
				args.ExtendedStyle,
				args.Style,
				args.X,
				args.Y,
				args.Width,
				args.Height,
				args.Parent
			);
		}

		ControlWindow(const CreateArgs& args, auto&&... additionalArgs) 
			requires std::constructible_from<TDerived, decltype(args), decltype(additionalArgs)...>
			: TDerived{ args, std::forward<decltype(additionalArgs)>(additionalArgs)... }
		{
			Initialize(
				args.ControlId,
				args.ClassName,
				[](CreateArgs& args) static noexcept -> std::wstring
				{
					if constexpr (requires { args.TitleOrText; })
						return args.TitleOrText;
					return {};
				}(args),
				args.ExtendedStyle,
				args.Style,
				args.X,
				args.Y,
				args.Width,
				args.Height,
				args.Parent
			);
		}

	public:
		[[nodiscard]]
		auto GetHwnd(this auto&& self) noexcept -> Win32::HWND
		{
			return self.m_hwnd;
		}

		auto Invalidate(this auto&& self) -> decltype(self)
		{
			if (not self.GetHwnd())
				return self;
			Win32::InvalidateRect(self.GetHwnd(), nullptr, true);
			return self;
		}

		auto SetBounds(
			this auto&& self,
			int x,
			int y,
			unsigned width,
			unsigned height
		) -> decltype(self)
		{
			if (self.m_hwnd)
			{
				Win32::SetWindowPos(
					self.m_hwnd,
					nullptr,
					x,
					y,
					width,
					height,
					Win32::SetWindowPosFlags::NoZOrder | Win32::SetWindowPosFlags::NoActivate
				);
			}
			return self;
		}

	protected:
		auto Initialize(
			this auto&& self, 
			unsigned controlId,
			const std::wstring& className,
			const std::wstring& title,
			Win32::DWORD extendedStyle,
			Win32::DWORD style,
			int x,
			int y,
			Win32::DWORD width,
			Win32::DWORD height,
			Win32::HWND parent
		) -> decltype(self)
		{
			self.m_hwnd = 
				Win32::CreateWindowExW(
					extendedStyle,
					className.data(),
					title.data(),
					Win32::WindowStyles::Child | Win32::WindowStyles::Visible | style,
					x,
					y,
					width,
					height,
					parent,
					reinterpret_cast<Win32::HMENU>(static_cast<Win32::ULONG_PTR>(controlId)),
					Win32::GetModuleHandleW(nullptr),
					&self
				);
			if (not self.m_hwnd)
			{
				throw Error::Win32Error{ Win32::GetLastError(), "Failed to create window" };
			}
			if (not Win32::SetWindowSubclass(self.m_hwnd, ControlProc, 0, reinterpret_cast<Win32::DWORD_PTR>(&self)))
			{
				Win32::DestroyWindow(std::exchange(self.m_hwnd, nullptr));
				throw Error::RuntimeError{ "Failed to subclass control window" };
			}
			return self;
		}

	private:
		static auto ControlProc(
			Win32::HWND hwnd,
			Win32::UINT msg,
			Win32::WPARAM wParam,
			Win32::LPARAM lParam,
			Win32::UINT_PTR subclassId,
			Win32::DWORD_PTR dwRefData
		) noexcept -> Win32::LRESULT
		try
		{
			if (auto ptr = reinterpret_cast<ControlWindow*>(dwRefData); not ptr)
			{
				return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
			}
			else switch (msg)
			{
				case Win32::WindowMessages::NonClientDestroy:
				{
					ptr->m_hwnd = nullptr;
					Win32::RemoveWindowSubclass(hwnd, ControlProc, subclassId);
					return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
				}

				default:
				{
					return ptr->HandleMessage(hwnd, msg, wParam, lParam);
				}
			}
		}
		catch (...)
		{
			auto ancestor = Win32::GetAncestor(hwnd, Win32::GetAncestorFlags::Root);
			if (ancestor)
			{
				auto exception = std::current_exception();
				Win32::SendMessageW(
					ancestor,
					Win32::WindowMessages::UnhandledException,
					msg,
					reinterpret_cast<Win32::LPARAM>(&exception)
				);
			}
			return Win32::DefSubclassProc(hwnd, msg, wParam, lParam);
		}

	protected:
		Win32::HWND m_hwnd = nullptr;
	};
}