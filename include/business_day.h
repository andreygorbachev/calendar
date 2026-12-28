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

#include "calendar.h"
#include "business_day_adjuster_interface.h"
#include "business_day_adjusters.h"

#include <cassert>
#include <chrono>
#include <stdexcept>


namespace gregorian
{

	// a day which is always a business day in its calendar
	class business_day final
	{

	public:

		// the calendar is kept (only the pointer, as std::chrono::zoned_time does with its time zone), so it can not be null,
		// it has to outlive the business_day and it must not change (the ones from locate_calendar are like that);
		// the adjuster is used only once, here, for a day which is not a business day (it is not stored);
		// throws std::domain_error if ymd is not .ok() or if the day is not a business day after the adjustment,
		// and std::out_of_range if it is outside the calendar (as the calendar does)
		//
		// std::chrono::sys_days and std::chrono::year_month_day_last (e.g. the last business day of a month, with Preceding)
		// are meant to convert to year_month_day, so there is no overload for sys_days (it would make year_month_day_last ambiguous)
		explicit constexpr business_day(
			const std::chrono::year_month_day& ymd,
			const calendar* const cal,
			const business_day_adjuster& adjuster = NoAdjustment
		);

	public:

		[[nodiscard]] constexpr operator std::chrono::year_month_day() const noexcept;

	private:

		std::chrono::year_month_day _ymd;

		const calendar* _cal;

	};



	inline constexpr business_day::business_day(
		const std::chrono::year_month_day& ymd,
		const calendar* const cal,
		const business_day_adjuster& adjuster
	) :	_ymd{ ymd },
		_cal{ cal }
	{
		assert(_cal);

		if (!_ymd.ok()) // before the adjustment, as it could move such a day to a good one
			throw std::domain_error{ "Not a valid date" };

		_ymd = adjuster.adjust(_ymd, *_cal);

		if (!_cal->is_business_day(_ymd)) // not every adjuster gives a business day (e.g. NoAdjustment)
			throw std::domain_error{ "Not a business day" };
	}


	inline constexpr business_day::operator std::chrono::year_month_day() const noexcept
	{
		return _ymd;
	}

}
