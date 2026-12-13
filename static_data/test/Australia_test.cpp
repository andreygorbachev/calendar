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

#include <static_data.h>

#include <calendar.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		TEST(static, NSWBankHoliday)
		{
			const auto& cal = locate_calendar("Australia/NSWBankHoliday", 2026y / December / 13d);

			// the known part (2011 to 2027) and the generated part (from 2028) are both the first Monday in August
			for (auto y = 2011y; y <= 2040y; ++y)
			{
				const auto bank_holiday = year_month_day{ sys_days{ y / August / Monday[1] } };
				EXPECT_TRUE(cal.is_non_business_day(bank_holiday)) << bank_holiday;
				EXPECT_FALSE(cal.is_non_business_day(sys_days{ bank_holiday } + days{ 7 })) << bank_holiday;
			}

			// no weekend
			EXPECT_FALSE(cal.is_non_business_day(2022y / August / 6d)); // Saturday
			EXPECT_FALSE(cal.is_non_business_day(2022y / August / 7d)); // Sunday
		}

		TEST(static, SydneyBanks)
		{
			const auto asof = 2026y / December / 13d;
			const auto cal =
				locate_calendar("Australia/Sydney", asof) |
				locate_calendar("Australia/NSWBankHoliday", asof);

			EXPECT_TRUE(cal.is_non_business_day(2022y / August / 1d)); // Bank Holiday
			EXPECT_FALSE(cal.is_non_business_day(2022y / August / 2d));
			EXPECT_TRUE(cal.is_non_business_day(2022y / August / 6d)); // Saturday, from the Sydney calendar
			EXPECT_TRUE(cal.is_non_business_day(2022y / October / 3d)); // Labour Day, from the Sydney calendar

			// the Bank Holiday is not a public holiday
			EXPECT_FALSE(locate_calendar("Australia/Sydney", asof).is_non_business_day(2022y / August / 1d));
		}

	}

}
