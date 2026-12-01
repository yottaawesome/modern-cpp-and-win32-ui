export module MultiControlSamples:Layout.UniformRowLayout;
import std;
import Win32;
import :Error;
import :Layout.Common;
import :Layout.Dimensions;
import :Layout.GridLayout;

export namespace MultiControlSamples
{
	// Each row divides its available width into independently uniform columns.
	// UniformRowLayout{ referenceHwnd, LayoutBounds::Client }
	//     .Rows({ GridTrack::Dip(40), GridTrack::Dip(40) })
	//     .Columns({ 4, 3 })
	//     .RowGapDip(8).ColumnGapDip(8)
	//     .Add(firstHwnd, 0, 0).Add(secondHwnd, 1, 0).Apply();
	// Handles are borrowed, and the reference need not be a control's parent.
	template<typename TLayoutBounds = LayoutBounds::ClientType>
	class UniformRowLayout
	{
	public:
		UniformRowLayout(Win32::HWND referenceWindow, TLayoutBounds bounds)
			: m_referenceWindow{ referenceWindow }, m_bounds{ bounds }
		{}

		// Snapshots referenceRect in coordinateWindow's client coordinates; null means screen coordinates.
		UniformRowLayout(Win32::HWND coordinateWindow, Win32::RECT referenceRect)
			: m_referenceWindow{ coordinateWindow }, m_referenceRect{ referenceRect }
		{}

		// Defaults to one row with one column. Configure rows before columns and before Add().
		auto Rows(std::int32_t count) -> UniformRowLayout&
		{
			if (count <= 0)
				throw Error::RuntimeError{ "Uniform row count must be positive" };
			if (count != m_rows)
				m_rowGaps.clear();
			m_rows = count;
			m_columnsPerRow.assign(static_cast<std::size_t>(count), 1);
			m_columnGapDefinitions.assign(static_cast<std::size_t>(count), {});
			m_rowDefinitions.clear();
			return *this;
		}

		auto Rows(std::initializer_list<GridTrack> rows) -> UniformRowLayout&
		{
			if (rows.size() == 0)
				throw Error::RuntimeError{ "Uniform row definitions must not be empty" };
			if (rows.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
				throw Error::RuntimeError{ "Uniform row count is too large" };
			if (std::ranges::any_of(rows, [](GridTrack track) { return not IsValidTrack(track); }))
				throw Error::RuntimeError{ "Invalid uniform row definition" };
			if (rows.size() != static_cast<std::size_t>(m_rows))
				m_rowGaps.clear();
			m_rows = static_cast<std::int32_t>(rows.size());
			m_columnsPerRow.assign(rows.size(), 1);
			m_columnGapDefinitions.assign(rows.size(), {});
			m_rowDefinitions.assign(rows);
			return *this;
		}

		// Sets the same column count for every row.
		auto Columns(std::int32_t count) -> UniformRowLayout&
		{
			if (count <= 0)
				throw Error::RuntimeError{ "Uniform row column count must be positive" };
			m_columnsPerRow.assign(static_cast<std::size_t>(m_rows), count);
			m_columnGapDefinitions.assign(static_cast<std::size_t>(m_rows), {});
			return *this;
		}

		// Sets each row's independent column count. The number of entries must match Rows().
		auto Columns(std::initializer_list<std::int32_t> columnsPerRow) -> UniformRowLayout&
		{
			if (columnsPerRow.size() != static_cast<std::size_t>(m_rows))
				throw Error::RuntimeError{ "Uniform row column counts must match the configured rows" };
			if (std::ranges::any_of(columnsPerRow, [](std::int32_t count) { return count <= 0; }))
				throw Error::RuntimeError{ "Uniform row column counts must be positive" };
			m_columnsPerRow.assign(columnsPerRow);
			m_columnGapDefinitions.assign(static_cast<std::size_t>(m_rows), {});
			return *this;
		}

		// Padding and gaps are non-negative pixel values.
		auto Padding(Margins padding) -> UniformRowLayout&
		{
			if (padding.Left < 0 or padding.Top < 0 or padding.Right < 0 or padding.Bottom < 0)
				throw Error::RuntimeError{ "Uniform row padding must be non-negative" };
			m_padding = padding;
			m_paddingIsDip = false;
			return *this;
		}

		auto PaddingDip(Margins padding) -> UniformRowLayout&
		{
			if (padding.Left < 0 or padding.Top < 0 or padding.Right < 0 or padding.Bottom < 0)
				throw Error::RuntimeError{ "Uniform row DIP padding must be non-negative" };
			m_padding = padding;
			m_paddingIsDip = true;
			return *this;
		}

		auto RowGap(std::int32_t gap) -> UniformRowLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Uniform row gap must be non-negative" };
			m_rowGap = gap;
			m_rowGapIsDip = false;
			m_rowGaps.clear();
			return *this;
		}

		auto RowGapDip(std::int32_t gap) -> UniformRowLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Uniform row DIP gap must be non-negative" };
			m_rowGap = gap;
			m_rowGapIsDip = true;
			m_rowGaps.clear();
			return *this;
		}

		auto RowGaps(std::initializer_list<std::int32_t> gaps) -> UniformRowLayout&
		{
			ValidateGaps(gaps, m_rows, "Uniform row gaps must match the configured row boundaries");
			m_rowGaps.assign(gaps);
			m_rowGapIsDip = false;
			return *this;
		}

		auto RowGapsDip(std::initializer_list<std::int32_t> gaps) -> UniformRowLayout&
		{
			ValidateGaps(gaps, m_rows, "Uniform row DIP gaps must match the configured row boundaries");
			m_rowGaps.assign(gaps);
			m_rowGapIsDip = true;
			return *this;
		}

		// Content-sized rows use the maximum current outer height of their controls.
		// They overflow vertically rather than shrinking when the content is too tall.
		auto RowSizing(GridRowSizing sizing) -> UniformRowLayout&
		{
			if (sizing < GridRowSizing::Equal or sizing > GridRowSizing::Content)
				throw Error::RuntimeError{ "Invalid uniform row sizing" };
			m_rowSizing = sizing;
			m_rowDefinitions.clear();
			return *this;
		}

		auto ColumnGap(std::int32_t gap) -> UniformRowLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Uniform row column gap must be non-negative" };
			m_columnGap = gap;
			m_columnGapIsDip = false;
			m_columnGapDefinitions.assign(static_cast<std::size_t>(m_rows), {});
			return *this;
		}

		auto ColumnGapDip(std::int32_t gap) -> UniformRowLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Uniform row DIP column gap must be non-negative" };
			m_columnGap = gap;
			m_columnGapIsDip = true;
			m_columnGapDefinitions.assign(static_cast<std::size_t>(m_rows), {});
			return *this;
		}

		// Sets one gap for every column boundary in the selected row.
		auto ColumnGap(std::int32_t row, std::int32_t gap) -> UniformRowLayout&
		{
			return SetRowColumnGap(row, gap, false);
		}

		auto ColumnGapDip(std::int32_t row, std::int32_t gap) -> UniformRowLayout&
		{
			return SetRowColumnGap(row, gap, true);
		}

		// Sets the individual column-boundary gaps in the selected row.
		auto ColumnGaps(std::int32_t row, std::initializer_list<std::int32_t> gaps) -> UniformRowLayout&
		{
			return SetRowColumnGaps(row, gaps, false);
		}

		auto ColumnGapsDip(std::int32_t row, std::initializer_list<std::int32_t> gaps) -> UniformRowLayout&
		{
			return SetRowColumnGaps(row, gaps, true);
		}

		// Indices are zero-based. Column spans stay within one row and include their internal gaps.
		// Adding a control does not move or resize it.
		auto Add(
			Win32::HWND window,
			std::int32_t row,
			std::int32_t column,
			std::int32_t columnSpan = 1
		) -> UniformRowLayout&
		{
			return Add(window, row, column, columnSpan, GridItemOptions{});
		}

		auto Add(
			Win32::HWND window,
			std::int32_t row,
			std::int32_t column,
			std::int32_t columnSpan,
			GridItemOptions options
		) -> UniformRowLayout&
		{
			ValidateCell(row, column, columnSpan);
			if (options.Horizontal < HorizontalAlignment::Stretch or options.Horizontal > HorizontalAlignment::Right)
				throw Error::RuntimeError{ "Invalid horizontal uniform row alignment" };
			if (options.Vertical < VerticalAlignment::Stretch or options.Vertical > VerticalAlignment::Bottom)
				throw Error::RuntimeError{ "Invalid vertical uniform row alignment" };
			m_placements.push_back({ window, row, column, columnSpan, options });
			return *this;
		}

		auto Add(
			Win32::HWND window,
			std::int32_t row,
			std::int32_t column,
			GridItemOptions options
		) -> UniformRowLayout&
		{
			return Add(window, row, column, 1, options);
		}

		// Auto rows use the maximum current outer height of their controls.
		// DIP and auto rows do not shrink; star rows share the remaining height.
		// Reuse from OnResize after all windows exist.
		void Apply() const
		{
			// Counts can change after Add(); validate every cell before moving any control.
			for (const auto& placement : m_placements)
				ValidateCell(placement.Row, placement.Column, placement.ColumnSpan);

			auto referenceRect = m_referenceRect
				? MapBounds(*m_referenceRect, m_referenceWindow, nullptr)
				: GetBounds(m_referenceWindow, m_bounds, nullptr);

			auto dpi = std::optional<unsigned>{};
			auto getDpi = [&]() -> unsigned
				{
					if (dpi)
						return *dpi;
					if (not m_referenceWindow)
						throw Error::RuntimeError{ "DPI-aware uniform row values require a reference window" };
					dpi = Win32::GetDpiForWindow(m_referenceWindow);
					if (*dpi == 0)
						throw Error::RuntimeError{ "Failed to retrieve uniform row reference window DPI" };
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
			auto resolveGaps =
				[&](
					const std::vector<std::int32_t>& configuredGaps,
					std::int32_t trackCount,
					std::int32_t defaultGap,
					bool isDip,
					std::string_view error
				)
				{
					if (not configuredGaps.empty()
						and configuredGaps.size() != static_cast<std::size_t>(trackCount - 1))
						throw Error::RuntimeError{ std::string{ error } };
					auto gaps = configuredGaps;
					if (gaps.empty())
						gaps.assign(static_cast<std::size_t>(trackCount - 1), defaultGap);
					if (isDip)
					{
						auto currentDpi = getDpi();
						std::ranges::transform(gaps, gaps.begin(),
							[&](std::int32_t gap) { return DipToPixels(gap, currentDpi); });
					}
					return gaps;
				};
			auto rowGaps = resolveGaps(
				m_rowGaps,
				m_rows,
				m_rowGap,
				m_rowGapIsDip,
				"Uniform row gaps no longer match the configured row boundaries");
			auto columnGaps = std::vector<std::vector<std::int32_t>>{};
			columnGaps.reserve(static_cast<std::size_t>(m_rows));
			for (auto row = std::int32_t{}; row < m_rows; ++row)
			{
				const auto& definition = m_columnGapDefinitions[row];
				auto gaps = std::vector<std::int32_t>{};
				auto isDip = m_columnGapIsDip;
				if (definition.Configured)
				{
					if (definition.UniformGap)
						gaps.assign(static_cast<std::size_t>(m_columnsPerRow[row] - 1), *definition.UniformGap);
					else
					{
						if (definition.Gaps.size() != static_cast<std::size_t>(m_columnsPerRow[row] - 1))
							throw Error::RuntimeError{
								"Uniform row column gaps no longer match the configured column boundaries" };
						gaps = definition.Gaps;
					}
					isDip = definition.IsDip;
				}
				else
					gaps.assign(static_cast<std::size_t>(m_columnsPerRow[row] - 1), m_columnGap);

				if (isDip)
				{
					auto currentDpi = getDpi();
					std::ranges::transform(gaps, gaps.begin(),
						[&](std::int32_t gap) { return DipToPixels(gap, currentDpi); });
				}
				columnGaps.push_back(std::move(gaps));
			}

			struct PreferredSize
			{
				std::int64_t Width;
				std::int64_t Height;
			};
			auto preferredSizes = std::vector<PreferredSize>{};
			preferredSizes.reserve(m_placements.size());
			for (const auto& placement : m_placements)
			{
				auto parent = Win32::GetParent(placement.Window);
				auto current = GetBounds(placement.Window, LayoutBounds::Outer, parent);
				preferredSizes.push_back({
					.Width = ClampSize(static_cast<std::int64_t>(current.right) - current.left),
					.Height = ClampSize(static_cast<std::int64_t>(current.bottom) - current.top)
				});
			}

			auto tracks = m_rowDefinitions;
			if (tracks.empty())
			{
				auto defaultTrack =
					m_rowSizing == GridRowSizing::Content ? GridTrack::Auto() : GridTrack::Star();
				tracks.assign(static_cast<std::size_t>(m_rows), defaultTrack);
			}

			auto rowHeights = std::vector<std::int64_t>(static_cast<std::size_t>(m_rows));
			for (auto row = std::int32_t{}; row < m_rows; ++row)
				if (tracks[row].Sizing == GridTrackSizing::Dip)
					rowHeights[row] = ClampSize(DipToPixels(tracks[row].Value, getDpi()));

			for (auto placementIndex = std::size_t{}; placementIndex < m_placements.size(); ++placementIndex)
			{
				const auto& placement = m_placements[placementIndex];
				if (tracks[placement.Row].Sizing == GridTrackSizing::Auto)
					rowHeights[placement.Row] =
						std::max(rowHeights[placement.Row], preferredSizes[placementIndex].Height);
			}

			auto availableHeight = std::max<std::int64_t>(0,
				static_cast<std::int64_t>(referenceRect.bottom) - referenceRect.top - padding.Top - padding.Bottom
				- std::accumulate(rowGaps.begin(), rowGaps.end(), std::int64_t{}));
			auto usedHeight = std::int64_t{};
			auto totalWeight = std::int64_t{};
			for (auto row = std::int32_t{}; row < m_rows; ++row)
			{
				if (tracks[row].Sizing == GridTrackSizing::Star)
					totalWeight += tracks[row].Value;
				else
					usedHeight += rowHeights[row];
			}

			auto remainingHeight = std::max<std::int64_t>(0, availableHeight - usedHeight);
			auto remainingWeight = totalWeight;
			for (auto row = std::int32_t{}; row < m_rows; ++row)
			{
				if (tracks[row].Sizing != GridTrackSizing::Star)
					continue;
				auto height = remainingWeight == tracks[row].Value
					? remainingHeight
					: remainingHeight * tracks[row].Value / remainingWeight;
				rowHeights[row] = height;
				remainingHeight -= height;
				remainingWeight -= tracks[row].Value;
			}

			auto rowTops = std::vector<std::int64_t>(rowHeights.size());
			for (auto row = std::size_t{ 1 }; row < rowHeights.size(); ++row)
				rowTops[row] = rowTops[row - 1] + rowHeights[row - 1] + rowGaps[row - 1];

			auto innerWidth = ClampSize(
				static_cast<std::int64_t>(referenceRect.right) - referenceRect.left - padding.Left - padding.Right);
			auto columnGapOffsets = std::vector<std::vector<std::int64_t>>(
				static_cast<std::size_t>(m_rows));
			for (auto row = std::int32_t{}; row < m_rows; ++row)
			{
				auto& offsets = columnGapOffsets[row];
				offsets.resize(static_cast<std::size_t>(m_columnsPerRow[row]));
				for (auto column = std::size_t{ 1 }; column < offsets.size(); ++column)
					offsets[column] = offsets[column - 1] + columnGaps[row][column - 1];
			}
			for (auto placementIndex = std::size_t{}; placementIndex < m_placements.size(); ++placementIndex)
			{
				const auto& placement = m_placements[placementIndex];
				auto columns = m_columnsPerRow[placement.Row];
				const auto& gapOffsets = columnGapOffsets[placement.Row];
				auto trackWidth = std::max<std::int64_t>(
					0, innerWidth - gapOffsets.back());
				auto columnStart =
					trackWidth * placement.Column / columns
					+ gapOffsets[placement.Column];
				auto columnEnd =
					trackWidth * (placement.Column + placement.ColumnSpan) / columns
					+ gapOffsets[placement.Column + placement.ColumnSpan - 1];

				auto parent = Win32::GetParent(placement.Window);
				auto rect = MapBounds(referenceRect, nullptr, parent);
				auto x = static_cast<std::int64_t>(rect.left) + padding.Left + columnStart;
				auto y = static_cast<std::int64_t>(rect.top) + padding.Top + rowTops[placement.Row];
				auto cellWidth = ClampSize(columnEnd - columnStart);
				auto cellHeight = ClampSize(rowHeights[placement.Row]);
				auto controlWidth = cellWidth;
				auto controlHeight = cellHeight;
				if (placement.Options.Horizontal != HorizontalAlignment::Stretch
					or placement.Options.Vertical != VerticalAlignment::Stretch)
				{
					auto preferredSize = preferredSizes[placementIndex];
					if (placement.Options.Horizontal != HorizontalAlignment::Stretch)
						controlWidth = preferredSize.Width;
					if (placement.Options.Vertical != VerticalAlignment::Stretch)
						controlHeight = preferredSize.Height;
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
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to apply uniform row layout" };
			}
		}

	private:
		[[nodiscard]]
		static constexpr auto IsValidTrack(GridTrack track) noexcept -> bool
		{
			switch (track.Sizing)
			{
				case GridTrackSizing::Auto:
					return track.Value == 0;
				case GridTrackSizing::Dip:
					return track.Value >= 0;
				case GridTrackSizing::Star:
					return track.Value > 0;
			}
			return false;
		}

		static void ValidateGaps(
			std::initializer_list<std::int32_t> gaps,
			std::int32_t trackCount,
			std::string_view countError
		)
		{
			if (gaps.size() != static_cast<std::size_t>(trackCount - 1))
				throw Error::RuntimeError{ std::string{ countError } };
			if (std::ranges::any_of(gaps, [](std::int32_t gap) { return gap < 0; }))
				throw Error::RuntimeError{ "Uniform row layout gaps must be non-negative" };
		}

		auto SetRowColumnGap(std::int32_t row, std::int32_t gap, bool isDip) -> UniformRowLayout&
		{
			ValidateRow(row);
			if (gap < 0)
				throw Error::RuntimeError{ "Uniform row column gap must be non-negative" };
			m_columnGapDefinitions[row] = {
				.Configured = true,
				.IsDip = isDip,
				.UniformGap = gap
			};
			return *this;
		}

		auto SetRowColumnGaps(
			std::int32_t row,
			std::initializer_list<std::int32_t> gaps,
			bool isDip
		) -> UniformRowLayout&
		{
			ValidateRow(row);
			ValidateGaps(
				gaps,
				m_columnsPerRow[row],
				"Uniform row column gaps must match the selected row's column boundaries");
			auto& definition = m_columnGapDefinitions[row];
			definition = {
				.Configured = true,
				.IsDip = isDip
			};
			definition.Gaps.assign(gaps);
			return *this;
		}

		void ValidateRow(std::int32_t row) const
		{
			if (row < 0 or row >= m_rows)
				throw Error::RuntimeError{ "Uniform row index is outside the configured rows" };
		}

		struct Placement
		{
			Win32::HWND Window;
			std::int32_t Row;
			std::int32_t Column;
			std::int32_t ColumnSpan;
			GridItemOptions Options;
		};

		struct ColumnGapDefinition
		{
			bool Configured = false;
			bool IsDip = false;
			std::optional<std::int32_t> UniformGap;
			std::vector<std::int32_t> Gaps;
		};

		void ValidateCell(std::int32_t row, std::int32_t column, std::int32_t columnSpan) const
		{
			if (columnSpan <= 0)
				throw Error::RuntimeError{ "Uniform row column spans must be positive" };
			ValidateRow(row);
			auto columns = m_columnsPerRow[row];
			// Subtract from the count to avoid overflowing an index plus its span.
			if (column < 0 or column >= columns or columnSpan > columns - column)
				throw Error::RuntimeError{ "Uniform row cell span is outside the configured columns" };
		}

	private:
		Win32::HWND m_referenceWindow;
		TLayoutBounds m_bounds;
		std::optional<Win32::RECT> m_referenceRect;
		std::int32_t m_rows = 1;
		std::vector<std::int32_t> m_columnsPerRow{ 1 };
		Margins m_padding{};
		bool m_paddingIsDip = false;
		std::int32_t m_rowGap = 0;
		bool m_rowGapIsDip = false;
		std::vector<std::int32_t> m_rowGaps;
		std::int32_t m_columnGap = 0;
		bool m_columnGapIsDip = false;
		std::vector<ColumnGapDefinition> m_columnGapDefinitions{ 1 };
		GridRowSizing m_rowSizing = GridRowSizing::Equal;
		std::vector<GridTrack> m_rowDefinitions;
		std::vector<Placement> m_placements;
	};
}
