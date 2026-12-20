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

		// is file's name consistent with the name of the class?
		class _victoria_day_holiday final : public annual_holiday // should it be generalized and moved to annual_holidays.h?
		{

		private:

			// from Wikipedia:
			// observed on the last Monday preceding May 25
			constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

		};


		inline constexpr auto _victoria_day_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
		{
			// the Holidays Act, section 4 (https://laws-lois.justice.gc.ca/eng/acts/H-5/FullText.html): "The first Monday immediately preceding May 25",
			// so when May 25 is a Monday the holiday is May 18 (e.g. 2020 and 2026 - also the CORRA publication days and the Bank of Canada holiday schedule),
			// not May 25 (as GitHub Copilot's first version of this function had it)
			const auto d25 = std::chrono::sys_days{ y / std::chrono::May / std::chrono::day{ 25u } };
			const auto wd = std::chrono::weekday{ d25 };
			const auto days_back = (wd.iso_encoding() + 5u) % 7u + 1u; // iso_encoding(): Mon=1..Sun=7, so 7 days back from a Monday, 1 from a Tuesday, ..., 6 from a Sunday
			return d25 - std::chrono::days{ days_back };
		}



		inline constexpr auto _VictoriaDay = _victoria_day_holiday{};

	}

}
