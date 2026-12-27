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

#include <schedule.h>

#include <cassert>
#include <chrono>
#include <initializer_list>
#include <utility>


namespace gregorian
{

	namespace static_data
	{

		namespace _registry
		{

			// a known schedule from a list of dates per year (like a wall calendar for each year),
			// for the period from the beginning of the first year to the end of the last one
			[[nodiscard]] inline constexpr auto make_known_schedule(
				std::initializer_list<schedule::dates> years
			) -> schedule
			{
				auto holidays = schedule::dates{};
				for (const auto& y : years)
				{
					assert(!y.empty());
					assert(_make_from(y).year() == _make_until(y).year()); // all the dates are in the same year
					assert(holidays.empty() || _make_from(y).year() == _make_until(holidays).year() + std::chrono::years{ 1 }); // the years follow each other

					holidays.insert(y.cbegin(), y.cend());
				}

				return schedule{ std::move(holidays) }; // the period is made from the dates
			}

		}

	}

}
