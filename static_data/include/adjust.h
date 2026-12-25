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

#include <business_day_adjuster_interface.h>
#include <calendar.h>
#include <schedule.h>


namespace gregorian
{

	namespace static_data
	{

		// moves each of the dates which is not a business day in the calendar with the adjuster, the other dates stay
		// (unlike calendar::substitute, the dates are not the holidays of the calendar, e.g. the Employment Situation release dates and the federal holidays;
		// dates which are moved to the same day, or to another date in dates, become one)
		// should it be in algorithms?
		inline /*constexpr*/ auto adjust(
			const schedule::dates& dates, // or take a copy and adjust in place?
			const business_day_adjuster& adjuster,
			const calendar& calendar
		) -> schedule::dates
		{
			auto result = schedule::dates{};
			for (const auto& d : dates)
				result.insert(
					result.end(), // this implicitly assumes that adjusted dates are in increasing order, not sure if that is the right design choice
					adjuster.adjust(d, calendar)
				); // use ranges?
			return result;
		}

	}

}
