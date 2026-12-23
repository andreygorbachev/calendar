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

#pragma once

#include <annual_holiday_interface.h>
#include <moon_phases.h>

#include <array>
#include <chrono>
#include <cstddef>


namespace gregorian
{

	namespace static_data
	{

		// Matariki public holiday (New Zealand): the Friday closest to the Tangaroa lunar period of the lunar month Pipiri
		// (see the Matariki Advisory Committee, "Matariki Dates 2022 - 2052", Final Report V2, 21 May 2021)
		//
		// the dates for 2022 to 2052 are set by law (Schedule 1 of Te Kahui o Matariki Public Holiday Act 2022), so they are known outright,
		// and only the dates before and after that are calculated - the calculation is our best guess, as the Committee's method
		// also depends on the sighting of Matariki and on its judgement (we have asked Professor Rangi Matamua about it)
		//
		// internal functions used by it are below the class
		// (the last quarter moon is from moon_phases.h in astronomy)


		// the first day of the Tangaroa lunar period: the date of the last quarter moon in New Zealand
		// (Tangaroa is always in June or July, when New Zealand is on NZST, UTC+12 - so no time zone database is needed;
		// the last quarter is in TD rather than UT, but delta T (1 to 3 minutes) does not change any June or July date from 2001 to 2100,
		// as no last quarter in those months is that close to midnight in New Zealand)
		inline auto _tangaroa_start(const std::chrono::sys_seconds& last_quarter) noexcept -> std::chrono::sys_days
		{
			return std::chrono::floor<std::chrono::days>(last_quarter + std::chrono::hours{ 12 });
		}


		// the Friday closest to a Tangaroa lunar period of 4 days starting on the given day
		// (if the period is from Sunday to Wednesday, the Fridays before and after are equally close - the earlier one is taken,
		// as it is in 4 of the 6 such years in Schedule 1)
		inline auto _closest_friday(const std::chrono::sys_days& tangaroa_start) noexcept -> std::chrono::sys_days
		{
			const auto days_to_friday = (std::chrono::Friday - std::chrono::weekday{ tangaroa_start }).count(); // 0 to 6
			return days_to_friday <= 4 ?
				tangaroa_start + std::chrono::days{ days_to_friday } :
				tangaroa_start + std::chrono::days{ days_to_friday - 7 };
		}


		// our best guess at the Committee's method (it does not reproduce all the dates in Schedule 1 yet)
		inline auto _matariki(const std::chrono::year& y) noexcept -> std::chrono::year_month_day
		{
			// Pipiri: the first last quarter whose date in New Zealand is on or after 19 June
			// (the earliest start of a Tangaroa lunar period in Schedule 1, in 2025 and 2044)
			const auto earliest_start = std::chrono::sys_days{ y / std::chrono::June / std::chrono::day{ 19u } };

			auto start = _tangaroa_start(astronomy::moon_phases::_last_quarter_moon(earliest_start));
			if (start < earliest_start)
				start = _tangaroa_start(astronomy::moon_phases::_last_quarter_moon(start + std::chrono::days{ 29 })); // the next last quarter (a lunar month is 29.27 to 29.84 days)

			return _closest_friday(start);
		}


		class _matariki_holiday final : public annual_holiday // should it be generalized and moved to annual_holidays.h?
		{

		private:

			/*constexpr*/ auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

		};


		inline /*constexpr*/ auto _matariki_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
		{
			using namespace std::chrono;

			// Schedule 1 of Te Kahui o Matariki Public Holiday Act 2022 (the same as in the Committee's report)
			constexpr auto known = std::array{
				2022y / June / 24d,
				2023y / July / 14d,
				2024y / June / 28d,
				2025y / June / 20d,
				2026y / July / 10d,
				2027y / June / 25d,
				2028y / July / 14d,
				2029y / July / 6d,
				2030y / June / 21d,
				2031y / July / 11d,
				2032y / July / 2d,
				2033y / June / 24d,
				2034y / July / 7d,
				2035y / June / 29d,
				2036y / July / 18d,
				2037y / July / 10d,
				2038y / June / 25d,
				2039y / July / 15d,
				2040y / July / 6d,
				2041y / July / 19d,
				2042y / July / 11d,
				2043y / July / 3d,
				2044y / June / 24d,
				2045y / July / 7d,
				2046y / June / 29d,
				2047y / July / 19d,
				2048y / July / 3d,
				2049y / June / 25d,
				2050y / July / 15d,
				2051y / June / 30d,
				2052y / June / 21d,
			};

			const auto first = known.front().year();
			const auto last = known.back().year();
			if (first <= y && y <= last)
				return known[static_cast<std::size_t>((y - first).count())];
			else
				return _matariki(y);
		}



		inline constexpr auto _Matariki = _matariki_holiday{};

	}

}
