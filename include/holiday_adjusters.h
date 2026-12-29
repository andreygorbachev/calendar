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

#include "holiday_adjuster_interface.h"
#include "calendar.h"

#include <chrono>


namespace gregorian
{

	class following final : public holiday_adjuster
	{

	private:

		virtual constexpr auto _adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day final;
		virtual constexpr auto _adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days final;

	};


	inline constexpr auto Following = following{};



	class nearest final : public holiday_adjuster
	{

	private:

		virtual constexpr auto _adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day final;
		virtual constexpr auto _adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days final;

	};


	inline constexpr auto Nearest = nearest{};



	// a Sunday is adjusted to the following business day, any other day is not adjusted
	// (e.g. for calendars where a holiday on a Sunday moves to the Monday, but a holiday on a Saturday stays where it is,
	// as for the Federal Reserve Bank of New York, New York (State) and Canada Day)
	class sunday_following final : public holiday_adjuster
	{

	private:

		virtual constexpr auto _adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day final;
		virtual constexpr auto _adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days final;

	};


	inline constexpr auto SundayFollowing = sunday_following{};



	inline constexpr auto following::_adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day
	{
		auto result = ymd;
		while (!cal.is_business_day(result))
			result = std::chrono::sys_days{ result } + std::chrono::days{ 1 };

		return result;
	}

	inline constexpr auto following::_adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		auto result = sd;
		while (!cal.is_business_day(result))
			result += std::chrono::days{ 1 };

		return result;
	}



	inline constexpr auto nearest::_adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day
	{
		return _adjust(std::chrono::sys_days{ ymd }, cal);
	}

	inline constexpr auto nearest::_adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		if (cal.is_business_day(sd))
			return sd;

		// a day at a time in both directions, so we do not look further than we have to (it could be outside the calendar)
		for (auto n = std::chrono::days{ 1 }; ; ++n)
		{
			if (cal.is_business_day(sd + n)) // first, as the following day is preferred if both are as near
				return sd + n;
			if (cal.is_business_day(sd - n))
				return sd - n;
		}
	}



	inline constexpr auto sunday_following::_adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day
	{
		return std::chrono::weekday{ std::chrono::sys_days{ ymd } } == std::chrono::Sunday ? Following.adjust(ymd, cal) : ymd;
	}

	inline constexpr auto sunday_following::_adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		return std::chrono::weekday{ sd } == std::chrono::Sunday ? Following.adjust(sd, cal) : sd;
	}

}
