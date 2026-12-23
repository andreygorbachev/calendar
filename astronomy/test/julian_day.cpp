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

#include <julian_day.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace astronomy
	{

		TEST(calculate_date, calculate_date)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 7 "Julian Day", Example 7.c (p. 64)
			const auto [d, m, y] = _julian_day::calculate_date(2'436'116.31);
			EXPECT_EQ(1957, y);
			EXPECT_EQ(10, m); // October
			EXPECT_NEAR(4.81, d, 0.01);
		}

		TEST(to_sys_seconds, to_sys_seconds)
		{
			// the same example (Meeus, Example 7.c): JD 2436116.31 is 1957 October 4.81 (the launch of Sputnik 1), that is 19:26:24
			const auto expected = sys_seconds{ sys_days{ 1957y / October / 4d } + 19h + 26min + 24s };
			EXPECT_EQ(expected, _julian_day::to_sys_seconds(2'436'116.31));

			// the epoch of sys_days
			EXPECT_EQ(sys_seconds{}, _julian_day::to_sys_seconds(2'440'587.5));
		}

	}

}
