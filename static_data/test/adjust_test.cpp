// The MIT License (MIT)
//
// Copyright (c) 2026 Andrey Gorbachev
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <adjust.h>

#include <business_day_adjusters.h>
#include <calendar.h>
#include <schedule.h>
#include <period.h>
#include <weekend.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		// Friday 3 July 2026 is a holiday
		static auto _make_test_calendar() -> calendar
		{
			return calendar{
				SaturdaySundayWeekend,
				schedule{
					util::days_period{ 2026y / FirstDayOfJanuary, 2026y / LastDayOfDecember },
					schedule::dates{ 2026y / July / 3d }
				}
			};
		}

		TEST(adjust, business_days)
		{
			// business days are not moved
			const auto dates = schedule::dates{ 2026y / June / 5d, 2026y / July / 2d };

			EXPECT_EQ(dates, adjust(dates, Preceding, _make_test_calendar()));
			EXPECT_EQ(dates, adjust(dates, Following, _make_test_calendar()));
		}

		TEST(adjust, non_business_days)
		{
			// a business day, a holiday and a Saturday
			const auto dates = schedule::dates{ 2026y / June / 5d, 2026y / July / 3d, 2026y / August / 8d };

			const auto preceding = schedule::dates{ 2026y / June / 5d, 2026y / July / 2d, 2026y / August / 7d };
			EXPECT_EQ(preceding, adjust(dates, Preceding, _make_test_calendar()));

			const auto following = schedule::dates{ 2026y / June / 5d, 2026y / July / 6d, 2026y / August / 10d };
			EXPECT_EQ(following, adjust(dates, Following, _make_test_calendar()));
		}

		TEST(adjust, same_day)
		{
			// Thursday, the holiday on Friday and Saturday all become Thursday
			const auto dates = schedule::dates{ 2026y / July / 2d, 2026y / July / 3d, 2026y / July / 4d };

			const auto expected = schedule::dates{ 2026y / July / 2d };
			EXPECT_EQ(expected, adjust(dates, Preceding, _make_test_calendar()));
		}

		TEST(adjust, empty)
		{
			EXPECT_TRUE(adjust(schedule::dates{}, Preceding, _make_test_calendar()).empty());
		}

	}

}
