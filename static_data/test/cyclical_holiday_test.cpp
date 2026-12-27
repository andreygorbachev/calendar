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

#include <cyclical_holiday.h>

#include <annual_holidays.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		TEST(cyclical_holiday, make_holiday_1)
		{
			constexpr auto _InaugurationDay = cyclical_holiday{
				named_holiday{ January / 20d },
				1965y,
				years{ 4 }
			};

			static_assert(2025y / January / 20d == _InaugurationDay.make_holiday(2025y));
			static_assert(!_InaugurationDay.make_holiday(2026y).ok());
			static_assert(!_InaugurationDay.make_holiday(2027y).ok());
			static_assert(!_InaugurationDay.make_holiday(2028y).ok());
			static_assert(2029y / January / 20d == _InaugurationDay.make_holiday(2029y));
		}

		TEST(cyclical_holiday, make_holiday_2)
		{
			constexpr auto _InaugurationDay = cyclical_holiday{
				named_holiday{ January / 20d },
				1965y,
				years{ 4 }
			};

			static_assert(2025y / January / 20d == _InaugurationDay.make_holiday(2025y));
			static_assert(!_InaugurationDay.make_holiday(2024y).ok());
			static_assert(!_InaugurationDay.make_holiday(2023y).ok());
			static_assert(!_InaugurationDay.make_holiday(2022y).ok());
			static_assert(2021y / January / 20d == _InaugurationDay.make_holiday(2021y));
		}

		TEST(cyclical_holiday, make_holiday_3)
		{
			constexpr auto _InaugurationDay = cyclical_holiday{
				named_holiday{ January / 20d },
				1965y,
				years{ 4 }
			};

			static_assert(1961y / January / 20d == _InaugurationDay.make_holiday(1961y)); // year before start does not make sense, but it works
			static_assert(!_InaugurationDay.make_holiday(1962y).ok());
			static_assert(!_InaugurationDay.make_holiday(1963y).ok());
			static_assert(!_InaugurationDay.make_holiday(1964y).ok());
			static_assert(1965y / January / 20d == _InaugurationDay.make_holiday(1965y));
		}

	}

}
