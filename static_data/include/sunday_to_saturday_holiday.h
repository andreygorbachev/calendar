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

#include <annual_holiday_interface.h>

#include <chrono>


namespace gregorian
{

	namespace static_data
	{

		// another holiday, or the Saturday before it when it falls on a Sunday - the Saturday, not the business day before, as it is the day which is celebrated,
		// whatever else it is (e.g. King's Day in the Netherlands, April 27, or April 26 when April 27 is a Sunday: sunday_to_saturday_holiday{ &April27 },
		// with April27 a named_holiday)
		// it is not a holiday_adjuster (as SundayFollowing is, from a Sunday to the following business day), as those adjust to a business day of a calendar,
		// while this rule gives the day of the holiday itself
		// should it be generalized (any weekday, any number of days, e.g. Queen's Day in the Netherlands before 1980 was May 1 when April 30 was a Sunday)
		// and moved to annual_holidays.h? (only one calendar uses it so far)
		class sunday_to_saturday_holiday final : public annual_holiday
		{

		public:

			// sunday_to_saturday_holiday stores a pointer to holiday (as offset_holiday does)
			explicit constexpr sunday_to_saturday_holiday(const annual_holiday* const holiday) noexcept;

		private:

			constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

		private:

			const annual_holiday* _holiday;

		};


		inline constexpr sunday_to_saturday_holiday::sunday_to_saturday_holiday(const annual_holiday* const holiday) noexcept :
			_holiday{ holiday }
		{
		}

		inline constexpr auto sunday_to_saturday_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
		{
			const auto d = std::chrono::sys_days{ _holiday->make_holiday(y) };
			return std::chrono::weekday{ d } == std::chrono::Sunday ? d - std::chrono::days{ 1 } : d;
		}

	}

}
