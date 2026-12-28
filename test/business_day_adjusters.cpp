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

#include <business_day_adjusters.h>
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

	TEST(no_adjustment, adjust_1)
	{
		const auto& c = make_calendar_england();

		const auto d = 2023y / January / 1d;

		EXPECT_EQ(d, NoAdjustment.adjust(d, c));
	}

	TEST(no_adjustment, adjust_2)
	{
		const auto& c = make_calendar_england();

		const auto d = sys_days{ 2023y / January / 1d };

		EXPECT_EQ(d, NoAdjustment.adjust(d, c));
	}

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

	TEST(preceding, adjust_1)
	{
		const auto& c = make_calendar_england();

		const auto d1 = 2023y / January / 1d;
		const auto r1 = 2022y / December / 30d;
		EXPECT_EQ(r1, Preceding.adjust(d1, c));
		const auto d2 = 2022y / December / 30d;
		const auto r2 = 2022y / December / 30d;
		EXPECT_EQ(r2, Preceding.adjust(d2, c));
	}

	TEST(preceding, adjust_2)
	{
		const auto& c = make_calendar_england();

		const auto d1 = sys_days{ 2023y / January / 1d };
		const auto r1 = sys_days{ 2022y / December / 30d };
		EXPECT_EQ(r1, Preceding.adjust(d1, c));
		const auto d2 = sys_days{ 2022y / December / 30d };
		const auto r2 = sys_days{ 2022y / December / 30d };
		EXPECT_EQ(r2, Preceding.adjust(d2, c));
	}

	TEST(preceding, adjust_3)
	{
		// what if we adjust past the end of the calendar?

		const auto& c = make_calendar_starts_ends_with_holidays();

		EXPECT_THROW(static_cast<void>(Preceding.adjust(c.get_schedule().get_period().get_from(), c)), out_of_range);
	}

	TEST(preceding, adjust_4)
	{
		// what if we have a calendar without any business days?

		const auto& c = make_calendar_all_holidays();

		EXPECT_THROW(static_cast<void>(Preceding.adjust(c.get_schedule().get_period().get_from(), c)), out_of_range);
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

		EXPECT_THROW(static_cast<void>(Nearest.adjust(c.get_schedule().get_period().get_from(), c)), out_of_range);
		EXPECT_THROW(static_cast<void>(Nearest.adjust(c.get_schedule().get_period().get_until(), c)), out_of_range);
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

	TEST(make_first_business_day, make_first_business_day)
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / January / 3d, make_first_business_day(2023y / January, c));
	}

	TEST(make_last_business_day, make_last_business_day)
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2022y / December / 30d, make_last_business_day(2022y / December, c));
	}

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

	// dates which are not .ok(): this is what happens now, not what should happen (ToDo: decide, probably throw)
	TEST(business_day_adjuster, not_ok_1)
	{
		const auto& c = make_calendar_england();

		// converts to March 2, which is a business day, so it is not adjusted (and is still not .ok())
		const auto d1 = 2023y / February / 30d;
		EXPECT_EQ(d1, NoAdjustment.adjust(d1, c));
		EXPECT_EQ(d1, Following.adjust(d1, c));
		EXPECT_EQ(d1, Preceding.adjust(d1, c));
		EXPECT_EQ(d1, Nearest.adjust(d1, c));

		// converts to May 1, which is a holiday, so it is adjusted
		const auto d2 = 2023y / April / 31d;
		EXPECT_EQ(d2, NoAdjustment.adjust(d2, c));
		EXPECT_EQ(2023y / May / 2d, Following.adjust(d2, c));
		EXPECT_EQ(2023y / April / 28d, Preceding.adjust(d2, c));
		EXPECT_EQ(2023y / May / 2d, Nearest.adjust(d2, c));
	}

}
