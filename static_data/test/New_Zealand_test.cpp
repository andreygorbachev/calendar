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

		TEST(static, New_Zealand)
		{
			const auto& cal = locate_calendar("Pacific/New_Zealand", 2026y / December / 15d);

			// Christmas Day and Boxing Day are moved in the same calendar, so Christmas Day on Sunday 25 December 2033 is moved past Boxing Day (Monday 26) to Tuesday 27
			EXPECT_TRUE(cal.is_non_business_day(2033y / December / 27d));

			// Easter Monday is not in that calendar, so ANZAC Day on Sunday 25 April 2038 is moved to Monday 26 April (Easter Monday), not on to Tuesday 27
			EXPECT_FALSE(cal.is_non_business_day(2038y / April / 27d));
		}

	}

}
