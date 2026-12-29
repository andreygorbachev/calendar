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

#include <business_day.h>

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>
#include <type_traits>

#include "setup.h"

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	TEST(business_day, constructor_1)
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ 2023y / May / 2d, &c }));

		EXPECT_THROW((business_day{ 2023y / May / 1d, &c }), domain_error); // a holiday
		EXPECT_THROW((business_day{ 2023y / April / 29d, &c }), domain_error); // a Saturday
	}

	TEST(business_day, constructor_2) // from an adjusted day
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ Following.adjust(2023y / April / 29d, c), &c }));

		// not every adjuster gives a business day
		EXPECT_THROW((business_day{ SundayFollowing.adjust(2023y / April / 29d, c), &c }), domain_error); // a Saturday
	}

	TEST(business_day, constructor_3) // outside the calendar
	{
		const auto& c = make_calendar_england();

		EXPECT_THROW((business_day{ 2017y / December / 29d, &c }), out_of_range);
	}

	TEST(business_day, constructor_4) // the types which convert to year_month_day or sys_days
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ sys_days{ 2023y / May / 2d }, &c }));

		EXPECT_EQ(2023y / May / 31d, year_month_day(business_day{ 2023y / May / last, &c }));
		EXPECT_THROW((business_day{ 2023y / April / last, &c }), domain_error); // April 30 is a Sunday

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ 2023y / May / Tuesday[1], &c }));
		EXPECT_THROW((business_day{ 2023y / May / Monday[1], &c }), domain_error); // a holiday

		EXPECT_THROW((business_day{ sys_days{ 2023y / May / 1d }, &c }), domain_error); // a holiday
		EXPECT_THROW((business_day{ sys_days{ 2017y / December / 29d }, &c }), out_of_range); // outside the calendar
	}

	TEST(business_day, constructor_5) // from a pointer to a calendar only (so not from a temporary)
	{
		static_assert(is_constructible_v<business_day, year_month_day, const calendar*>);
		static_assert(!is_constructible_v<business_day, year_month_day, const calendar&>);
		static_assert(!is_constructible_v<business_day, year_month_day, calendar>);
	}

	TEST(business_day, constructor_6) // the exception says which day it was
	{
		const auto& c = make_calendar_england();

		try
		{
			static_cast<void>(business_day{ 2023y / May / 1d, &c }); // a holiday
			FAIL();
		}
		catch (const domain_error& e)
		{
			EXPECT_STREQ("2023-05-01 is not a business day", e.what());
		}

		try
		{
			static_cast<void>(business_day{ sys_days{ 2023y / May / 1d }, &c });
			FAIL();
		}
		catch (const domain_error& e)
		{
			EXPECT_STREQ("2023-05-01 is not a business day", e.what());
		}
	}

	TEST(business_day, operator_equal_to)
	{
		const auto& c = make_calendar_england();
		const auto copy = c;

		const auto bd = business_day{ 2023y / May / 2d, &c };

		EXPECT_TRUE((bd == business_day{ 2023y / May / 2d, &c }));
		EXPECT_TRUE((bd == business_day{ 2023y / May / 2d, &copy })); // an equal calendar
	}

	TEST(business_day, operator_not_equal_to)
	{
		const auto& c = make_calendar_england();
		const auto other = calendar{ SaturdaySundayWeekend, make_holiday_schedule_england_may_2023() };

		const auto bd = business_day{ 2023y / May / 2d, &c };

		EXPECT_TRUE((bd != business_day{ 2023y / May / 3d, &c }));
		EXPECT_TRUE((bd != business_day{ 2023y / May / 2d, &other })); // a different calendar
	}

	TEST(business_day, compare_with_year_month_day) // through the implicit conversion
	{
		const auto& c = make_calendar_england();
		const auto other = calendar{ SaturdaySundayWeekend, make_holiday_schedule_england_may_2023() };

		const auto bd = business_day{ 2023y / May / 2d, &c };

		EXPECT_TRUE(bd == 2023y / May / 2d);
		EXPECT_TRUE(2023y / May / 2d == bd);
		EXPECT_TRUE(bd != 2023y / May / 3d);
		EXPECT_TRUE(bd < 2023y / May / 3d);

		// only the days are compared
		EXPECT_TRUE((business_day{ 2023y / May / 2d, &other } == 2023y / May / 2d));
	}

	TEST(business_day, operator_increment_decrement)
	{
		const auto& c = make_calendar_england();

		auto bd = business_day{ 2023y / April / 28d, &c };

		// over a weekend and a holiday (May 1)
		EXPECT_EQ(2023y / May / 2d, year_month_day(++bd));
		EXPECT_EQ(2023y / May / 2d, year_month_day(bd++));
		EXPECT_EQ(2023y / May / 3d, year_month_day(bd));

		EXPECT_EQ(2023y / May / 2d, year_month_day(--bd));
		EXPECT_EQ(2023y / May / 2d, year_month_day(bd--));
		EXPECT_EQ(2023y / April / 28d, year_month_day(bd));
	}

	TEST(business_day, operator_addition_subtraction_assignment_1)
	{
		const auto& c = make_calendar_england();

		auto bd = business_day{ 2023y / April / 28d, &c };

		EXPECT_EQ(2023y / May / 9d, year_month_day(bd += business_days{ 5 })); // May 1 and May 8 are holidays
		EXPECT_EQ(2023y / April / 28d, year_month_day(bd -= business_days{ 5 }));

		EXPECT_EQ(2023y / April / 28d, year_month_day(bd += business_days{ 0 }));

		EXPECT_EQ(2023y / April / 27d, year_month_day(bd += business_days{ -1 }));
		EXPECT_EQ(2023y / April / 28d, year_month_day(bd -= business_days{ -1 }));
	}

	TEST(business_day, operator_addition_subtraction_assignment_2) // outside the calendar
	{
		const auto& c = make_calendar_england();

		auto first = business_day{ 2018y / January / 2d, &c };
		EXPECT_THROW(first -= business_days{ 1 }, out_of_range);
		EXPECT_EQ(2018y / January / 2d, year_month_day(first)); // not moved

		auto last = business_day{ 2034y / December / 29d, &c };
		EXPECT_THROW(last += business_days{ 1 }, out_of_range);
		EXPECT_EQ(2034y / December / 29d, year_month_day(last)); // not moved
	}

	TEST(business_day, operator_addition_subtraction_1)
	{
		const auto& c = make_calendar_england();

		const auto bd = business_day{ 2023y / April / 28d, &c };

		EXPECT_EQ(2023y / May / 9d, year_month_day(bd + business_days{ 5 }));
		EXPECT_EQ(2023y / May / 9d, year_month_day(business_days{ 5 } + bd));
		EXPECT_EQ(2023y / April / 27d, year_month_day(bd - business_days{ 1 }));
	}

	TEST(business_day, operator_addition_subtraction_2) // there and back, and in one or more steps
	{
		const auto& c = make_calendar_england();

		const auto bd = business_day{ 2023y / April / 28d, &c };

		for (auto n = -300; n <= 300; ++n)
		{
			const auto bds = business_days{ n };

			EXPECT_EQ(year_month_day(bd), year_month_day(bd + bds - bds));
			EXPECT_EQ(year_month_day(bd + bds + business_days{ 7 }), year_month_day(bd + (bds + business_days{ 7 })));
		}
	}

	template<typename T1, typename T2>
	concept _can_add = requires(T1 x, T2 y) { x + y; };

	template<typename T1, typename T2>
	concept _can_subtract = requires(T1 x, T2 y) { x - y; };

	TEST(business_day, operator_addition_subtraction_3) // only business_days
	{
		static_assert(_can_add<business_day, business_days>);
		static_assert(_can_add<business_days, business_day>);
		static_assert(_can_subtract<business_day, business_days>);

		static_assert(!_can_add<business_day, days>);
		static_assert(!_can_add<days, business_day>);
		static_assert(!_can_subtract<business_day, days>);

		static_assert(!_can_add<business_day, months>);
		static_assert(!_can_add<months, business_day>);
		static_assert(!_can_subtract<business_day, months>);

		static_assert(!_can_add<business_day, years>);
		static_assert(!_can_add<years, business_day>);
		static_assert(!_can_subtract<business_day, years>);
	}

	TEST(business_day, operator_year_month_day) // implicit
	{
		static_assert(is_convertible_v<business_day, year_month_day>);

		const auto& c = make_calendar_england();
		const auto bd = business_day{ 2023y / May / 2d, &c };

		const year_month_day ymd = bd;
		EXPECT_EQ(2023y / May / 2d, ymd);

		// functions with overloads for both year_month_day and sys_days (do not compile if both conversions are implicit)
		EXPECT_TRUE(c.is_business_day(bd));
		EXPECT_EQ(2023y / May / 2d, Following.adjust(bd, c));
	}

	TEST(business_day, operator_sys_days) // explicit
	{
		static_assert(is_constructible_v<sys_days, business_day>);
		static_assert(!is_convertible_v<business_day, sys_days>);

		const auto& c = make_calendar_england();
		const auto bd = business_day{ 2023y / May / 2d, &c };

		EXPECT_EQ(sys_days{ 2023y / May / 2d }, sys_days{ bd });
		EXPECT_EQ(Tuesday, weekday{ sys_days{ bd } });
	}

	TEST(business_day, get_calendar_1)
	{
		const auto& c = make_calendar_england();

		auto bd = business_day{ 2023y / May / 2d, &c };
		EXPECT_EQ(&c, bd.get_calendar());

		// the same after a move
		++bd;
		EXPECT_EQ(&c, bd.get_calendar());
	}

	TEST(business_day, get_calendar_2) // a month later, in the same calendar
	{
		const auto& c = make_calendar_england();

		const auto bd = business_day{ 2023y / March / 29d, &c };

		const auto cal = bd.get_calendar();
		const auto later = business_day{ Following.adjust(year_month_day{ bd } + months{ 1 }, *cal), cal }; // April 29 is a Saturday, May 1 is a holiday

		EXPECT_TRUE((later == business_day{ 2023y / May / 2d, &c }));
	}

	TEST(business_day, not_ok_1)
	{
		const auto& c = make_calendar_england();

		EXPECT_THROW((business_day{ 2023y / February / 30d, &c }), domain_error); // although March 2 is a business day
		EXPECT_THROW((business_day{ 2023y / April / 31d, &c }), domain_error);
	}

	TEST(business_day_on_or_after, business_day_on_or_after_1)
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE((business_day{ 2023y / April / 28d, &c } == business_day_on_or_after(2023y / April / 28d, &c))); // already a business day
		EXPECT_TRUE((business_day{ 2023y / May / 2d, &c } == business_day_on_or_after(2023y / April / 29d, &c))); // over a weekend and a holiday (May 1)
	}

	TEST(business_day_on_or_after, business_day_on_or_after_2) // the first business day of a month
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE((business_day{ 2023y / May / 2d, &c } == business_day_on_or_after(2023y / May / 1d, &c)));
	}

	TEST(business_day_on_or_after, business_day_on_or_after_3)
	{
		const auto& c = make_calendar_england();

		EXPECT_THROW(static_cast<void>(business_day_on_or_after(2023y / February / 30d, &c)), domain_error); // not .ok()
		EXPECT_THROW(static_cast<void>(business_day_on_or_after(2034y / December / 30d, &c)), out_of_range); // no more business days in the calendar
	}

	TEST(business_day_on_or_after, business_day_on_or_after_4) // sys_days, and a type which converts to it
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE((business_day{ 2023y / May / 2d, &c } == business_day_on_or_after(sys_days{ 2023y / April / 29d }, &c)));
		EXPECT_TRUE((business_day{ 2023y / May / 2d, &c } == business_day_on_or_after(2023y / May / Monday[1], &c)));

		EXPECT_THROW(static_cast<void>(business_day_on_or_after(sys_days{ 2034y / December / 30d }, &c)), out_of_range);
	}

	TEST(business_day_on_or_before, business_day_on_or_before_1)
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE((business_day{ 2023y / May / 2d, &c } == business_day_on_or_before(2023y / May / 2d, &c))); // already a business day
		EXPECT_TRUE((business_day{ 2023y / April / 28d, &c } == business_day_on_or_before(2023y / May / 1d, &c))); // over a holiday and a weekend
	}

	TEST(business_day_on_or_before, business_day_on_or_before_2) // the last business day of a month
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE((business_day{ 2023y / April / 28d, &c } == business_day_on_or_before(2023y / April / last, &c)));
	}

	TEST(business_day_on_or_before, business_day_on_or_before_3)
	{
		const auto& c = make_calendar_england();

		EXPECT_THROW(static_cast<void>(business_day_on_or_before(2023y / February / 30d, &c)), domain_error); // not .ok()
		EXPECT_THROW(static_cast<void>(business_day_on_or_before(2018y / January / 1d, &c)), out_of_range); // no earlier business days in the calendar
	}

	TEST(business_day_on_or_before, business_day_on_or_before_4) // sys_days, and a type which converts to it
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE((business_day{ 2023y / April / 28d, &c } == business_day_on_or_before(sys_days{ 2023y / May / 1d }, &c)));
		EXPECT_TRUE((business_day{ 2023y / April / 28d, &c } == business_day_on_or_before(2023y / May / Monday[1], &c)));

		EXPECT_THROW(static_cast<void>(business_day_on_or_before(sys_days{ 2018y / January / 1d }, &c)), out_of_range);
	}

}
