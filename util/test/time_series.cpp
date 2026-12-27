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

#include <time_series.h>
#include <period.h>

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>


using namespace std;
using namespace std::chrono;
using namespace gregorian::util;


namespace gregorian
{

	namespace util
	{

		// a time_series can not be a constexpr variable (its std::vector can not outlive the evaluation), but it can be used inside one
		TEST(time_series, constructor1)
		{
			constexpr auto p = days_period{ 2023y / January / 1d, 2023y / June / 5d };

			static_assert(p == time_series<double>{ p }.get_period());
		}
		/*
		TEST(time_series, constructor2)
		{
			const auto ts = time_series<double>{ period{ sys_days{ 2023y / January / 1d }, sys_days{ 2023y / June / 5d } } };

			const auto expected = days_period{ 2023y / January / 1d, 2023y / June / 5d };
			EXPECT_EQ(expected, ts.get_period());
		}
		*/
		TEST(time_series, operator_subscript_1)
		{
			constexpr auto f = [](const year_month_day& ymd)
			{
				const auto ts = time_series<double>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				return ts[ymd];
			};

			constexpr auto expected = double{};
			static_assert(expected == f(2023y / January / 1d));
			static_assert(expected == f(2023y / June / 5d));

			EXPECT_THROW(static_cast<void>(f(2023y / June / 6d)), out_of_range);
		}

		TEST(time_series, operator_subscript_2)
		{
			constexpr auto f = []()
			{
				auto ts = time_series<double>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				ts[2023y / January / 3d] = 3.4269;
				return ts[2023y / January / 3d];
			};

			static_assert(3.4269 == f());
		}

		TEST(time_series, operator_subscript_3)
		{
			constexpr auto f = [](const sys_days& sd)
			{
				const auto ts = time_series<double>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				return ts[sd];
			};

			constexpr auto expected = double{};
			static_assert(expected == f(sys_days{ 2023y / January / 1d }));
			static_assert(expected == f(sys_days{ 2023y / June / 5d }));

			EXPECT_THROW(static_cast<void>(f(sys_days{ 2023y / June / 6d })), out_of_range);
		}

		TEST(time_series, operator_subscript_4)
		{
			constexpr auto f = []()
			{
				auto ts = time_series<double>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				const auto sd = sys_days{ 2023y / January / 3d };
				ts[sd] = 3.4269;
				return ts[sd];
			};

			static_assert(3.4269 == f());
		}

		TEST(time_series_bool, constructor1)
		{
			constexpr auto f = 2023y / January / 1d;
			constexpr auto u = f;
			constexpr auto p = days_period{ f, u };

			static_assert(p == time_series<bool>{ p }.get_period());

			constexpr auto g = [](const days_period& p, const auto& d)
			{
				const auto ts = time_series<bool>{ p };
				return ts[d];
			};

			static_assert(bool{} == g(p, f));
			static_assert(bool{} == g(p, u));
		}

		TEST(time_series_bool, constructor2)
		{
			constexpr auto cs = time_series<bool>::get_chunk_size();

			constexpr auto f = 2023y / January / 1d;
			constexpr auto u = sys_days{ f } + days{ cs } - days{ 1 };
			constexpr auto p = days_period{ f, u };

			static_assert(p == time_series<bool>{ p }.get_period());

			constexpr auto g = [](const days_period& p, const auto& d)
			{
				const auto ts = time_series<bool>{ p };
				return ts[d];
			};

			static_assert(bool{} == g(p, f));
			static_assert(bool{} == g(p, u));
		}

		TEST(time_series_bool, constructor3)
		{
			constexpr auto cs = time_series<bool>::get_chunk_size();

			constexpr auto f = 2023y / January / 1d;
			constexpr auto u = sys_days{ f } + days{ cs } - days{ 1 } + days{ 1 };
			constexpr auto p = days_period{ f, u };

			static_assert(p == time_series<bool>{ p }.get_period());

			constexpr auto g = [](const days_period& p, const auto& d)
			{
				const auto ts = time_series<bool>{ p };
				return ts[d];
			};

			static_assert(bool{} == g(p, f));
			static_assert(bool{} == g(p, u));
		}
		/*
		TEST(time_series_bool, constructor4)
		{
			const auto ts = time_series<bool>{ period{ sys_days{ 2023y / January / 1d }, sys_days{ 2023y / June / 5d } } };

			const auto expected = days_period{ 2023y / January / 1d, 2023y / June / 5d };
			EXPECT_EQ(expected, ts.get_period());
		}
		*/
		TEST(time_series_bool, operator_subscript_1)
		{
			constexpr auto f = [](const year_month_day& ymd)
			{
				const auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				return ts[ymd];
			};

			constexpr auto expected = bool{};
			static_assert(expected == f(2023y / January / 1d));
			static_assert(expected == f(2023y / June / 5d));

			EXPECT_THROW(static_cast<void>(f(2023y / June / 6d)), out_of_range);
		}

		TEST(time_series_bool, operator_subscript_2)
		{
			constexpr auto f = [](const bool b) -> bool // operator[] returns a reference into ts
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				ts[2023y / January / 3d] = b;
				return ts[2023y / January / 3d];
			};

			static_assert(false == f(false));
			static_assert(true == f(true));
		}

		TEST(time_series_bool, operator_subscript_3)
		{
			constexpr auto f = [](const sys_days& sd)
			{
				const auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				return ts[sd];
			};

			constexpr auto expected = bool{};
			static_assert(expected == f(sys_days{ 2023y / January / 1d }));
			static_assert(expected == f(sys_days{ 2023y / June / 5d }));

			EXPECT_THROW(static_cast<void>(f(sys_days{ 2023y / June / 6d })), out_of_range);
		}

		TEST(time_series_bool, operator_subscript_4)
		{
			constexpr auto f = [](const bool b) -> bool // operator[] returns a reference into ts
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				const auto sd = sys_days{ 2023y / January / 3d };
				ts[sd] = b;
				return ts[sd];
			};

			static_assert(false == f(false));
			static_assert(true == f(true));
		}

		TEST(time_series_bool, count_1)
		{
			constexpr auto f = []()
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };

				ts[2023y / January / 1d] = false;
				ts[2023y / January / 2d] = false;
				ts[2023y / January / 3d] = true;
				ts[2023y / January / 4d] = true;
				ts[2023y / January / 5d] = false;

				return ts.count(days_period{ 2023y / January / 1d, 2023y / January / 5d });
			};

			static_assert(2uz == f());
		}

		TEST(time_series_bool, count_2)
		{
			constexpr auto f = []()
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };

				ts[2023y / January / 1d] = false;
				ts[2023y / January / 2d] = false;
				ts[2023y / January / 3d] = true;
				ts[2023y / January / 4d] = true;
				ts[2023y / January / 5d] = false;

				return ts.count(period{ sys_days{ 2023y / January / 1d }, sys_days{ 2023y / January / 5d } });
			};

			static_assert(2uz == f());
		}

		TEST(time_series_bool, count_3)
		{
			constexpr auto f = []()
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };
				ts[2023y / January / 3d] = true;
				ts[2023y / June / 5d] = true;
				return ts.count(ts.get_period());
			};

			static_assert(2uz == f());
		}

		TEST(time_series_bool, get_chunk_size_1)
		{
			static_assert(64uz == time_series<bool>::get_chunk_size());
		}

	}

}
