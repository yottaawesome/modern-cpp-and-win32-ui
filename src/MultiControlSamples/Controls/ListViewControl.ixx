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

	public:
		constexpr ListView(const CreateArgs&) noexcept
		{};

	public:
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

		auto SetExtendedListViewStyle(this auto&& self, Win32::DWORD exStyle) noexcept -> void
		{
			Win32::ListView::SetExtendedListViewStyle(self.GetHwnd(), exStyle);
		}

		auto AddRow(this auto&& self, const Row& row) noexcept -> void
		{
			const auto index = Win32::ListView::GetColumnCount(self.GetHwnd());
			Win32::ListView::InsertItem(self.GetHwnd(), index, 0, row.Item.pszText);
			for (auto j = 0; j < row.SubItems.size(); ++j)
			{
				Win32::ListView::SetItemText(self.GetHwnd(), index, j, row.SubItems[j]);
			}
		}

		auto SetText(this auto&& self, int row, int column, std::wstring_view text) noexcept -> void
		{
			Win32::ListView::SetItemText(self.GetHwnd(), row, column, text);
		}

	protected:
		auto ResizeColumns(this auto&& self, Win32::HWND hwnd = self.GetHwnd()) noexcept -> void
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
		}
	};

	using ListViewControl = ControlWindow<ListView>;
}