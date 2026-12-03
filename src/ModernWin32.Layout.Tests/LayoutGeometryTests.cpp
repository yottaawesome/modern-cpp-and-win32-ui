#include "CppUnitTest.h"

import std;
import Win32;
import ModernWin32.Dpi;
import ModernWin32.Error;
import ModernWin32.Layout;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace WindowLayout;

namespace ModernWin32LayoutTests
{
	void AssertSizes(
		std::initializer_list<std::int64_t> expected,
		const std::vector<std::int64_t>& actual
	)
	{
		Assert::AreEqual(expected.size(), actual.size());
		auto index = std::size_t{};
		for (auto value : expected)
		{
			Assert::AreEqual(value, actual[index]);
			++index;
		}
	}

	TEST_CLASS(LayoutGeometryTests)
	{
	public:
		TEST_METHOD(DpiDimensionsConvertToPixels)
		{
			auto rect = Dpi::Dimensions{
				.X = 10,
				.Y = 20,
				.Width = 30,
				.Height = 40
			}.ToPixelRect(144);

			Assert::AreEqual(15, rect.Left);
			Assert::AreEqual(30, rect.Top);
			Assert::AreEqual(60, rect.Right);
			Assert::AreEqual(90, rect.Bottom);
		}

		TEST_METHOD(CalculateTracksAllocatesDipAutoAndWeightedStarTracks)
		{
			auto sizes = Geometry::CalculateTracks(
				{
					GridTrack::Dip(20),
					GridTrack::Auto(),
					GridTrack::Star(2),
					GridTrack::Star()
				},
				4,
				false,
				180,
				{ 2, 4, 6 },
				{
					{ .Start = 1, .PreferredSize = 30 }
				},
				96);

			AssertSizes({ 20, 30, 86, 44 }, sizes);
		}

		TEST_METHOD(CalculateTracksScalesDipValues)
		{
			auto sizes = Geometry::CalculateTracks(
				{ GridTrack::Dip(10), GridTrack::Star() },
				2,
				false,
				45,
				{ 0 },
				{},
				144);

			AssertSizes({ 15, 30 }, sizes);
		}

		TEST_METHOD(SpanningContentIncludesOnlyInternalGaps)
		{
			auto sizes = Geometry::CalculateTracks(
				{ GridTrack::Auto(), GridTrack::Auto(), GridTrack::Auto() },
				3,
				false,
				100,
				{ 5, 11 },
				{
					{ .Start = 0, .Span = 2, .PreferredSize = 45 }
				},
				96);

			AssertSizes({ 20, 20, 0 }, sizes);
			Assert::AreEqual<std::int64_t>(45, Geometry::CalculateSpanSize(sizes, { 5, 11 }, 0, 2));
		}

		TEST_METHOD(UniformTracksAccountForVariableGapsAndRounding)
		{
			auto gaps = std::vector<std::int32_t>{ 2, 5 };
			auto sizes = Geometry::CalculateUniformTracks(3, 101, gaps);
			auto offsets = Geometry::CalculateOffsets(sizes, gaps);

			AssertSizes({ 31, 31, 32 }, sizes);
			AssertSizes({ 0, 33, 69 }, offsets);
			Assert::AreEqual<std::int64_t>(101, Geometry::CalculateSpanSize(sizes, gaps, 0, 3));
		}

		TEST_METHOD(AlignmentUsesPreferredSizeAndCellEdges)
		{
			auto result = Geometry::Align(
				{ .X = 10, .Y = 20, .Width = 100, .Height = 50 },
				{ .Width = 30, .Height = 10 },
				{
					.Horizontal = HorizontalAlignment::Right,
					.Vertical = VerticalAlignment::Center
				});

			Assert::AreEqual<std::int64_t>(80, result.X);
			Assert::AreEqual<std::int64_t>(40, result.Y);
			Assert::AreEqual<std::int64_t>(30, result.Width);
			Assert::AreEqual<std::int64_t>(10, result.Height);
		}

		TEST_METHOD(ResolveRegionScalesWithReferenceBounds)
		{
			auto region = LayoutRegion{
				.X = LayoutLength::Percent(10),
				.Y = LayoutLength::Percent(20),
				.Width = LayoutLength::Percent(60),
				.Height = LayoutLength::Percent(50)
			};
			auto small = ResolveRegion({ .right = 100, .bottom = 80 }, region);
			auto large = ResolveRegion({ .right = 250, .bottom = 160 }, region);

			Assert::AreEqual(10l, small.left);
			Assert::AreEqual(16l, small.top);
			Assert::AreEqual(70l, small.right);
			Assert::AreEqual(56l, small.bottom);
			Assert::AreEqual(25l, large.left);
			Assert::AreEqual(32l, large.top);
			Assert::AreEqual(175l, large.right);
			Assert::AreEqual(112l, large.bottom);
		}

		TEST_METHOD(AdjacentPercentageRegionsShareTheirBoundary)
		{
			auto reference = Win32::RECT{ .left = 10, .top = 20, .right = 111, .bottom = 73 };
			auto left = ResolveRegion(reference, {
				.Width = LayoutLength::Percent(70)
			});
			auto right = ResolveRegion(reference, {
				.X = LayoutLength::Percent(70),
				.Width = LayoutLength::Percent(30)
			});

			Assert::AreEqual(left.right, right.left);
			Assert::AreEqual(reference.left, left.left);
			Assert::AreEqual(reference.right, right.right);
		}

		TEST_METHOD(ResolveRegionSupportsDipLengthsAndClampsToReference)
		{
			auto region = ResolveRegion(
				{ .left = 10, .top = 20, .right = 210, .bottom = 120 },
				{
					.X = LayoutLength::Dip(10),
					.Y = LayoutLength::Dip(10),
					.Width = LayoutLength::Percent(100),
					.Height = LayoutLength::Percent(100)
				},
				144);

			Assert::AreEqual(25l, region.left);
			Assert::AreEqual(35l, region.top);
			Assert::AreEqual(210l, region.right);
			Assert::AreEqual(120l, region.bottom);
		}

		TEST_METHOD(LayoutsRejectInvalidRegions)
		{
			Assert::ExpectException<Error::RuntimeError>([]
				{
					GridLayout{ nullptr, Win32::RECT{} }
						.Region({
							.X = LayoutLength::Percent(60),
							.Width = LayoutLength::Percent(50)
						});
				});
			Assert::ExpectException<Error::RuntimeError>([]
				{
					UniformRowLayout{ nullptr, Win32::RECT{} }
						.Region({
							.Height = LayoutLength::Percent(101)
						});
				});
			Assert::ExpectException<Error::RuntimeError>([]
				{
					[[maybe_unused]] auto region = ResolveRegion({}, {
						.Width = {
							.Unit = static_cast<LayoutLengthUnit>(100),
							.Value = 1
						}
					});
				});
		}

		TEST_METHOD(GridRejectsMismatchedBoundaryGaps)
		{
			Assert::ExpectException<Error::RuntimeError>([]
				{
					GridLayout{ nullptr, Win32::RECT{} }
						.Rows(3)
						.RowGaps({ 4 });
				});
		}

		TEST_METHOD(UniformRowsRejectMismatchedColumnGaps)
		{
			Assert::ExpectException<Error::RuntimeError>([]
				{
					UniformRowLayout{ nullptr, Win32::RECT{} }
						.Rows(2)
						.Columns({ 4, 3 })
						.ColumnGapsDip(1, { 4 });
				});
		}

		TEST_METHOD(UniformRowsAcceptWeightedColumns)
		{
			UniformRowLayout{ nullptr, Win32::RECT{} }
				.Rows(2)
				.Columns({ 2, 3 })
				.Columns(0, { GridTrack::Star(9), GridTrack::Star(1) });
		}

		TEST_METHOD(UniformRowsRejectInvalidColumnDefinitions)
		{
			Assert::ExpectException<Error::RuntimeError>([]
				{
					UniformRowLayout{ nullptr, Win32::RECT{} }
						.Columns(0, { GridTrack::Star(0) });
				});
			Assert::ExpectException<Error::RuntimeError>([]
				{
					UniformRowLayout{ nullptr, Win32::RECT{} }
						.Columns(1, { GridTrack::Star() });
				});
		}
	};
}
