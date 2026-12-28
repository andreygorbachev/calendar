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

#include <business_days.h>

#include <gtest/gtest.h>

#include <chrono>
#include <type_traits>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	TEST(business_days, default_constructor)
	{
		static_assert(0 == business_days{}.count());
	}

	TEST(business_days, constructor_1)
	{
		static_assert(2 == business_days{ 2 }.count());
		static_assert(0 == business_days{ 0 }.count());
		static_assert(-2 == business_days{ -2 }.count());
	}

	TEST(business_days, constructor_2) // only explicitly from a number
	{
		static_assert(!is_convertible_v<int, business_days>);
	}

	TEST(business_days, constructor_3) // business days and days are different things
	{
		static_assert(!is_constructible_v<business_days, days>);
		static_assert(!is_constructible_v<days, business_days>);
	}

	TEST(business_days, operator_equal_to)
	{
		static_assert(business_days{ 2 } == business_days{ 2 });
		static_assert(business_days{ 2 } != business_days{ -2 });
	}

	TEST(business_days, operator_three_way_comparison)
	{
		static_assert(business_days{ 1 } < business_days{ 2 });
		static_assert(business_days{ -1 } < business_days{ 0 });
		static_assert(business_days{ 2 } >= business_days{ 2 });
	}

	TEST(business_days, operator_unary)
	{
		static_assert(business_days{ 2 } == +business_days{ 2 });
		static_assert(business_days{ -2 } == -business_days{ 2 });
	}

	TEST(business_days, operator_increment_decrement)
	{
		auto bds = business_days{ 2 };

		EXPECT_EQ(business_days{ 3 }, ++bds);
		EXPECT_EQ(business_days{ 3 }, bds++);
		EXPECT_EQ(business_days{ 4 }, bds);

		EXPECT_EQ(business_days{ 3 }, --bds);
		EXPECT_EQ(business_days{ 3 }, bds--);
		EXPECT_EQ(business_days{ 2 }, bds);
	}

	TEST(business_days, operator_addition_subtraction_assignment)
	{
		auto bds = business_days{ 2 };

		EXPECT_EQ(business_days{ 5 }, bds += business_days{ 3 });
		EXPECT_EQ(business_days{ -1 }, bds -= business_days{ 6 });
	}

	TEST(business_days, operator_addition_subtraction)
	{
		static_assert(business_days{ 5 } == business_days{ 2 } + business_days{ 3 });
		static_assert(business_days{ -1 } == business_days{ 2 } - business_days{ 3 });
	}

}
