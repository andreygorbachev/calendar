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

#include <period.h>

#include "schedule.h"

#include <chrono>
#include <vector>
#include <utility>


namespace gregorian
{

	class annual_holiday
	{

	public:

		constexpr annual_holiday() noexcept = default;
		constexpr virtual ~annual_holiday() noexcept = default;

		constexpr annual_holiday(const annual_holiday&) = delete;
		constexpr annual_holiday(annual_holiday&&) noexcept = default;

		constexpr annual_holiday& operator=(const annual_holiday&) = delete;
		constexpr annual_holiday& operator=(annual_holiday&&) noexcept = default;

		// something like cyclical_holiday needs to move the underlying annual_holiday, so we allow moved
		// (which might or might not be good in general as these are meant to be used via pointer and hence not move)

	public:

		// the holiday of year y, which can fall in a neighbouring year (e.g. offset_holiday or weekday_on_or_after_holiday close to the year line,
		// such as the first Saturday on or after December 29) - we do not check for this
		[[nodiscard]] constexpr auto make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day;

	private:

		virtual constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day = 0;

	};



	using annual_holiday_storage = std::vector<const annual_holiday*>;
	// choice here is influenced by a desire to eventualy be able to apply annual_holiday rules at compile time (constexpr)


	// only the holidays of the years in p are made, and a holiday falling outside p is dropped (the schedule's period is p),
	// so a rule crossing the year line can miss a day at either end of p: the holiday of the year before or after p which falls inside p
	// (e.g. the day before New Year's Day over 2022 to 2023 gives December 31, 2022 only) - it is not filled in here,
	// as the year next to p might have known dates rather than these rules (e.g. a generated schedule after a known one),
	// so it is for whoever joins the schedules to handle (no calendar has such a rule at the moment)
	inline constexpr auto make_holiday_schedule(
		const util::years_period& p,
		const annual_holiday_storage& rules
	) noexcept -> schedule
	{
		auto hols = schedule::dates{};

        for (auto y = p.get_from(); y <= p.get_until(); ++y)
			for (const auto& rule : rules)
			{
				const auto d = rule->make_holiday(y);
				if (d.ok()) // skip rules that don't produce a holiday for this year
					hols.insert(hols.end(), d);
			}

		return schedule{
			util::days_period{
				p.get_from() / FirstDayOfJanuary,
				p.get_until() / LastDayOfDecember
			},
			std::move(hols)
		};
	}

	inline constexpr auto make_holiday_schedule(
		const std::chrono::year& y,
		const annual_holiday_storage& rules
	) noexcept -> schedule
	{
		return make_holiday_schedule(util::years_period{ y, y }, rules);
	}



	inline constexpr auto annual_holiday::make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return _make_holiday(y);
	}

}
