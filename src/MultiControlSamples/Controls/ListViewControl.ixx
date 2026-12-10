export module MultiControlSamples:Controls.ListViewControl;
import std;
import Win32;
import ModernWin32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	class ListView
	{
	public:
		static inline constexpr auto DefaultBackgroundColor = Win32::ToRgb(240, 240, 240);

		struct CreateArgs
		{
			unsigned ControlId = NextControlId();
			int X = 0;
			int Y = 0;
			unsigned Width = 0;
			unsigned Height = 0;
			Win32::HWND Parent = nullptr;
			std::wstring ClassName = Win32::WindowClasses::ListView;
			Win32::DWORD Style = Win32::ListView::Styles::ShowSelAlways | Win32::ListView::Styles::Report;
			Win32::DWORD ExtendedStyle = 0;
			Win32::COLORREF BackgroundColor = DefaultBackgroundColor;
		};

		constexpr ListView(const CreateArgs&) noexcept
		{};

	protected:
		auto OnControlCreated(this auto&& self) noexcept -> void
		{
			Win32::ListView::SetExtendedListViewStyle(
				self.GetHwnd(),
				Win32::ListView::ExtendedStyles::FullRowSelect |
				Win32::ListView::ExtendedStyles::GridLines |
				Win32::ListView::ExtendedStyles::DoubleBuffer
			);

			// Insert Columns
			Win32::LVCOLUMNW lvc{};
			lvc.mask = Win32::ListView::ColumnFlag::Fmt | Win32::ListView::ColumnFlag::Width | Win32::ListView::ColumnFlag::Text | Win32::ListView::ColumnFlag::Subitem;
			lvc.fmt = Win32::ListView::ColumnFormat::Left;

			wchar_t col0[] = L"Name";
			lvc.iSubItem = 0;
			lvc.cx = 150;
			lvc.pszText = col0;
			Win32::ListView::InsertColumn(self.GetHwnd(), 0, lvc);

			wchar_t col1[] = L"Status";
			lvc.iSubItem = 1;
			lvc.cx = 100;
			lvc.pszText = col1;
			Win32::ListView::InsertColumn(self.GetHwnd(), 1, lvc);

			Win32::LVITEMW lvi{};
			lvi.mask = Win32::ListView::ItemFlag::Text;
			lvi.iItem = 0;
			lvi.iSubItem = 0;
			wchar_t itemText[] = L"Item 1";
			lvi.pszText = itemText;
			Win32::ListView::InsertItem(self.GetHwnd(), lvi);
		}
	};

	using ListViewControl = ControlWindow<ListView>;
}