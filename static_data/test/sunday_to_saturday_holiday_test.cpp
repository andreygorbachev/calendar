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

#include <sunday_to_saturday_holiday.h>

#include <annual_holidays.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		constexpr auto _April27 = named_holiday{ April / 27d };
		constexpr auto _KingsDay = sunday_to_saturday_holiday{ &_April27 };

		TEST(sunday_to_saturday_holiday, make_holiday_1)
		{
			static_assert(2026y / April / 27d == _KingsDay.make_holiday(2026y)); // a Monday
			static_assert(2024y / April / 27d == _KingsDay.make_holiday(2024y)); // a Saturday stays where it is
		}

		TEST(sunday_to_saturday_holiday, make_holiday_2)
		{
			static_assert(2014y / April / 26d == _KingsDay.make_holiday(2014y)); // April 27 was a Sunday
			static_assert(2025y / April / 26d == _KingsDay.make_holiday(2025y)); // April 27 was a Sunday
		}

		constexpr auto _April30 = named_holiday{ April / 30d };
		constexpr auto _QueensDay = sunday_to_saturday_holiday{ &_April30 };

		TEST(sunday_to_saturday_holiday, make_holiday_3)
		{
			static_assert(2006y / April / 29d == _QueensDay.make_holiday(2006y)); // April 30 was a Sunday
			static_assert(2013y / April / 30d == _QueensDay.make_holiday(2013y)); // a Tuesday
		}

		TEST(sunday_to_saturday_holiday, make_holiday_4)
		{
			// with another kind of holiday (always a Sunday, so always the day before)
			constexpr auto _HolySaturday = sunday_to_saturday_holiday{ &EasterSunday };

			static_assert(2026y / April / 4d == _HolySaturday.make_holiday(2026y));
			static_assert(HolySaturday.make_holiday(2027y) == _HolySaturday.make_holiday(2027y));
		}

	}

}
