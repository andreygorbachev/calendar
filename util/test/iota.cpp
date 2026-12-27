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

#include <iota.h>
#include <period.h>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	namespace util
	{

		TEST(iota, iota_1)
		{
			constexpr auto p = days_period{ 2025y / May / 25d, 2025y / May / 30d };

			constexpr auto expected = array<sys_days, 6>{
				2025y / May / 25d,
				2025y / May / 26d,
				2025y / May / 27d,
				2025y / May / 28d,
				2025y / May / 29d,
				2025y / May / 30d
			};

			static_assert(ranges::equal(expected, util::iota(p)));
		}

		TEST(iota, iota_2)
		{
			constexpr auto p = days_period{ 2025y / May / 25d, 2025y / May / 25d };

			constexpr auto expected = array<sys_days, 1>{
				2025y / May / 25d
			};

			static_assert(ranges::equal(expected, util::iota(p)));
		}

		TEST(iota, iota_3)
		{
			constexpr auto p = days_period{ 2024y / February / 28d, 2024y / March / 1d };

			constexpr auto expected = array<sys_days, 3>{
				2024y / February / 28d,
				2024y / February / 29d,
				2024y / March / 1d
			};

			static_assert(ranges::equal(expected, util::iota(p)));
		}

	}

}
