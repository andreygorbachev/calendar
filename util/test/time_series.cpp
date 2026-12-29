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
		TEST(time_series, constructor_1)
		{
			constexpr auto p = days_period{ 2023y / January / 1d, 2023y / June / 5d };

			static_assert(p == time_series<double>{ p }.get_period());
		}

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

		TEST(time_series, operator_subscript_5) // the types which convert to year_month_day or sys_days
		{
			auto ts = time_series<int>{ days_period{ 2023y / January / 1d, 2023y / December / 31d } };
			ts[2023y / April / last] = 1;
			ts[2023y / May / Monday[1]] = 2;

			const auto& cts = ts;
			EXPECT_EQ(1, cts[2023y / April / 30d]);
			EXPECT_EQ(1, cts[2023y / April / last]);
			EXPECT_EQ(2, cts[2023y / May / 1d]);
			EXPECT_EQ(2, cts[2023y / May / Monday[1]]);
		}

		TEST(time_series, operator_subscript_6) // the exception says which day it was
		{
			const auto ts = time_series<int>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };

			try
			{
				static_cast<void>(ts[2023y / June / 6d]);
				FAIL();
			}
			catch (const out_of_range& e)
			{
				EXPECT_STREQ("2023-06-06 is not between 2023-01-01 and 2023-06-05", e.what());
			}
		}

		TEST(time_series, operator_equal_to)
		{
			constexpr auto p = days_period{ 2023y / January / 1d, 2023y / June / 5d };

			constexpr auto f = [](const days_period& p, const double x)
			{
				auto ts = time_series<double>{ p };
				ts[2023y / January / 3d] = x;
				return ts;
			};

			static_assert(f(p, 3.4269) == f(p, 3.4269));
		}

		TEST(time_series, operator_not_equal_to)
		{
			constexpr auto p = days_period{ 2023y / January / 1d, 2023y / June / 5d };

			constexpr auto f = [](const days_period& p, const double x)
			{
				auto ts = time_series<double>{ p };
				ts[2023y / January / 3d] = x;
				return ts;
			};

			static_assert(f(p, 3.4269) != f(p, 3.427));

			// same length and same values, but a different period
			constexpr auto q = days_period{ 2023y / January / 2d, 2023y / June / 6d };
			static_assert(time_series<double>{ p } != time_series<double>{ q });
		}

		TEST(time_series_bool, constructor_1)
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

		TEST(time_series_bool, constructor_2)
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

		TEST(time_series_bool, constructor_3)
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

		TEST(time_series_bool, operator_subscript_5) // the types which convert to year_month_day or sys_days
		{
			auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / December / 31d } };
			ts[2023y / April / last] = true;
			ts[2023y / May / Monday[1]] = true;

			const auto& cts = ts;
			EXPECT_EQ(true, cts[2023y / April / 30d]);
			EXPECT_EQ(true, cts[2023y / April / last]);
			EXPECT_EQ(true, cts[2023y / May / 1d]);
			EXPECT_EQ(true, cts[2023y / May / Monday[1]]);
		}

		TEST(time_series_bool, operator_subscript_6) // the exception says which day it was
		{
			const auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };

			try
			{
				static_cast<void>(ts[2023y / June / 6d]);
				FAIL();
			}
			catch (const out_of_range& e)
			{
				EXPECT_STREQ("2023-06-06 is not between 2023-01-01 and 2023-06-05", e.what());
			}
		}

		TEST(time_series_bool, operator_equal_to)
		{
			constexpr auto p = days_period{ 2023y / January / 1d, 2023y / June / 5d };

			constexpr auto f = [](const days_period& p, const bool x)
			{
				auto ts = time_series<bool>{ p };
				ts[2023y / January / 3d] = x;
				return ts;
			};

			static_assert(f(p, true) == f(p, true));
		}

		TEST(time_series_bool, operator_not_equal_to)
		{
			constexpr auto p = days_period{ 2023y / January / 1d, 2023y / June / 5d };

			constexpr auto f = [](const days_period& p, const bool x)
			{
				auto ts = time_series<bool>{ p };
				ts[2023y / January / 3d] = x;
				return ts;
			};

			static_assert(f(p, true) != f(p, false));

			// same length and same values, but a different period
			constexpr auto q = days_period{ 2023y / January / 2d, 2023y / June / 6d };
			static_assert(time_series<bool>{ p } != time_series<bool>{ q });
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

		TEST(time_series_bool, count_4) // part of one chunk
		{
			constexpr auto f = []()
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };

				ts[2023y / January / 3d] = true; // before the period
				ts[2023y / January / 4d] = true;
				ts[2023y / January / 10d] = true;
				ts[2023y / January / 20d] = true;
				ts[2023y / January / 21d] = true; // after the period

				return ts.count(days_period{ 2023y / January / 4d, 2023y / January / 20d });
			};

			static_assert(3uz == f());
		}

		TEST(time_series_bool, count_5) // several chunks, from the middle of the first one to the middle of the last one
		{
			constexpr auto f = []()
			{
				auto ts = time_series<bool>{ days_period{ 2023y / January / 1d, 2023y / June / 5d } };

				ts[2023y / January / 3d] = true; // before the period
				ts[2023y / January / 4d] = true;
				ts[2023y / April / 1d] = true;
				ts[2023y / May / 20d] = true;
				ts[2023y / May / 21d] = true; // after the period

				return ts.count(days_period{ 2023y / January / 4d, 2023y / May / 20d });
			};

			static_assert(3uz == f());
		}

		TEST(time_series_bool, get_chunk_size_1)
		{
			static_assert(64uz == time_series<bool>::get_chunk_size());
		}

		// dates which are not .ok(): this is what happens now, not what should happen (ToDo: decide, probably throw)
		TEST(time_series, not_ok_1)
		{
			auto ts = time_series<int>{ days_period{ 2023y / January / 1d, 2023y / December / 31d } };
			ts[2023y / February / 30d] = 1;

			EXPECT_EQ(1, ts[2023y / March / 2d]); // converted
		}

	}

}
