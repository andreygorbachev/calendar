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
#include <sys_days_like.h>
#include <intersect_flat_sets.h>

#include <chrono>
#include <utility>
#include <flat_set>
#include <algorithm>
#include <compare>
#include <format>
#include <stdexcept>

#define SCHEDULE_YEAR_MONTH_DAY_BASED
//#undef SCHEDULE_YEAR_MONTH_DAY_BASED



namespace gregorian
{

	constexpr auto FirstDayOfJanuary = std::chrono::January / std::chrono::day{ 1u };
	constexpr auto LastDayOfDecember = std::chrono::December / std::chrono::day{ 31u };



	class schedule
	{

	public:

#ifdef SCHEDULE_YEAR_MONTH_DAY_BASED
		using dates = std::flat_set<std::chrono::year_month_day>;
#else
		using dates = std::flat_set<std::chrono::sys_days>;
#endif

	public:

		// throw std::domain_error if any of the dates is not .ok(), also if it would be outside the period
		explicit constexpr schedule(
			util::days_period p,
			dates ds
		);

		// also throws std::domain_error if there are no dates, as the period is made from them
		explicit constexpr schedule(
			dates ds
		);

	public:

		friend constexpr auto operator+(schedule s1, schedule s2) -> schedule; // is it still the right interface? (also for | and &)
			
		constexpr auto operator+=(schedule s) -> schedule&;

		constexpr auto operator+=(const std::chrono::year_month_day& ymd) -> schedule&; // throws std::domain_error if ymd is not .ok()

		template<util::sys_days_like T>
		constexpr auto operator+=(const T& sd) -> schedule&;

		constexpr auto operator-=(const std::chrono::year_month_day& ymd) noexcept -> schedule&;

		template<util::sys_days_like T>
		constexpr auto operator-=(const T& sd) noexcept -> schedule&;

		[[nodiscard]] friend constexpr auto operator==(const schedule& s1, const schedule& s2) noexcept -> bool = default;
		[[nodiscard]] friend constexpr auto operator<=>(const schedule& s1, const schedule& s2) noexcept -> std::strong_ordering = delete;

		friend constexpr auto operator|(schedule s1, schedule s2) -> schedule;
		friend constexpr auto operator&(schedule s1, schedule s2) -> schedule;

	public:

		[[nodiscard]] constexpr auto contains(const std::chrono::year_month_day& ymd) const noexcept -> bool;

		template<util::sys_days_like T>
		[[nodiscard]] constexpr auto contains(const T& sd) const noexcept -> bool;

	public:

		[[nodiscard]] constexpr auto get_period() const noexcept -> const util::days_period&;

		[[nodiscard]] constexpr auto get_dates() const noexcept -> const dates&;

	private:

		constexpr void _check() const;
		constexpr void _trim();

	private:

		util::days_period _period;

		dates _dates;

	};



	[[nodiscard]] inline constexpr auto operator|(schedule s1, schedule s2) -> schedule
	{
		auto& ds = s1._dates;
		ds.insert_range(s2._dates); // there might be a faster way to do this

		return schedule{
			s1.get_period() | s2.get_period(),
			std::move(ds)
		};
	}

	[[nodiscard]] inline constexpr auto operator&(schedule s1, schedule s2) -> schedule
	{
		auto ds = util::intersect_flat_sets(s1._dates, s2._dates);

		return schedule{
			s1.get_period() & s2.get_period(),
			std::move(ds)
		};
	}

	[[nodiscard]] inline constexpr auto operator~(const schedule& s) -> schedule
	{
		auto p = s.get_period();
		auto ds = schedule::dates{};

		for (
			auto d = p.get_from();
			d <= p.get_until();
			d = std::chrono::sys_days{ d } + std::chrono::days{ 1 }
		)
			if (!s.contains(d))
				ds.insert(ds.end(), d);

		return schedule{
			std::move(p),
			std::move(ds)
		};
	}


	[[nodiscard]] inline constexpr auto operator+(schedule s1, schedule s2) -> schedule
	{
		auto& ds = s1._dates;
		ds.insert_range(s2._dates); // there might be a faster way to do this

		return schedule{
			s1.get_period() + s2.get_period(),
			std::move(ds)
		};
	}


	inline constexpr auto _make_from(const schedule::dates& dates) noexcept -> std::chrono::year_month_day
	{
		const auto d = *dates.cbegin();

#ifdef SCHEDULE_YEAR_MONTH_DAY_BASED
		return d.year() / FirstDayOfJanuary;
#else
		return std::chrono::year_month_day{ d }.year() / FirstDayOfJanuary;
#endif
	}

	inline constexpr auto _make_until(const schedule::dates& dates) noexcept -> std::chrono::year_month_day
	{
		const auto d = *dates.crbegin();

#ifdef SCHEDULE_YEAR_MONTH_DAY_BASED
		return d.year() / LastDayOfDecember;
#else
		return std::chrono::year_month_day{ d }.year() / LastDayOfDecember;
#endif
	}

	inline constexpr auto _make_period(const schedule::dates& ds) -> util::days_period
	{
		if (ds.empty())
			throw std::domain_error{ "No dates to make a period from" };

		return util::days_period{ _make_from(ds), _make_until(ds) };
	}


	inline constexpr schedule::schedule(
		util::days_period p,
		dates ds
	) : _period{ std::move(p) },
		_dates{ std::move(ds) }
	{
		_check();
		_trim();
	}

	inline constexpr schedule::schedule(
		dates ds
	) : _period{ _make_period(ds) },
		_dates{ std::move(ds) }
	{
		_check();
		_trim();
	}


	inline constexpr void schedule::_check() const
	{
#ifdef SCHEDULE_YEAR_MONTH_DAY_BASED
		for (const auto& ymd : _dates)
			if (!ymd.ok())
				throw std::domain_error{ std::format("{}", ymd) };
#endif
		// (a sys_days is always a real day, so there is nothing to check)
	}

	inline constexpr void schedule::_trim()
	{
		// get rid of the dates which are outside [from, until]
		_dates.erase(_dates.begin(), std::lower_bound(_dates.cbegin(), _dates.cend(), _period.get_from()));
		_dates.erase(std::upper_bound(_dates.cbegin(), _dates.cend(), _period.get_until()), _dates.end());
	}


	inline constexpr auto schedule::operator+=(schedule s) -> schedule&
	{
		*this = *this + std::move(s);

		return *this;
	}

	inline constexpr auto schedule::operator+=(const std::chrono::year_month_day& ymd) -> schedule&
	{
		if (!ymd.ok())
			throw std::domain_error{ std::format("{}", ymd) };

		if(_period.contains(ymd))
			_dates.insert(ymd);

		return *this;
	}

	template<util::sys_days_like T>
	constexpr auto schedule::operator+=(const T& sd) -> schedule&
	{
		const auto d = std::chrono::sys_days{ sd };

		if (_period.contains(std::chrono::year_month_day{ d }))
			_dates.insert(d);

		return *this;
	}

	inline constexpr auto schedule::operator-=(const std::chrono::year_month_day& ymd) noexcept -> schedule&
	{
		_dates.erase(ymd);

		return *this;
	}

	template<util::sys_days_like T>
	constexpr auto schedule::operator-=(const T& sd) noexcept -> schedule&
	{
		_dates.erase(std::chrono::sys_days{ sd });

		return *this;
	}


	inline constexpr auto schedule::contains(const std::chrono::year_month_day& ymd) const noexcept -> bool
	{
		return _dates.contains(ymd);
	}

	template<util::sys_days_like T>
	constexpr auto schedule::contains(const T& sd) const noexcept -> bool
	{
		return _dates.contains(std::chrono::sys_days{ sd });
	}

	inline constexpr auto schedule::get_period() const noexcept -> const util::days_period&
	{
		return _period;
	}

	inline constexpr auto schedule::get_dates() const noexcept -> const dates&
	{
		return _dates;
	}

}
