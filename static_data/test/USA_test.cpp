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
#include <algorithm>
#include <iterator>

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

		TEST(static, SIFMA)
		{
			const auto& cal0 = locate_calendar("America/SIFMA", Epoch.get_from());
			EXPECT_FALSE(cal0.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal0.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal0.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal1a = locate_calendar("America/SIFMA", 2012y / October / 28d);
			EXPECT_FALSE(cal1a.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal1a.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal1a.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal1b = locate_calendar("America/SIFMA", 2012y / October / 29d);
			EXPECT_TRUE(cal1b.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal1b.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal1b.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal2a = locate_calendar("America/SIFMA", 2018y / November / 30d);
			EXPECT_TRUE(cal2a.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal2a.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal2a.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal2b = locate_calendar("America/SIFMA", 2018y / December / 1d);
			EXPECT_TRUE(cal2b.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_TRUE(cal2b.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal2b.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal3a = locate_calendar("America/SIFMA", 2021y / July / 13d);
			EXPECT_TRUE(cal3a.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_TRUE(cal3a.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal3a.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal3b = locate_calendar("America/SIFMA", 2021y / July / 14d);
			EXPECT_TRUE(cal3b.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_TRUE(cal3b.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_TRUE(cal3b.is_non_business_day(2022y / June / 20d)); // Juneteenth
		}

		TEST(static, SOFR)
		{
			// SOFR differ from SIFMA only on some Good Friday days
			const auto expected_diffs = schedule::dates
			{
				2021y / April / 2d,
				2023y / April / 7d,
				2026y / April / 3d,
			};

			const auto as_of_date = 2026y / April / 9d;
			const auto& SOFR_calendar = locate_calendar("America/SOFR", as_of_date);
			const auto& SIFMA_calendar = locate_calendar("America/SIFMA", as_of_date);

			const auto SOFR_start_date = 2018y / April / 2d;
			const auto comparison_period = days_period{ SOFR_start_date, as_of_date }; // should we do it over the Epoch?

			auto diffs = schedule::dates{};
			ranges::set_symmetric_difference(
				SOFR_calendar.make_business_days_schedule(comparison_period).get_dates(),
				SIFMA_calendar.make_business_days_schedule(comparison_period).get_dates(),
				inserter(diffs, diffs.begin())
			);

			EXPECT_EQ(expected_diffs, diffs);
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
