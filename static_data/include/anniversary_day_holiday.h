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

		// New Zealand provincial anniversary day - section 44(1)(k) of the Holidays Act 2003:
		// "the day of the anniversary of a province or the day locally observed as that day"
		// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
		// "Provincial anniversary days are generally observed on the Monday nearest to the actual day"
		// (some provinces have exceptions - they are not covered by this class)
		class _anniversary_day_holiday final : public annual_holiday
		{

		public:

			explicit constexpr _anniversary_day_holiday(std::chrono::month_day actual_day) noexcept;

		private:

			constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

		private:

			std::chrono::month_day _actual_day;

		};


		inline constexpr _anniversary_day_holiday::_anniversary_day_holiday(std::chrono::month_day actual_day) noexcept :
			_actual_day{ actual_day }
		{
		}

		inline constexpr auto _anniversary_day_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
		{
			// the nearest Monday is never more than 3 days away (and there is never a tie), so it is the first Monday on or after 3 days before the actual day
			const auto from = std::chrono::sys_days{ y / _actual_day } - std::chrono::days{ 3 };
			return from + (std::chrono::Monday - std::chrono::weekday{ from });
		}

	}

}
