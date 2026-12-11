export module MultiControlSamples:Controls.ListViewControl;
import std;
import Win32;
import ModernWin32;
import :Controls.ControlWindow;

export namespace MultiControlSamples
{
	struct Row
	{
		Win32::LVITEMW Item;
		std::vector<std::wstring> SubItems;
	};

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
			Win32::DWORD ExtendedStyle = Win32::WindowStylesExtended::ClientEdge;

			Win32::DWORD ExtendedListViewStyle =
				Win32::ListView::ExtendedStyles::FullRowSelect |
				Win32::ListView::ExtendedStyles::GridLines |
				Win32::ListView::ExtendedStyles::DoubleBuffer;
			std::vector<Win32::LVCOLUMNW> Columns;
			std::vector<Row> Items;
		};

		constexpr ListView(const CreateArgs&) noexcept
		{};

		auto HandleMessage(
			this auto&& self,
			Win32::HWND hwnd,
			Win32::UINT message,
			Win32::WPARAM,
			Win32::LPARAM
		) noexcept -> std::optional<Win32::LRESULT>
		{
			if (message == Win32::WindowMessages::Size)
				self.ResizeColumns(hwnd);

			return std::nullopt;
		}

	protected:
		auto ResizeColumns(Win32::HWND hwnd) noexcept -> void
		{
			auto rect = Win32::RECT{};
			Win32::GetClientRect(hwnd, &rect);

			const auto width = rect.right - rect.left;

			auto totalColumns = Win32::ListView::GetColumnCount(hwnd);
			if (totalColumns == 0)
				return;

			auto columnWidth = width / totalColumns;
			for (auto i = 0; i < totalColumns; ++i)
			{
				Win32::ListView::SetColumnWidth(hwnd, i, columnWidth);
			}
		}

		auto OnControlCreated(this auto&& self, const CreateArgs& args) noexcept -> void
		{
			if (args.ExtendedListViewStyle)
			{
				Win32::ListView::SetExtendedListViewStyle(self.GetHwnd(), args.ExtendedListViewStyle);
			}
			
			for (auto i = 0; i < args.Columns.size(); ++i)
			{
				Win32::ListView::InsertColumn(self.GetHwnd(), i, args.Columns[i]);
			}

			for (auto i = 0; i < args.Items.size(); ++i)
			{
				Win32::ListView::InsertItem(self.GetHwnd(), i, 0, args.Items[i].Item.pszText);
				for (auto j = 0; j < args.Items[i].SubItems.size(); ++j)
				{
					Win32::ListView::SetItemText(self.GetHwnd(), i, j, args.Items[i].SubItems[j]);
				}
			}

			//// Insert Columns
			//auto name = std::wstring_view{ L"Name" };
			//auto lvc = Win32::LVCOLUMNW{
			//	.mask =
			//		Win32::ListView::ColumnFlag::Fmt 
			//		| Win32::ListView::ColumnFlag::Width 
			//		| Win32::ListView::ColumnFlag::Text 
			//		| Win32::ListView::ColumnFlag::Subitem,
			//	.fmt = Win32::ListView::ColumnFormat::Left,
			//	.cx = 150,
			//	.pszText = const_cast<wchar_t*>(name.data()),
			//	.iSubItem = 0,
			//};
			//Win32::ListView::InsertColumn(self.GetHwnd(), 0, lvc);

			//wchar_t col1[] = L"Status";
			//lvc.iSubItem = 1;
			//lvc.cx = 100;
			//lvc.pszText = col1;
			//Win32::ListView::InsertColumn(self.GetHwnd(), 1, lvc);

			//Win32::LVITEMW lvi{};
			//lvi.mask = Win32::ListView::ItemFlag::Text;
			//lvi.iItem = 0;
			//lvi.iSubItem = 0;
			//wchar_t itemText[] = L"Item 1";
			//lvi.pszText = itemText;
			//Win32::ListView::InsertItem(self.GetHwnd(), lvi);
		}
	};

	using ListViewControl = ControlWindow<ListView>;
}