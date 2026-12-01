export module MultiControlSamples:Layout.GridLayout;
import std;
import Win32;
import :Error;
import :Layout.Common;
import :Layout.Dimensions;

export namespace MultiControlSamples
{
	struct GridRow
	{
		[[nodiscard]]
		static constexpr auto Dip(std::int32_t height) noexcept -> GridRow
		{
			return GridRow{ height };
		}

		std::int32_t Height = 0;
	};

	enum class VerticalAlignment
	{
		Stretch,
		Top,
		Center,
		Bottom
	};

	enum class GridRowSizing
	{
		Equal,
		Content
	};

	struct GridItemOptions
	{
		// Non-stretched axes keep the current outer size, even if it exceeds the cell.
		HorizontalAlignment Horizontal = HorizontalAlignment::Stretch;
		VerticalAlignment Vertical = VerticalAlignment::Stretch;
	};

	// Equal-sized cells by default; added controls stretch to fill their cells.
	// GridLayout{ referenceHwnd, LayoutBounds::Client }
	//     .Rows({ GridRow::Dip(24), GridRow::Dip(32) }).Columns(2)
	//     .RowGapDip(8).ColumnGapDip(8)
	//     .PaddingDip({ .Left = 12, .Top = 24, .Right = 12, .Bottom = 12 })
	//     .Add(firstHwnd, 0, 0).Add(secondHwnd, 1, 0, 1, 2).Apply();
	// Handles are borrowed, and the reference need not be a control's parent.
	// For group boxes, reserve caption space with top padding.
	template<typename TLayoutBounds = LayoutBounds::ClientType>
	class GridLayout
	{
	public:
		GridLayout(Win32::HWND referenceWindow, TLayoutBounds bounds)
			: m_referenceWindow{ referenceWindow }, m_bounds{ bounds }
		{}

		// Snapshots referenceRect in coordinateWindow's client coordinates; null means screen coordinates.
		GridLayout(Win32::HWND coordinateWindow, Win32::RECT referenceRect)
			: m_referenceWindow{ coordinateWindow }, m_referenceRect{ referenceRect }
		{}

		// Defaults to one row and column. Counts must be positive; configure before Add().
		auto Rows(std::int32_t count) -> GridLayout&
		{
			if (count <= 0)
				throw Error::RuntimeError{ "Grid row count must be positive" };
			m_rows = count;
			m_rowDefinitions.clear();
			return *this;
		}

		auto Rows(std::initializer_list<GridRow> rows) -> GridLayout&
		{
			if (rows.size() == 0)
				throw Error::RuntimeError{ "Grid row definitions must not be empty" };
			if (rows.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
				throw Error::RuntimeError{ "Grid row count is too large" };
			if (std::ranges::any_of(rows, [](GridRow row) { return row.Height < 0; }))
				throw Error::RuntimeError{ "Grid DIP row heights must be non-negative" };
			m_rows = static_cast<std::int32_t>(rows.size());
			m_rowDefinitions.assign(rows);
			return *this;
		}

		auto Columns(std::int32_t count) -> GridLayout&
		{
			if (count <= 0)
				throw Error::RuntimeError{ "Grid column count must be positive" };
			m_columns = count;
			return *this;
		}

		// Padding and gaps are non-negative pixel values.
		auto Padding(Margins padding) -> GridLayout&
		{
			if (padding.Left < 0 or padding.Top < 0 or padding.Right < 0 or padding.Bottom < 0)
				throw Error::RuntimeError{ "Grid padding must be non-negative" };
			m_padding = padding;
			m_paddingIsDip = false;
			return *this;
		}

		auto PaddingDip(Margins padding) -> GridLayout&
		{
			if (padding.Left < 0 or padding.Top < 0 or padding.Right < 0 or padding.Bottom < 0)
				throw Error::RuntimeError{ "Grid DIP padding must be non-negative" };
			m_padding = padding;
			m_paddingIsDip = true;
			return *this;
		}

		auto RowGap(std::int32_t gap) -> GridLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Grid row gap must be non-negative" };
			m_rowGap = gap;
			m_rowGapIsDip = false;
			return *this;
		}

		auto RowGapDip(std::int32_t gap) -> GridLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Grid DIP row gap must be non-negative" };
			m_rowGap = gap;
			m_rowGapIsDip = true;
			return *this;
		}

		// Content-sized rows use the maximum current outer height of their controls.
		// They overflow vertically rather than shrinking when the content is too tall.
		auto RowSizing(GridRowSizing sizing) -> GridLayout&
		{
			if (sizing < GridRowSizing::Equal or sizing > GridRowSizing::Content)
				throw Error::RuntimeError{ "Invalid grid row sizing" };
			m_rowSizing = sizing;
			m_rowDefinitions.clear();
			return *this;
		}

		auto ColumnGap(std::int32_t gap) -> GridLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Grid column gap must be non-negative" };
			m_columnGap = gap;
			m_columnGapIsDip = false;
			return *this;
		}

		auto ColumnGapDip(std::int32_t gap) -> GridLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Grid DIP column gap must be non-negative" };
			m_columnGap = gap;
			m_columnGapIsDip = true;
			return *this;
		}

		// Indices are zero-based; spans count cells and include the gaps between them.
		// To fill a row, start at column zero and span the configured column count.
		// Adding a control does not move or resize it.
		auto Add(
			Win32::HWND window,
			std::int32_t row,
			std::int32_t column,
			std::int32_t rowSpan = 1,
			std::int32_t columnSpan = 1
		) -> GridLayout&
		{
			return Add(window, row, column, rowSpan, columnSpan, GridItemOptions{});
		}

		auto Add(
			Win32::HWND window,
			std::int32_t row,
			std::int32_t column,
			std::int32_t rowSpan,
			std::int32_t columnSpan,
			GridItemOptions options
		) -> GridLayout&
		{
			ValidateCell(row, column, rowSpan, columnSpan);
			if (options.Horizontal < HorizontalAlignment::Stretch or options.Horizontal > HorizontalAlignment::Right)
				throw Error::RuntimeError{ "Invalid horizontal grid alignment" };
			if (options.Vertical < VerticalAlignment::Stretch or options.Vertical > VerticalAlignment::Bottom)
				throw Error::RuntimeError{ "Invalid vertical grid alignment" };
			m_placements.push_back({ window, row, column, rowSpan, columnSpan, options });
			return *this;
		}

		auto Add(
			Win32::HWND window,
			std::int32_t row,
			std::int32_t column,
			GridItemOptions options
		) -> GridLayout&
		{
			return Add(window, row, column, 1, 1, options);
		}

		// Re-reads window bounds; explicit rectangles retain their supplied coordinates.
		// Reuse from OnResize after all windows exist.
		// Equal-sized cells collapse when space runs out; padding and gaps stay fixed.
		void Apply() const
		{
			// Counts can change after Add(); validate every cell before moving any control.
			for (const auto& placement : m_placements)
				ValidateCell(placement.Row, placement.Column, placement.RowSpan, placement.ColumnSpan);

			auto referenceRect = m_referenceRect
				? MapBounds(*m_referenceRect, m_referenceWindow, nullptr)
				: GetBounds(m_referenceWindow, m_bounds, nullptr);

			auto dpi = std::optional<unsigned>{};
			auto getDpi = [&]() -> unsigned
				{
					if (dpi)
						return *dpi;
					if (not m_referenceWindow)
						throw Error::RuntimeError{ "DPI-aware grid values require a reference window" };
					dpi = Win32::GetDpiForWindow(m_referenceWindow);
					if (*dpi == 0)
						throw Error::RuntimeError{ "Failed to retrieve grid reference window DPI" };
					return *dpi;
				};
			auto padding = m_padding;
			if (m_paddingIsDip)
			{
				auto currentDpi = getDpi();
				padding = {
					.Left = DipToPixels(padding.Left, currentDpi),
					.Top = DipToPixels(padding.Top, currentDpi),
					.Right = DipToPixels(padding.Right, currentDpi),
					.Bottom = DipToPixels(padding.Bottom, currentDpi)
				};
			}
			auto rowGap = m_rowGapIsDip ? DipToPixels(m_rowGap, getDpi()) : m_rowGap;
			auto columnGap = m_columnGapIsDip ? DipToPixels(m_columnGap, getDpi()) : m_columnGap;

			auto rowHeights = std::vector<std::int64_t>{};
			auto rowTops = std::vector<std::int64_t>{};
			if (not m_rowDefinitions.empty())
			{
				auto currentDpi = getDpi();
				rowHeights.reserve(m_rowDefinitions.size());
				for (auto row : m_rowDefinitions)
					rowHeights.push_back(ClampSize(DipToPixels(row.Height, currentDpi)));
			}
			else if (m_rowSizing == GridRowSizing::Content)
			{
				rowHeights.resize(m_rows);
				auto preferredHeights = std::vector<std::int64_t>{};
				preferredHeights.reserve(m_placements.size());
				for (const auto& placement : m_placements)
				{
					auto parent = Win32::GetParent(placement.Window);
					auto current = GetBounds(placement.Window, LayoutBounds::Outer, parent);
					auto preferredHeight = ClampSize(
						static_cast<std::int64_t>(current.bottom) - current.top);
					preferredHeights.push_back(preferredHeight);
					if (placement.RowSpan == 1)
						rowHeights[placement.Row] = std::max(rowHeights[placement.Row], preferredHeight);
				}

				// Ensure spanning controls fit after single-row controls establish the base heights.
				for (auto placementIndex = std::size_t{}; placementIndex < m_placements.size(); ++placementIndex)
				{
					const auto& placement = m_placements[placementIndex];
					if (placement.RowSpan == 1)
						continue;

					auto spanHeight = static_cast<std::int64_t>(rowGap) * (placement.RowSpan - 1);
					for (auto row = placement.Row; row < placement.Row + placement.RowSpan; ++row)
						spanHeight += rowHeights[row];
					auto deficit = preferredHeights[placementIndex] - spanHeight;
					if (deficit <= 0)
						continue;

					// Cumulative division distributes rounding pixels without losing any height.
					for (auto offset = std::int32_t{}; offset < placement.RowSpan; ++offset)
					{
						auto previous = deficit * offset / placement.RowSpan;
						auto next = deficit * (offset + 1) / placement.RowSpan;
						rowHeights[placement.Row + offset] += next - previous;
					}
				}

			}
			if (not rowHeights.empty())
			{
				rowTops.resize(m_rows);
				for (auto row = std::int32_t{ 1 }; row < m_rows; ++row)
					rowTops[row] = rowTops[row - 1] + rowHeights[row - 1] + rowGap;
			}

			for (const auto& placement : m_placements)
			{
				auto parent = Win32::GetParent(placement.Window);
				auto rect = MapBounds(referenceRect, nullptr, parent);
				auto width = std::max<std::int64_t>(0,
					static_cast<std::int64_t>(rect.right) - rect.left - padding.Left - padding.Right
					- static_cast<std::int64_t>(columnGap) * (m_columns - 1));

				// Cumulative boundaries distribute rounding pixels without leaving unused space.
				auto left = width * placement.Column / m_columns;
				auto right = width * (static_cast<std::int64_t>(placement.Column) + placement.ColumnSpan) / m_columns;
				auto top = std::int64_t{};
				auto cellHeight = std::int64_t{};
				if (rowHeights.empty())
				{
					auto height = std::max<std::int64_t>(0,
						static_cast<std::int64_t>(rect.bottom) - rect.top - padding.Top - padding.Bottom
						- static_cast<std::int64_t>(rowGap) * (m_rows - 1));
					auto rowTop = height * placement.Row / m_rows;
					auto bottom = height * (static_cast<std::int64_t>(placement.Row) + placement.RowSpan) / m_rows;
					top = rowTop + static_cast<std::int64_t>(rowGap) * placement.Row;
					cellHeight = ClampSize(bottom - rowTop
						+ static_cast<std::int64_t>(rowGap) * (placement.RowSpan - 1));
				}
				else
				{
					top = rowTops[placement.Row];
					cellHeight = static_cast<std::int64_t>(rowGap) * (placement.RowSpan - 1);
					for (auto row = placement.Row; row < placement.Row + placement.RowSpan; ++row)
						cellHeight += rowHeights[row];
					cellHeight = ClampSize(cellHeight);
				}
				auto x = static_cast<std::int64_t>(rect.left) + padding.Left + left
					+ static_cast<std::int64_t>(columnGap) * placement.Column;
				auto y = static_cast<std::int64_t>(rect.top) + padding.Top + top;
				auto cellWidth = ClampSize(right - left
					+ static_cast<std::int64_t>(columnGap) * (placement.ColumnSpan - 1));
				auto controlWidth = cellWidth;
				auto controlHeight = cellHeight;
				if (placement.Options.Horizontal != HorizontalAlignment::Stretch
					or placement.Options.Vertical != VerticalAlignment::Stretch)
				{
					auto current = GetBounds(placement.Window, LayoutBounds::Outer, parent);
					if (placement.Options.Horizontal != HorizontalAlignment::Stretch)
						controlWidth = ClampSize(static_cast<std::int64_t>(current.right) - current.left);
					if (placement.Options.Vertical != VerticalAlignment::Stretch)
						controlHeight = ClampSize(static_cast<std::int64_t>(current.bottom) - current.top);
				}
				if (placement.Options.Horizontal == HorizontalAlignment::Center)
					x += (cellWidth - controlWidth) / 2;
				else if (placement.Options.Horizontal == HorizontalAlignment::Right)
					x += cellWidth - controlWidth;
				if (placement.Options.Vertical == VerticalAlignment::Center)
					y += (cellHeight - controlHeight) / 2;
				else if (placement.Options.Vertical == VerticalAlignment::Bottom)
					y += cellHeight - controlHeight;
				auto success = Win32::SetWindowPos(
					placement.Window,
					nullptr,
					ClampPosition(x),
					ClampPosition(y),
					static_cast<int>(controlWidth),
					static_cast<int>(controlHeight),
					Win32::SetWindowPosFlags::NoZOrder | Win32::SetWindowPosFlags::NoActivate);
				if (not success)
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to apply grid layout" };
			}
		}

	private:
		struct Placement
		{
			Win32::HWND Window;
			std::int32_t Row;
			std::int32_t Column;
			std::int32_t RowSpan;
			std::int32_t ColumnSpan;
			GridItemOptions Options;
		};

		void ValidateCell(
			std::int32_t row, std::int32_t column, std::int32_t rowSpan, std::int32_t columnSpan
		) const
		{
			if (rowSpan <= 0 or columnSpan <= 0)
				throw Error::RuntimeError{ "Grid spans must be positive" };
			// Subtract from the counts to avoid overflowing an index plus its span.
			if (row < 0 or row >= m_rows or column < 0 or column >= m_columns
				or rowSpan > m_rows - row or columnSpan > m_columns - column)
				throw Error::RuntimeError{ "Grid cell span is outside the configured rows and columns" };
		}

	private:
		Win32::HWND m_referenceWindow;
		TLayoutBounds m_bounds;
		std::optional<Win32::RECT> m_referenceRect;
		std::int32_t m_rows = 1;
		std::int32_t m_columns = 1;
		Margins m_padding{};
		bool m_paddingIsDip = false;
		std::int32_t m_rowGap = 0;
		bool m_rowGapIsDip = false;
		std::int32_t m_columnGap = 0;
		bool m_columnGapIsDip = false;
		GridRowSizing m_rowSizing = GridRowSizing::Equal;
		std::vector<GridRow> m_rowDefinitions;
		std::vector<Placement> m_placements;
	};
}