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

#include <sys_days_like.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	namespace util
	{

		TEST(sys_days_like, sys_days_like_1)
		{
			static_assert(sys_days_like<sys_days>);

			// convert only to sys_days
			static_assert(sys_days_like<year_month_weekday>); // e.g. 2023y / May / Monday[1]
			static_assert(sys_days_like<year_month_weekday_last>); // e.g. 2023y / May / Monday[last]
		}

		TEST(sys_days_like, sys_days_like_2) // for the overload with year_month_day
		{
			static_assert(!sys_days_like<year_month_day>);
			static_assert(!sys_days_like<year_month_day_last>); // e.g. 2023y / April / last
		}

		TEST(sys_days_like, sys_days_like_3) // not a day, or not in the same calendar system
		{
			static_assert(!sys_days_like<sys_seconds>);
			static_assert(!sys_days_like<local_days>);
			static_assert(!sys_days_like<days>);
			static_assert(!sys_days_like<int>);
		}

	}

}
