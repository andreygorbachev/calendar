// The MIT License (MIT)
//
// Copyright (c) 2023 Andrey Gorbachev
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

#include <holiday_adjusters.h>
#include <weekend.h>
#include <schedule.h>
#include <calendar.h>

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>

#include "setup.h"

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	TEST(following, adjust_1)
	{
		const auto& c = make_calendar_england();

		const auto d1 = 2023y / January / 1d;
		const auto r1 = 2023y / January / 3d;
		EXPECT_EQ(r1, Following.adjust(d1, c));
		const auto d2 = 2023y / January / 3d;
		const auto r2 = 2023y / January / 3d;
		EXPECT_EQ(r2, Following.adjust(d2, c));
	}

	TEST(following, adjust_2)
	{
		const auto& c = make_calendar_england();

		const auto d1 = sys_days{ 2023y / January / 1d };
		const auto r1 = sys_days{ 2023y / January / 3d };
		EXPECT_EQ(r1, Following.adjust(d1, c));
		const auto d2= sys_days{ 2023y / January / 3d };
		const auto r2 = sys_days{ 2023y / January / 3d };
		EXPECT_EQ(r2, Following.adjust(d2, c));
	}

	TEST(following, adjust_3)
	{
		// what if we adjust past the end of the calendar?

		const auto& c = make_calendar_starts_ends_with_holidays();

		EXPECT_THROW(static_cast<void>(Following.adjust(c.get_schedule().get_period().get_until(), c)), out_of_range);
	}

	TEST(following, adjust_4)
	{
		// what if we have a calendar without any business days?

		const auto& c = make_calendar_all_holidays();

		EXPECT_THROW(static_cast<void>(Following.adjust(c.get_schedule().get_period().get_until(), c)), out_of_range);
	}

	TEST(following, adjust_5) // the types which convert to year_month_day or sys_days
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, Following.adjust(2023y / April / last, c)); // a Sunday
		EXPECT_EQ(sys_days{ 2023y / May / 2d }, Following.adjust(2023y / May / Monday[1], c)); // a holiday
	}

	TEST(nearest, adjust_1)
	{
		const auto& c = make_calendar_england();

		// Friday
		const auto d1 = 2023y / March / 24d;
		const auto r1 = 2023y / March / 24d;
		EXPECT_EQ(r1, Nearest.adjust(d1, c));

		// Saturday
		const auto d2 = 2023y / March / 25d;
		const auto r2 = 2023y / March / 24d;
		EXPECT_EQ(r2, Nearest.adjust(d2, c));

		// Sunday
		const auto d3 = 2023y / March / 26d;
		const auto r3 = 2023y / March / 27d;
		EXPECT_EQ(r3, Nearest.adjust(d3, c));

		// Monday
		const auto d4 = 2023y / March / 27d;
		const auto r4 = 2023y / March / 27d;
		EXPECT_EQ(r4, Nearest.adjust(d4, c));
	}

	TEST(nearest, adjust_2)
	{
		const auto& c = make_calendar_england();

		// Friday
		const auto d1 = sys_days{ 2023y / March / 24d };
		const auto r1 = sys_days{ 2023y / March / 24d };
		EXPECT_EQ(r1, Nearest.adjust(d1, c));

		// Saturday
		const auto d2 = sys_days{ 2023y / March / 25d };
		const auto r2 = sys_days{ 2023y / March / 24d };
		EXPECT_EQ(r2, Nearest.adjust(d2, c));

		// Sunday
		const auto d3 = sys_days{ 2023y / March / 26d };
		const auto r3 = sys_days{ 2023y / March / 27d };
		EXPECT_EQ(r3, Nearest.adjust(d3, c));

		// Monday
		const auto d4 = sys_days{ 2023y / March / 27d };
		const auto r4 = sys_days{ 2023y / March / 27d };
		EXPECT_EQ(r4, Nearest.adjust(d4, c));
	}

	TEST(nearest, adjust_3)
	{
		// what if we adjust past the end of the calendar?

		const auto& c = make_calendar_starts_ends_with_holidays();

		EXPECT_EQ(2024y / January / 2d, Nearest.adjust(2024y / January / 1d, c)); // the following day is preferred, whatever is before
		EXPECT_THROW(static_cast<void>(Nearest.adjust(2024y / December / 31d, c)), out_of_range);
	}

	TEST(nearest, adjust_4) // New Year's Day on a weekend at the beginning of the calendar
	{
		const auto c1 = calendar{ SaturdaySundayWeekend, schedule{ util::days_period{ 2023y / January / 1d, 2023y / December / 31d }, {} } };
		EXPECT_EQ(2023y / January / 2d, Nearest.adjust(2023y / January / 1d, c1)); // Sunday

		const auto c2 = calendar{ SaturdaySundayWeekend, schedule{ util::days_period{ 2028y / January / 1d, 2028y / December / 31d }, {} } };
		EXPECT_THROW(static_cast<void>(Nearest.adjust(2028y / January / 1d, c2)), out_of_range); // Saturday, December 31, 2027 is outside
	}

	TEST(sunday_following, adjust_1)
	{
		const auto& c = make_calendar_england();

		// Saturday
		const auto d1 = 2023y / March / 25d;
		const auto r1 = 2023y / March / 25d;
		EXPECT_EQ(r1, SundayFollowing.adjust(d1, c));

		// Sunday
		const auto d2 = 2023y / March / 26d;
		const auto r2 = 2023y / March / 27d;
		EXPECT_EQ(r2, SundayFollowing.adjust(d2, c));

		// Monday
		const auto d3 = 2023y / March / 27d;
		const auto r3 = 2023y / March / 27d;
		EXPECT_EQ(r3, SundayFollowing.adjust(d3, c));

		// Sunday before a Monday holiday (Easter Monday) - the following business day, not just the Monday
		const auto d4 = 2023y / April / 9d;
		const auto r4 = 2023y / April / 11d;
		EXPECT_EQ(r4, SundayFollowing.adjust(d4, c));

		// a holiday which is not on a Sunday (Good Friday) is not adjusted
		const auto d5 = 2023y / April / 7d;
		const auto r5 = 2023y / April / 7d;
		EXPECT_EQ(r5, SundayFollowing.adjust(d5, c));
	}

	TEST(sunday_following, adjust_2)
	{
		const auto& c = make_calendar_england();

		// Saturday
		const auto d1 = sys_days{ 2023y / March / 25d };
		const auto r1 = sys_days{ 2023y / March / 25d };
		EXPECT_EQ(r1, SundayFollowing.adjust(d1, c));

		// Sunday
		const auto d2 = sys_days{ 2023y / March / 26d };
		const auto r2 = sys_days{ 2023y / March / 27d };
		EXPECT_EQ(r2, SundayFollowing.adjust(d2, c));

		// Sunday before a Monday holiday (Easter Monday)
		const auto d3 = sys_days{ 2023y / April / 9d };
		const auto r3 = sys_days{ 2023y / April / 11d };
		EXPECT_EQ(r3, SundayFollowing.adjust(d3, c));
	}

	TEST(sunday_following, adjust_3)
	{
		// what if we adjust past the end of the calendar?

		// a holiday at the end of the calendar which is not a Sunday (Tuesday) is not adjusted, so there is nothing to throw
		const auto& c1 = make_calendar_starts_ends_with_holidays();
		const auto d1 = c1.get_schedule().get_period().get_until();
		EXPECT_EQ(d1, SundayFollowing.adjust(d1, c1));

		// a Sunday at the end of the calendar
		const auto c2 = calendar{
			SaturdaySundayWeekend,
			schedule{ util::days_period{ 2024y / December / 1d, 2024y / December / 29d }, schedule::dates{} }
		};
		EXPECT_THROW(static_cast<void>(SundayFollowing.adjust(2024y / December / 29d, c2)), out_of_range);
	}

	TEST(holiday_adjuster, not_ok_1)
	{
		const auto& c = make_calendar_england();

		const auto d = 2023y / February / 30d; // converts to March 2, which is a Thursday and a business day

		EXPECT_THROW(static_cast<void>(Following.adjust(d, c)), domain_error);
		EXPECT_THROW(static_cast<void>(Nearest.adjust(d, c)), domain_error);
		EXPECT_THROW(static_cast<void>(SundayFollowing.adjust(d, c)), domain_error);
	}

}
