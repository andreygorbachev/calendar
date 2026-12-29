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

#include <chrono>
#include <stdexcept>


namespace gregorian
{

	class calendar;


	class holiday_adjuster
	{

	public:

		constexpr holiday_adjuster() noexcept = default;
		constexpr virtual ~holiday_adjuster() noexcept = default;

		constexpr holiday_adjuster(const holiday_adjuster&) = delete;
		constexpr holiday_adjuster(holiday_adjuster&&) noexcept = delete;

		constexpr holiday_adjuster& operator=(const holiday_adjuster&) = delete;
		constexpr holiday_adjuster& operator=(holiday_adjuster&&) noexcept = delete;

	public:

		// throws std::domain_error if ymd is not .ok()
		[[nodiscard]] constexpr auto adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day;
		[[nodiscard]] constexpr auto adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days;

	private:

		// current convention is to throw an exception if the adjustment takes us outside the calendar's bounds
		// (this might not be a good idea as USA uses Nearest convention and has 1st January as a holiday)

		virtual constexpr auto _adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day = 0;

		// if more efficient, derived classes should also override this method, but it is not mandatory
		virtual constexpr auto _adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days;

	};



	inline constexpr auto holiday_adjuster::adjust(const std::chrono::year_month_day& ymd, const calendar& cal) const -> std::chrono::year_month_day
	{
		if (!ymd.ok())
			throw std::domain_error{ "Not a valid date" };

		return _adjust(ymd, cal);
	}

	inline constexpr auto holiday_adjuster::adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		return _adjust(sd, cal);
	}


	inline constexpr auto holiday_adjuster::_adjust(const std::chrono::sys_days& sd, const calendar& cal) const -> std::chrono::sys_days
	{
		return std::chrono::sys_days{ _adjust(std::chrono::year_month_day{ sd }, cal) };
	}

}
