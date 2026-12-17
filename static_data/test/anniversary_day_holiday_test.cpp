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


#include <anniversary_day_holiday.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		TEST(_anniversary_day_holiday, make_holiday)
		{
			const auto h = _anniversary_day_holiday{ January / 22d };

			// 22 January on each day of the week
			EXPECT_EQ(2018y / January / 22d, h.make_holiday(2018y)); // Monday - the same day
			EXPECT_EQ(2013y / January / 21d, h.make_holiday(2013y)); // Tuesday - the Monday before
			EXPECT_EQ(2014y / January / 20d, h.make_holiday(2014y)); // Wednesday - the Monday before
			EXPECT_EQ(2015y / January / 19d, h.make_holiday(2015y)); // Thursday - the Monday before
			EXPECT_EQ(2010y / January / 25d, h.make_holiday(2010y)); // Friday - the Monday after
			EXPECT_EQ(2011y / January / 24d, h.make_holiday(2011y)); // Saturday - the Monday after
			EXPECT_EQ(2012y / January / 23d, h.make_holiday(2012y)); // Sunday - the Monday after
		}

	}

}
