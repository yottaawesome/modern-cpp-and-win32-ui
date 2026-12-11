export module MultiControlSamples:App.ListViewPanel;
import std;
import ModernWin32;
import :Panel;
import :Controls;
import :App.SamplePanel;

namespace MultiControlSamples::ListViewStrings
{
	const auto SampleTitle = std::wstring{
LR"(List View (in progress))"
	};

	const auto AboutTextLabel = std::wstring{
LR"(List View (in progress))"
	};

	const auto TextDescription = std::wstring{
LR"(List Views display tabular data. They have a somewhat awkward API for row and cell manipulation, where ListView_InsertItem() is used to insert a row with the first cell's text, but then subsequent cells in the row require use of ListView_SetItem().)"
	};
}

export namespace MultiControlSamples
{
	class ListViewPanel : public SamplePanel
	{
	public:
		ListViewPanel(Win32::HWND parent)
			: SamplePanel{
				parent,
				ListViewStrings::SampleTitle,
				ListViewStrings::TextDescription,
				ListViewStrings::AboutTextLabel
			}
		{
			ApplyLayout();
		}

		auto ApplyLayout(this auto&& self) -> decltype(self)
		{
			self.SamplePanel::ApplyLayout(250);
			return self;
		}

		auto Show(this auto&& self) -> decltype(self)
		{
			self.m_panel.Show();
			return self;
		}

		auto Hide(this auto&& self) -> decltype(self)
		{
			self.m_panel.Hide();
			return self;
		}

		[[nodiscard]]
		auto GetMainControl(this auto&& self) noexcept -> Win32::HWND
		{
			return self.m_mainControl.GetHwnd();
		}

	private:
		ListViewControl m_mainControl =
			ListViewControl::CreateArgs{
				.X = 10,
				.Y = 10,
				.Width = 200,
				.Height = 30,
				.Parent = m_panel.GetHwnd(),

				.Columns = {
					Win32::LVCOLUMNW{
						.mask = Win32::ListView::ColumnFlag::Fmt | Win32::ListView::ColumnFlag::Width | Win32::ListView::ColumnFlag::Text | Win32::ListView::ColumnFlag::Subitem,
						.fmt = Win32::ListView::ColumnFormat::Left,
						.cx = 150,
						.pszText = const_cast<wchar_t*>(L"Name"),
						.iSubItem = 0
					},
					Win32::LVCOLUMNW{
						.mask = Win32::ListView::ColumnFlag::Fmt | Win32::ListView::ColumnFlag::Width | Win32::ListView::ColumnFlag::Text | Win32::ListView::ColumnFlag::Subitem,
						.fmt = Win32::ListView::ColumnFormat::Left,
						.cx = 100,
						.pszText = const_cast<wchar_t*>(L"Status"),
						.iSubItem = 1
					}
				},
				.Items = {
					Row{
						.Item = Win32::LVITEMW{
							.mask = Win32::ListView::ItemFlag::Text,
							.iItem = 0,
							.iSubItem = 0,
							.pszText = const_cast<wchar_t*>(L"Item 1")
						},
						.SubItems = { L"SubItem 1", L"SubItem 2" }
					},
				}
		};
	};
}