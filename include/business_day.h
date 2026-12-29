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
#include "business_days.h"

#include <cassert>
#include <chrono>
#include <compare>
#include <stdexcept>


namespace gregorian
{

	// a day which is always a business day in its calendar
	//
	// would it help with iteration over business days (within a period)? (or do we iterate over days and drop non business days,
	// as calendar::make_business_days_schedule does)
	class business_day final
	{

	public:

		// throws std::domain_error if the day is not a business day (see business_day_on_or_after and business_day_on_or_before);
		// the calendar throws std::domain_error if ymd is not .ok() and std::out_of_range if the day is outside the calendar
		//
		// the calendar is kept (only the pointer, as std::chrono::zoned_time does with its time zone), so it can not be null,
		// it has to outlive the business_day and it must not change (the ones from locate_calendar are like that)
		//
		// std::chrono::sys_days and std::chrono::year_month_day_last are meant to convert to year_month_day,
		// so there is no overload for sys_days (it would make year_month_day_last ambiguous)
		explicit constexpr business_day(
			const std::chrono::year_month_day& ymd,
			const calendar* const cal
		);

	public:

		// equality - the same day in equal calendars (they do not have to be the same object, e.g. one can be a copy of the other);
		// operator<=> is deleted, as days in different calendars have no natural order (convert to year_month_day to compare just the days)
		//
		// ToDo: think about comparing with year_month_day - at the moment it works through the implicit conversion, so only the days are compared
		// (so 2 business days in different calendars can both be equal to the same year_month_day, but not to each other)
		friend constexpr auto operator==(const business_day& bd1, const business_day& bd2) noexcept -> bool;
		friend constexpr auto operator<=>(const business_day& bd1, const business_day& bd2) noexcept -> std::strong_ordering = delete;

	public:

		// always moves to a business day in the same calendar;
		// throws std::out_of_range if that is outside the calendar (and the day stays as it was)
		constexpr auto operator++() -> business_day&;
		constexpr auto operator++(int) -> business_day;
		constexpr auto operator--() -> business_day&;
		constexpr auto operator--(int) -> business_day;

		constexpr auto operator+=(const business_days& bds) -> business_day&;
		constexpr auto operator-=(const business_days& bds) -> business_day&;

	public:

		// a business day is moved only by business days: a month (or a year) later might not be a business day, or not even .ok();
		// without these the operators of year_month_day would be used, through the implicit conversion, in some standard libraries
		// (libc++, but not libstdc++), and the result would be a year_month_day - convert to it explicitly if that is what is needed
		// (std::chrono::days do not need this, as year_month_day has no such operators)
		friend constexpr auto operator+(const business_day& bd, const std::chrono::months& d) -> business_day = delete;
		friend constexpr auto operator+(const std::chrono::months& d, const business_day& bd) -> business_day = delete;
		friend constexpr auto operator-(const business_day& bd, const std::chrono::months& d) -> business_day = delete;
		friend constexpr auto operator+(const business_day& bd, const std::chrono::years& d) -> business_day = delete;
		friend constexpr auto operator+(const std::chrono::years& d, const business_day& bd) -> business_day = delete;
		friend constexpr auto operator-(const business_day& bd, const std::chrono::years& d) -> business_day = delete;

	public:

		// only one of the conversions is implicit, otherwise a call to a function with overloads for both types would be ambiguous
		// (e.g. calendar::is_business_day)
		[[nodiscard]] constexpr operator std::chrono::year_month_day() const noexcept;
		[[nodiscard]] explicit constexpr operator std::chrono::sys_days() const noexcept;

	public:

		// a pointer, as in the constructor (and as std::chrono::zoned_time::get_time_zone), never null
		[[nodiscard]] constexpr auto get_calendar() const noexcept -> const calendar*;

	private:

		std::chrono::year_month_day _ymd;

		const calendar* _cal;

	};



	inline constexpr business_day::business_day(
		const std::chrono::year_month_day& ymd,
		const calendar* const cal
	) :	_ymd{ ymd },
		_cal{ cal }
	{
		assert(_cal);

		if (!_cal->is_business_day(_ymd))
			throw std::domain_error{ "Not a business day" };
	}


	[[nodiscard]] inline constexpr auto operator==(const business_day& bd1, const business_day& bd2) noexcept -> bool
	{
		return
			bd1._ymd == bd2._ymd &&
			(bd1._cal == bd2._cal || *bd1._cal == *bd2._cal); // the pointers first, as comparing calendars is slower
	}


	inline constexpr auto business_day::operator++() -> business_day&
	{
		return *this += business_days{ 1 };
	}

	inline constexpr auto business_day::operator++(int) -> business_day
	{
		const auto result = *this;
		++*this;
		return result;
	}

	inline constexpr auto business_day::operator--() -> business_day&
	{
		return *this -= business_days{ 1 };
	}

	inline constexpr auto business_day::operator--(int) -> business_day
	{
		const auto result = *this;
		--*this;
		return result;
	}


	inline constexpr auto business_day::operator+=(const business_days& bds) -> business_day&
	{
		auto sd = std::chrono::sys_days{ _ymd };

		const auto n = bds.count();
		for (auto i = business_days::rep{ 0 }; i < n; ++i)
			do
				sd += std::chrono::days{ 1 };
			while (!_cal->is_business_day(sd));
		for (auto i = business_days::rep{ 0 }; i > n; --i)
			do
				sd -= std::chrono::days{ 1 };
			while (!_cal->is_business_day(sd));

		_ymd = sd; // only now, so the day stays as it was if there is an exception
		return *this;
	}

	inline constexpr auto business_day::operator-=(const business_days& bds) -> business_day&
	{
		return *this += -bds;
	}


	[[nodiscard]] inline constexpr auto operator+(const business_day& bd, const business_days& bds) -> business_day
	{
		auto result = bd;
		result += bds;
		return result;
	}

	[[nodiscard]] inline constexpr auto operator+(const business_days& bds, const business_day& bd) -> business_day
	{
		return bd + bds;
	}

	[[nodiscard]] inline constexpr auto operator-(const business_day& bd, const business_days& bds) -> business_day
	{
		auto result = bd;
		result -= bds;
		return result;
	}


	inline constexpr business_day::operator std::chrono::year_month_day() const noexcept
	{
		return _ymd;
	}

	inline constexpr business_day::operator std::chrono::sys_days() const noexcept
	{
		return std::chrono::sys_days{ _ymd };
	}


	inline constexpr auto business_day::get_calendar() const noexcept -> const calendar*
	{
		return _cal;
	}



	// the day itself if it is a business day, otherwise the first one after (or the last one before) it;
	// throw the same exceptions as the constructor, std::out_of_range also if there is no such business day in the calendar

	[[nodiscard]] inline constexpr auto business_day_on_or_after(
		const std::chrono::year_month_day& ymd,
		const calendar* const cal
	) -> business_day
	{
		assert(cal);

		auto result = ymd;
		while (!cal->is_business_day(result))
			result = std::chrono::sys_days{ result } + std::chrono::days{ 1 };

		return business_day{ result, cal };
	}

	[[nodiscard]] inline constexpr auto business_day_on_or_before(
		const std::chrono::year_month_day& ymd,
		const calendar* const cal
	) -> business_day
	{
		assert(cal);

		auto result = ymd;
		while (!cal->is_business_day(result))
			result = std::chrono::sys_days{ result } - std::chrono::days{ 1 };

		return business_day{ result, cal };
	}

}
