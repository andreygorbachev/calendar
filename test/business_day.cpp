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

	TEST(business_day, constructor_1) // no adjustment
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ 2023y / May / 2d, &c }));

		EXPECT_THROW((business_day{ 2023y / May / 1d, &c }), domain_error); // a holiday
		EXPECT_THROW((business_day{ 2023y / April / 29d, &c }), domain_error); // a Saturday
	}

	TEST(business_day, constructor_2) // with an adjuster
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ 2023y / April / 29d, &c, Following }));
		EXPECT_EQ(2023y / April / 28d, year_month_day(business_day{ 2023y / May / 1d, &c, Preceding }));

		// a business day stays where it is
		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ 2023y / May / 2d, &c, Following }));
		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ 2023y / May / 2d, &c, Preceding }));

		// an adjuster which does not give a business day
		EXPECT_THROW((business_day{ 2023y / April / 29d, &c, SundayFollowing }), domain_error); // a Saturday
	}

	TEST(business_day, constructor_3) // not .ok()
	{
		const auto& c = make_calendar_england();

		EXPECT_THROW((business_day{ 2023y / February / 30d, &c }), domain_error);
		EXPECT_THROW((business_day{ 2023y / April / 31d, &c, Following }), domain_error); // would be May 1, moved to May 2
	}

	TEST(business_day, constructor_4) // outside the calendar
	{
		const auto& c = make_calendar_england();

		EXPECT_THROW((business_day{ 2017y / December / 29d, &c }), out_of_range);

		// adjusted to outside the calendar
		EXPECT_THROW((business_day{ 2018y / January / 1d, &c, Preceding }), out_of_range);
	}

	TEST(business_day, constructor_5) // via year_month_day (does not compile if there is an overload for sys_days as well)
	{
		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, year_month_day(business_day{ sys_days{ 2023y / May / 2d }, &c }));

		EXPECT_EQ(2023y / April / 28d, year_month_day(business_day{ 2023y / April / last, &c, Preceding })); // April 30 is a Sunday
		EXPECT_EQ(2023y / December / 29d, year_month_day(business_day{ 2023y / December / last, &c, Preceding })); // December 31 is a Sunday
	}

	TEST(business_day, constructor_6) // from a pointer to a calendar only (so not from a temporary)
	{
		static_assert(is_constructible_v<business_day, year_month_day, const calendar*>);
		static_assert(!is_constructible_v<business_day, year_month_day, const calendar&>);
		static_assert(!is_constructible_v<business_day, year_month_day, calendar>);
	}

}
