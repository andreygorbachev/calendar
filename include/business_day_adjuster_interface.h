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

#include "schedule.h"

#include <chrono>
#include <stdexcept>


namespace gregorian
{

	class calendar;


	class business_day_adjuster
	{

	public:

		constexpr business_day_adjuster() noexcept = default;
		constexpr virtual ~business_day_adjuster() noexcept = default;

		constexpr business_day_adjuster(const business_day_adjuster&) = delete;
		constexpr business_day_adjuster(business_day_adjuster&&) noexcept = delete;

		constexpr business_day_adjuster& operator=(const business_day_adjuster&) = delete;
		constexpr business_day_adjuster& operator=(business_day_adjuster&&) noexcept = delete;

	public:

		// throws std::domain_error if ymd is not .ok() (see calendar.h), the same for all the adjusters,
		// as some of them do not ask the calendar about every day (e.g. NoAdjustment)
		[[nodiscard]] constexpr auto adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day;
		[[nodiscard]] constexpr auto adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days;

	private:

		// current convention is to throw an exception if the adjustment takes us outside the calendar's bounds
		// (this might not be a good idea as USA uses Nearest convention and has 1st January as a holiday)

		virtual constexpr auto _adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day = 0;

		// if more efficient, derived classes should also override this method, but it is not mandatory
		virtual constexpr auto _adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days;

	};



	inline constexpr auto business_day_adjuster::adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day
	{
		if (!ymd.ok())
			throw std::domain_error{ "Not a valid date" };

		return _adjust(ymd, cal);
	}

	inline constexpr auto business_day_adjuster::adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		return _adjust(sd, cal);
	}


	inline constexpr auto business_day_adjuster::_adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		return std::chrono::sys_days{ _adjust(std::chrono::year_month_day{ sd }, cal) };
	}



	// moves each of the dates which is not a business day in the calendar with the adjuster, the other dates stay
	// (unlike calendar::substitute, the dates are not the holidays of the calendar, e.g. the Employment Situation release dates and the federal holidays;
	// dates which are moved to the same day, or to another date in dates, become one)
	[[nodiscard]] inline constexpr auto adjust(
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
