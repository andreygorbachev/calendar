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

#include <period.h>
#include <schedule.h>
#include <static_data.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		TEST(static, Washington)
		{
			const auto as_of_date = 2023y / December / 20d;
			const auto& cal1 = locate_calendar("America/USA", as_of_date);
			const auto& cal2 = locate_calendar("America/Washington", as_of_date);

			// from the "known" part
			EXPECT_FALSE(cal2.is_business_day(2025y / January / 20d));
			EXPECT_FALSE(cal1.is_business_day(2025y / January / 20d)); // also is a MartinLutherKing

			EXPECT_FALSE(cal2.is_business_day(2021y / January / 20d));
			EXPECT_FALSE(cal2.is_business_day(2029y / January / 19d));

			EXPECT_TRUE(cal2.is_business_day(2026y / January / 20d));

			// from the "generated" part
			// as known_part grows with time, how do we keep this part "generated"?
			EXPECT_FALSE(cal2.is_business_day(2033y / January / 20d));

			EXPECT_TRUE(cal2.is_business_day(2034y / January / 20d));

			// when we have both MartinLutherKing and InaugurationDay, we do not double-counting holidays, do we?
		}

		TEST(static, New_York_weekend)
		{
			const auto& cal = locate_calendar("America/New_York", 2026y / December / 19d);
			const auto& holidays = cal.get_schedule().get_dates();

			// a holiday on a Sunday remains a public holiday and the next day is one as well, in the known and in the generated parts
			EXPECT_TRUE(holidays.contains(2023y / January / 1d));
			EXPECT_TRUE(holidays.contains(2023y / January / 2d));
			EXPECT_TRUE(holidays.contains(2027y / July / 4d));
			EXPECT_TRUE(holidays.contains(2027y / July / 5d));
			EXPECT_TRUE(holidays.contains(2034y / January / 1d));
			EXPECT_TRUE(holidays.contains(2034y / January / 2d));
			EXPECT_TRUE(holidays.contains(2034y / February / 12d)); // Lincoln's Birthday
			EXPECT_TRUE(holidays.contains(2034y / February / 13d));

			// except Flag Day, which is always a Sunday
			EXPECT_TRUE(holidays.contains(2026y / June / 14d));
			EXPECT_TRUE(cal.is_business_day(2026y / June / 15d));
			EXPECT_TRUE(holidays.contains(2036y / June / 8d));
			EXPECT_TRUE(cal.is_business_day(2036y / June / 9d));

			// a holiday on a Saturday is not moved
			EXPECT_TRUE(holidays.contains(2026y / July / 4d));
			EXPECT_TRUE(cal.is_business_day(2026y / July / 3d));
			EXPECT_TRUE(cal.is_business_day(2026y / July / 6d));
			EXPECT_TRUE(holidays.contains(2032y / December / 25d));
			EXPECT_TRUE(cal.is_business_day(2032y / December / 24d));
			EXPECT_TRUE(cal.is_business_day(2032y / December / 27d));
		}

		TEST(static, New_York_Juneteenth)
		{
			const auto& cal0 = locate_calendar("America/New_York", 2020y / October / 13d);
			EXPECT_TRUE(cal0.is_business_day(2023y / June / 19d));
			EXPECT_TRUE(cal0.is_business_day(2037y / June / 19d));

			const auto& cal1 = locate_calendar("America/New_York", 2020y / October / 14d);
			EXPECT_TRUE(cal1.is_business_day(2020y / June / 19d)); // before the law
			EXPECT_FALSE(cal1.is_business_day(2023y / June / 19d));
			EXPECT_FALSE(cal1.is_business_day(2037y / June / 19d)); // from the generated part
		}

		TEST(static, New_York_DFS_2026)
		{
			// https://www.dfs.ny.gov/industry-guidance/bank-holidays-2026
			const auto& cal = locate_calendar("America/New_York", 2026y / December / 19d);
			const auto dfs = schedule::dates{
				2026y / January / 1d,
				2026y / January / 19d,
				2026y / February / 12d,
				2026y / February / 16d,
				2026y / May / 25d,
				2026y / June / 19d,
				2026y / July / 4d,
				2026y / September / 7d,
				2026y / October / 12d,
				2026y / November / 3d,
				2026y / November / 11d,
				2026y / November / 26d,
				2026y / December / 25d,
			};

			auto holidays_2026 = schedule::dates{};
			for (const auto& d : cal.get_schedule().get_dates())
				if (d.year() == 2026y && d != 2026y / June / 14d) // without Flag Day (a Sunday), which the DFS list leaves out
					holidays_2026.insert(d);

			EXPECT_EQ(dfs, holidays_2026);
		}

		TEST(static, NFP)
		{
			const auto& cal0 = locate_calendar("America/NFP", 2026y / February / 1d);
			EXPECT_TRUE(cal0.is_business_day(2026y / February / 6d)); // scheduled
			EXPECT_FALSE(cal0.is_business_day(2026y / February / 11d)); // adjusted due to government shutdown

			const auto& cal1 = locate_calendar("America/NFP", 2026y / February / 2d); // government shutdown starts
			EXPECT_FALSE(cal1.is_business_day(2026y / February / 6d)); // scheduled
			EXPECT_FALSE(cal1.is_business_day(2026y / February / 11d)); // adjusted due to government shutdown

			const auto& cal2 = locate_calendar("America/NFP", 2026y / February / 4d); // government shutdown ends
			EXPECT_FALSE(cal2.is_business_day(2026y / February / 6d)); // scheduled
			EXPECT_TRUE(cal2.is_business_day(2026y / February / 11d)); // adjusted due to government shutdown
		}

	}

}
