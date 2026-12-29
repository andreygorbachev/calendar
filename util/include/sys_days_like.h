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

#pragma once

#include <chrono>
#include <concepts>


namespace gregorian
{

	namespace util
	{

		// for functions which take a day either as a std::chrono::year_month_day (the primary interface) or as a std::chrono::sys_days (faster):
		//
		//	auto f(const std::chrono::year_month_day& ymd);
		//
		//	template<util::sys_days_like T>
		//	auto f(const T& sd);
		//
		// Why not just 2 ordinary overloads, f(const year_month_day&) and f(const sys_days&)?
		// Because some types convert to both, and then the call is ambiguous and does not compile, e.g. the last day of a month:
		//
		//	f(2023y / April / last); // a std::chrono::year_month_day_last
		//
		// An implicit conversion can not be used to match the argument of a template, so f(const T&) sees the type which is actually passed,
		// and the concept lets it take only what the year_month_day overload can not. So there is always exactly one overload to call:
		//
		//	year_month_day                              year_month_day
		//	2023y / April / last                        year_month_day (converts to both)
		//	business_day                                year_month_day (converts to both)
		//	sys_days                                    sys_days
		//	2023y / May / Monday[1], Monday[last]       sys_days (converts only to it)
		//
		// The first part of the concept is needed as a sys_days converts to year_month_day as well.
		// Not just std::same_as<T, sys_days>, as then 2023y / May / Monday[1] would not compile.
		template<typename T>
		concept sys_days_like =
			std::same_as<T, std::chrono::sys_days> ||
			(std::convertible_to<T, std::chrono::sys_days> && !std::convertible_to<T, std::chrono::year_month_day>);

	}

}
