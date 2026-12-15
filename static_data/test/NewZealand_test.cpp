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

		TEST(static, NewZealand)
		{
			const auto& cal = locate_calendar("Pacific/NewZealand", 2026y / December / 15d);

			// section 45: New Year's Day on Saturday 1 January 2028 is moved to Monday 3 January, and 2 January (Sunday) to Tuesday 4 January
			EXPECT_TRUE(cal.is_non_business_day(2028y / January / 3d));
			EXPECT_TRUE(cal.is_non_business_day(2028y / January / 4d));
			EXPECT_FALSE(cal.is_non_business_day(2028y / January / 5d));

			// section 45A: Waitangi Day on Sunday 6 February 2028 is moved to Monday 7 February
			EXPECT_TRUE(cal.is_non_business_day(2028y / February / 7d));
			EXPECT_FALSE(cal.is_non_business_day(2028y / February / 8d));

			// section 45: Christmas Day on Sunday 25 December 2033 is moved to Tuesday 27 December, Boxing Day stays on Monday 26 December
			EXPECT_TRUE(cal.is_non_business_day(2033y / December / 26d));
			EXPECT_TRUE(cal.is_non_business_day(2033y / December / 27d));
			EXPECT_FALSE(cal.is_non_business_day(2033y / December / 28d));

			// section 45A and section 44(4): ANZAC Day on Sunday 25 April 2038 is moved to Monday 26 April, which is Easter Monday,
			// so they are treated as 1 day, and Tuesday 27 April is not a public holiday
			EXPECT_TRUE(cal.is_non_business_day(2038y / April / 26d));
			EXPECT_FALSE(cal.is_non_business_day(2038y / April / 27d));
		}

	}

}
