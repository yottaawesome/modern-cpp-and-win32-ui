export module MultiControlSamples:Layout.GridLayout;
import std;
import Win32;
import :Error;
import :Layout.Common;
import :Layout.Dimensions;

export namespace MultiControlSamples
{
	enum class GridTrackSizing
	{
		Auto,
		Dip,
		Star
	};

	struct GridTrack
	{
		[[nodiscard]]
		static constexpr auto Auto() noexcept -> GridTrack
		{
			return { .Sizing = GridTrackSizing::Auto, .Value = 0 };
		}

		[[nodiscard]]
		static constexpr auto Dip(std::int32_t size) noexcept -> GridTrack
		{
			return { .Sizing = GridTrackSizing::Dip, .Value = size };
		}

		[[nodiscard]]
		static constexpr auto Star(std::int32_t weight = 1) noexcept -> GridTrack
		{
			return { .Sizing = GridTrackSizing::Star, .Value = weight };
		}

		GridTrackSizing Sizing = GridTrackSizing::Star;
		std::int32_t Value = 1;
	};

	using GridRow = GridTrack;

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
	//     .Rows({ GridTrack::Auto(), GridTrack::Dip(32), GridTrack::Star() })
	//     .Columns({ GridTrack::Dip(120), GridTrack::Star(2), GridTrack::Star() })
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
			if (count != m_rows)
				m_rowGaps.clear();
			m_rows = count;
			m_rowDefinitions.clear();
			return *this;
		}

		auto Rows(std::initializer_list<GridTrack> rows) -> GridLayout&
		{
			if (rows.size() == 0)
				throw Error::RuntimeError{ "Grid row definitions must not be empty" };
			if (rows.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
				throw Error::RuntimeError{ "Grid row count is too large" };
			if (std::ranges::any_of(rows, [](GridTrack track) { return not IsValidTrack(track); }))
				throw Error::RuntimeError{ "Invalid grid row definition" };
			if (rows.size() != static_cast<std::size_t>(m_rows))
				m_rowGaps.clear();
			m_rows = static_cast<std::int32_t>(rows.size());
			m_rowDefinitions.assign(rows);
			return *this;
		}

		auto Columns(std::int32_t count) -> GridLayout&
		{
			if (count <= 0)
				throw Error::RuntimeError{ "Grid column count must be positive" };
			if (count != m_columns)
				m_columnGaps.clear();
			m_columns = count;
			m_columnDefinitions.clear();
			return *this;
		}

		auto Columns(std::initializer_list<GridTrack> columns) -> GridLayout&
		{
			if (columns.size() == 0)
				throw Error::RuntimeError{ "Grid column definitions must not be empty" };
			if (columns.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
				throw Error::RuntimeError{ "Grid column count is too large" };
			if (std::ranges::any_of(columns, [](GridTrack track) { return not IsValidTrack(track); }))
				throw Error::RuntimeError{ "Invalid grid column definition" };
			if (columns.size() != static_cast<std::size_t>(m_columns))
				m_columnGaps.clear();
			m_columns = static_cast<std::int32_t>(columns.size());
			m_columnDefinitions.assign(columns);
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
			m_rowGaps.clear();
			return *this;
		}

		auto RowGapDip(std::int32_t gap) -> GridLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Grid DIP row gap must be non-negative" };
			m_rowGap = gap;
			m_rowGapIsDip = true;
			m_rowGaps.clear();
			return *this;
		}

		auto RowGaps(std::initializer_list<std::int32_t> gaps) -> GridLayout&
		{
			ValidateGaps(gaps, m_rows, "Grid row gaps must match the configured row boundaries");
			m_rowGaps.assign(gaps);
			m_rowGapIsDip = false;
			return *this;
		}

		auto RowGapsDip(std::initializer_list<std::int32_t> gaps) -> GridLayout&
		{
			ValidateGaps(gaps, m_rows, "Grid DIP row gaps must match the configured row boundaries");
			m_rowGaps.assign(gaps);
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
			m_columnGaps.clear();
			return *this;
		}

		auto ColumnGapDip(std::int32_t gap) -> GridLayout&
		{
			if (gap < 0)
				throw Error::RuntimeError{ "Grid DIP column gap must be non-negative" };
			m_columnGap = gap;
			m_columnGapIsDip = true;
			m_columnGaps.clear();
			return *this;
		}

		auto ColumnGaps(std::initializer_list<std::int32_t> gaps) -> GridLayout&
		{
			ValidateGaps(gaps, m_columns, "Grid column gaps must match the configured column boundaries");
			m_columnGaps.assign(gaps);
			m_columnGapIsDip = false;
			return *this;
		}

		auto ColumnGapsDip(std::initializer_list<std::int32_t> gaps) -> GridLayout&
		{
			ValidateGaps(gaps, m_columns, "Grid DIP column gaps must match the configured column boundaries");
			m_columnGaps.assign(gaps);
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

		// Auto tracks use the maximum current outer size of their controls.
		// DIP and auto tracks do not shrink; star tracks share the remaining space.
		// Reuse from OnResize after all windows exist.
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
				"Grid row gaps no longer match the configured row boundaries");
			auto columnGaps = resolveGaps(
				m_columnGaps,
				m_columns,
				m_columnGap,
				m_columnGapIsDip,
				"Grid column gaps no longer match the configured column boundaries");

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

			auto calculateTracks =
				[&](
					const std::vector<GridTrack>& configuredTracks,
					std::int32_t trackCount,
					bool autoSizeByDefault,
					std::int64_t availableSize,
					const std::vector<std::int32_t>& gaps,
					auto getStart,
					auto getSpan,
					auto getPreferredSize
				)
				{
					auto tracks = configuredTracks;
					if (tracks.empty())
					{
						auto defaultTrack = autoSizeByDefault ? GridTrack::Auto() : GridTrack::Star();
						tracks.assign(static_cast<std::size_t>(trackCount), defaultTrack);
					}

					auto sizes = std::vector<std::int64_t>(static_cast<std::size_t>(trackCount));
					for (auto track = std::int32_t{}; track < trackCount; ++track)
						if (tracks[track].Sizing == GridTrackSizing::Dip)
							sizes[track] = ClampSize(DipToPixels(tracks[track].Value, getDpi()));

					for (auto placementIndex = std::size_t{}; placementIndex < m_placements.size(); ++placementIndex)
					{
						const auto& placement = m_placements[placementIndex];
						auto start = getStart(placement);
						if (getSpan(placement) == 1 and tracks[start].Sizing == GridTrackSizing::Auto)
							sizes[start] = std::max(sizes[start], getPreferredSize(preferredSizes[placementIndex]));
					}

					auto allocateStarTracks = [&]
						{
							auto usedSize = std::int64_t{};
							auto totalWeight = std::int64_t{};
							for (auto track = std::int32_t{}; track < trackCount; ++track)
							{
								if (tracks[track].Sizing == GridTrackSizing::Star)
									totalWeight += tracks[track].Value;
								else
									usedSize += sizes[track];
							}

							auto remainingSize = std::max<std::int64_t>(0, availableSize - usedSize);
							auto remainingWeight = totalWeight;
							for (auto track = std::int32_t{}; track < trackCount; ++track)
							{
								if (tracks[track].Sizing != GridTrackSizing::Star)
									continue;
								auto size = remainingWeight == tracks[track].Value
									? remainingSize
									: remainingSize * tracks[track].Value / remainingWeight;
								sizes[track] = size;
								remainingSize -= size;
								remainingWeight -= tracks[track].Value;
							}
						};
					allocateStarTracks();

					// Spanning content may enlarge auto tracks, but never fixed or star tracks.
					for (auto placementIndex = std::size_t{}; placementIndex < m_placements.size(); ++placementIndex)
					{
						const auto& placement = m_placements[placementIndex];
						auto start = getStart(placement);
						auto span = getSpan(placement);
						if (span == 1)
							continue;

						auto spanSize = std::int64_t{};
						for (auto gap = start; gap < start + span - 1; ++gap)
							spanSize += gaps[gap];
						auto autoTrackCount = std::int32_t{};
						for (auto track = start; track < start + span; ++track)
						{
							spanSize += sizes[track];
							if (tracks[track].Sizing == GridTrackSizing::Auto)
								++autoTrackCount;
						}
						auto deficit = getPreferredSize(preferredSizes[placementIndex]) - spanSize;
						if (deficit <= 0 or autoTrackCount == 0)
							continue;

						auto autoTrackIndex = std::int32_t{};
						for (auto track = start; track < start + span; ++track)
						{
							if (tracks[track].Sizing != GridTrackSizing::Auto)
								continue;
							auto previous = deficit * autoTrackIndex / autoTrackCount;
							auto next = deficit * (autoTrackIndex + 1) / autoTrackCount;
							sizes[track] += next - previous;
							++autoTrackIndex;
						}
					}
					return sizes;
				};

			auto sumGaps = [](const std::vector<std::int32_t>& gaps)
				{
					return std::accumulate(gaps.begin(), gaps.end(), std::int64_t{});
				};
			auto availableWidth = std::max<std::int64_t>(0,
				static_cast<std::int64_t>(referenceRect.right) - referenceRect.left - padding.Left - padding.Right
				- sumGaps(columnGaps));
			auto availableHeight = std::max<std::int64_t>(0,
				static_cast<std::int64_t>(referenceRect.bottom) - referenceRect.top - padding.Top - padding.Bottom
				- sumGaps(rowGaps));
			auto columnWidths = calculateTracks(
				m_columnDefinitions,
				m_columns,
				false,
				availableWidth,
				columnGaps,
				[](const Placement& placement) { return placement.Column; },
				[](const Placement& placement) { return placement.ColumnSpan; },
				[](PreferredSize size) { return size.Width; });
			auto rowHeights = calculateTracks(
				m_rowDefinitions,
				m_rows,
				m_rowSizing == GridRowSizing::Content,
				availableHeight,
				rowGaps,
				[](const Placement& placement) { return placement.Row; },
				[](const Placement& placement) { return placement.RowSpan; },
				[](PreferredSize size) { return size.Height; });

			auto calculateOffsets =
				[](const std::vector<std::int64_t>& sizes, const std::vector<std::int32_t>& gaps)
				{
					auto offsets = std::vector<std::int64_t>(sizes.size());
					for (auto index = std::size_t{ 1 }; index < sizes.size(); ++index)
						offsets[index] = offsets[index - 1] + sizes[index - 1] + gaps[index - 1];
					return offsets;
				};
			auto columnLefts = calculateOffsets(columnWidths, columnGaps);
			auto rowTops = calculateOffsets(rowHeights, rowGaps);

			for (const auto& placement : m_placements)
			{
				auto parent = Win32::GetParent(placement.Window);
				auto rect = MapBounds(referenceRect, nullptr, parent);
				auto x = static_cast<std::int64_t>(rect.left) + padding.Left + columnLefts[placement.Column];
				auto y = static_cast<std::int64_t>(rect.top) + padding.Top + rowTops[placement.Row];
				auto cellWidth = std::int64_t{};
				for (auto column = placement.Column; column < placement.Column + placement.ColumnSpan; ++column)
					cellWidth += columnWidths[column];
				for (auto gap = placement.Column; gap < placement.Column + placement.ColumnSpan - 1; ++gap)
					cellWidth += columnGaps[gap];
				cellWidth = ClampSize(cellWidth);
				auto cellHeight = std::int64_t{};
				for (auto row = placement.Row; row < placement.Row + placement.RowSpan; ++row)
					cellHeight += rowHeights[row];
				for (auto gap = placement.Row; gap < placement.Row + placement.RowSpan - 1; ++gap)
					cellHeight += rowGaps[gap];
				cellHeight = ClampSize(cellHeight);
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
				throw Error::RuntimeError{ "Grid gaps must be non-negative" };
		}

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
		std::vector<std::int32_t> m_rowGaps;
		std::int32_t m_columnGap = 0;
		bool m_columnGapIsDip = false;
		std::vector<std::int32_t> m_columnGaps;
		GridRowSizing m_rowSizing = GridRowSizing::Equal;
		std::vector<GridTrack> m_rowDefinitions;
		std::vector<GridTrack> m_columnDefinitions;
		std::vector<Placement> m_placements;
	};
}