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
#include <iota.h>
#include <time_series.h>
#include <sys_days_like.h>

#include "weekend.h"
#include "schedule.h"
#include "holiday_adjuster_interface.h"

#include <utility>
#include <chrono>
#include <compare>
#include <ranges>
#include <flat_set>
#include <format>
#include <stdexcept>
#include <type_traits>


namespace gregorian // should the namespace be called civil?
{

	class calendar // std::chrono::time_zone has a name, should we also have a name in calendar? (if we provide the database I would say yes)
	{

	public:

		explicit constexpr calendar(weekend we, schedule hols);

	public:

		// equality - calendars are equal if they have the same weekend and the same schedule (so they are substitutable for each other,
		// including get_weekend() and get_schedule()), as for std::strong_ordering::equal
		// (friend declarations have no attributes, as the standard allows them only on a friend declaration which is a definition;
		// [[nodiscard]] is on the definitions below the class instead; operator<=> is deleted, as calendars have no natural order)
		friend constexpr auto operator==(const calendar& cal1, const calendar& cal2) noexcept -> bool;
		friend constexpr auto operator<=>(const calendar& cal1, const calendar& cal2) noexcept -> std::strong_ordering = delete;

		// equivalence - calendars are equivalent if they have the same business days (and non-business days) over the same period,
		// even if their weekends or schedules are different (e.g. a holiday on a weekend), as for std::weak_ordering::equivalent;
		// equal calendars are always equivalent, but not the other way around
		friend constexpr auto equivalent(const calendar& cal1, const calendar& cal2) noexcept -> bool;

	public:

		// is_non_business_day and is_business_day throw std::domain_error if ymd is not .ok(),
		// and std::out_of_range if the day is outside the calendar

		[[nodiscard]] constexpr auto is_non_business_day(const std::chrono::year_month_day& ymd) const -> bool;

		template<util::sys_days_like T>
		[[nodiscard]] constexpr auto is_non_business_day(const T& sd) const -> bool;

	public:

		[[nodiscard]] constexpr auto is_business_day(const std::chrono::year_month_day& ymd) const -> bool;

		template<util::sys_days_like T>
		[[nodiscard]] constexpr auto is_business_day(const T& sd) const -> bool;

		[[nodiscard]] constexpr auto count_business_days(const util::days_period& p) const -> std::size_t;

		[[nodiscard]] constexpr auto count_business_days(const util::period<std::chrono::sys_days>& p) const -> std::size_t;

		// should below be standalone functions instead of member functions?

		// is returning schedule the right thing to do?
		[[nodiscard]] constexpr auto make_business_days_schedule(util::days_period p) const -> schedule;

		[[nodiscard]] constexpr auto make_business_days_schedule(const util::period<std::chrono::sys_days>& p) const -> schedule;

	public:

		// a schedule may have holidays on weekend days (e.g. Christmas Day on a Saturday), and when a law says what happens to such a holiday there are 2 cases:
		// - the holiday is moved: the weekend day stops being a holiday and the substitute day is the holiday instead (e.g. federal holidays in the USA, Australia Day) - substitute
		// - a day is added: the weekend day remains a holiday and the substitute day is a holiday as well (e.g. New Year's Day in New South Wales, substitute holidays in Japan) - add_substitutes
		// both give the same business days (the weekend day is not a business day either way), so the calendars are equivalent, but their schedules differ, so they are not ==
		// (in both, each holiday on a non business day gets its substitute day from the adjuster, in date order, so a substitute day already taken is skipped)
		// ToDo: decide before version 1 whether to keep both or merge them into one: it depends on whether we care about holidays on weekend days
		// (only the schedules differ, e.g. whether a Sunday holiday is listed - which matters for showing holidays, not for business days)
		constexpr void substitute(const holiday_adjuster& a);
		constexpr void add_substitutes(const holiday_adjuster& a);

	public:

		[[nodiscard]] constexpr auto get_weekend() const noexcept -> const weekend&;
		[[nodiscard]] constexpr auto get_schedule() const noexcept -> const schedule&;

	private:

		constexpr auto _is_non_business_day(const std::chrono::year_month_day& ymd) const noexcept -> bool;

	private:

		weekend _we;
		schedule _hols;

	private:

		struct _cache
		{
			explicit constexpr _cache(const calendar& cal);

			constexpr void substitute(
				const std::chrono::year_month_day& out,
				const std::chrono::year_month_day& in,
				const weekend& we
			);

			util::time_series<bool> non_business_days;
			// calendars follow a 28 year cycle (apart of Easter, which has its own, much longer cycle)
			// so maybe this could be done better (only cache a single cycle)
		};

		_cache _cch; // if we decide to cache on demand, then [[nodiscard]] might not be the right thing to do in this class

	};



	[[nodiscard]] inline constexpr auto operator==(const calendar& cal1, const calendar& cal2) noexcept -> bool
	{
		return cal1._we == cal2._we && cal1._hols == cal2._hols;
		// _cch is derived from _we and _hols (and substitute keeps them consistent), so it does not need to be compared
	}

	[[nodiscard]] inline constexpr auto equivalent(const calendar& cal1, const calendar& cal2) noexcept -> bool
	{
		return cal1._cch.non_business_days == cal2._cch.non_business_days;
	}


	[[nodiscard]] inline constexpr auto operator|(const calendar& cal1, const calendar& cal2) -> calendar
	{
		const auto p = cal1.get_schedule().get_period() & cal2.get_schedule().get_period();
		const auto s = cal1.get_schedule() | cal2.get_schedule();

		return calendar{
			cal1.get_weekend() | cal2.get_weekend(),
			schedule{ p, s.get_dates() }
		};
	}

	[[nodiscard]] inline constexpr auto operator&(const calendar& cal1, const calendar& cal2) -> calendar
	{
		// a business day in cal1 & cal2 is a business day in either of them, so a day is not one only when it is not one in both:
		// a weekend day of both, a holiday of both, or a holiday of one on a weekend day of the other
		// (only the first two are found by & of the weekends and of the schedules, which matters when the weekends differ)
		auto s = cal1.get_schedule() & cal2.get_schedule();

		const auto p = s.get_period();
		const auto add_holidays_on_weekend = [&s, &p](const schedule& hols, const weekend& we)
		{
			for (const auto& d : hols.get_dates())
				if (p.contains(d) && we.is_weekend(d))
					s += d;
		};
		add_holidays_on_weekend(cal1.get_schedule(), cal2.get_weekend());
		add_holidays_on_weekend(cal2.get_schedule(), cal1.get_weekend());

		return calendar{
			cal1.get_weekend() & cal2.get_weekend(),
			std::move(s)
		};
	}


	inline constexpr calendar::calendar(
		weekend we,
		schedule hols
	) :	_we{ std::move(we) },
		_hols{ std::move(hols) },
		_cch{ *this }
	{
	}


	inline constexpr auto calendar::_is_non_business_day(const std::chrono::year_month_day& ymd) const noexcept -> bool
	{
		return _we.is_weekend(ymd) || _hols.contains(ymd);
	}


	// substitute and add_substitutes rely on going through the holidays in date order: a substitute day is taken in turn, so a later holiday skips it
	// (e.g. Christmas Day on a Saturday and Boxing Day on a Sunday become Monday and Tuesday, not both Monday);
	// they get that order from schedule::dates being a std::flat_set sorted by the default (ascending) order, so this checks it still is one
	// (if it ever changes, substitute needs to sort the holidays itself)
	static_assert(
		std::is_same_v<schedule::dates, std::flat_set<schedule::dates::key_type>>,
		"calendar::substitute needs schedule::dates in ascending date order"
	);

	inline constexpr void calendar::substitute(const holiday_adjuster& a)
	{
		auto sub_cal = *this;

		for (const auto& holiday : _hols.get_dates())
		{
			sub_cal._hols -= holiday;
			if (sub_cal._is_non_business_day(holiday))
			{
				const auto substitute_day = a.adjust(holiday, sub_cal);
				sub_cal._hols += substitute_day;
				sub_cal._cch.substitute(holiday, substitute_day, _we);
			}
			else
			{
				sub_cal._hols += holiday;
			}
		}

		*this = std::move(sub_cal);
	}

	inline constexpr void calendar::add_substitutes(const holiday_adjuster& a)
	{
		const auto original = _hols;

		substitute(a);

		*this = calendar{ _we, _hols | original }; // the holidays on non business days stay as well
	}


	inline constexpr auto calendar::is_non_business_day(const std::chrono::year_month_day& ymd) const -> bool
	{
		if (!ymd.ok())
			throw std::domain_error{ std::format("{}", ymd) }; // e.g. "2023-02-30 is not a valid date"

		return _cch.non_business_days[ymd];
	}

	template<util::sys_days_like T>
	constexpr auto calendar::is_non_business_day(const T& sd) const -> bool
	{
		return _cch.non_business_days[sd];
	}

	inline constexpr auto calendar::is_business_day(const std::chrono::year_month_day& ymd) const -> bool
	{
		return !is_non_business_day(ymd);
	}

	template<util::sys_days_like T>
	constexpr auto calendar::is_business_day(const T& sd) const -> bool
	{
		return !is_non_business_day(sd);
	}

	// alternative implementation would be to cache the number of business days per month (and possibly per year)
	// like described in the following article:
	// https://www.clarusft.com/implementing-bus252-daycount-convention/
	// or to cache the substituted holidays in an ordered vector, so we know how many holidays are between
	// from and until, which we'll need to further adjust by the number of weekends between the same 2 dates
	inline constexpr auto calendar::count_business_days(const util::days_period& period) const -> std::size_t
	{
		const auto non_business_days = _cch.non_business_days.count(period);
		const auto calendar_days =
			std::chrono::sys_days{ period.get_until() } - std::chrono::sys_days{ period.get_from() };

		using namespace std::chrono;
		return calendar_days.count() - non_business_days + 1uz;
	}

	inline constexpr auto calendar::count_business_days(const util::period<std::chrono::sys_days>& p) const -> std::size_t
	{
		const auto non_business_days = _cch.non_business_days.count(p);
		const auto calendar_days = p.get_until() - p.get_from();

		using namespace std::chrono;
		return calendar_days.count() - non_business_days + 1uz;
	}

	inline constexpr auto calendar::make_business_days_schedule(util::days_period p) const -> schedule
	{
		const auto is_bd = [this](const std::chrono::year_month_day& ymd)
		{
			return is_business_day(ymd);
		};

		auto s =
			util::iota(p) |
			std::views::filter(is_bd) |
			std::ranges::to<schedule::dates>();

		return schedule{ std::move(p), std::move(s)	};
	}

	inline constexpr auto calendar::make_business_days_schedule(const util::period<std::chrono::sys_days>& p) const -> schedule
	{
		// or implement directly?
		return make_business_days_schedule(
			util::days_period{ p.get_from(), p.get_until() }
		);
	}


	inline constexpr auto calendar::get_weekend() const noexcept -> const weekend&
	{
		return _we;
	}

	inline constexpr auto calendar::get_schedule() const noexcept -> const schedule&
	{
		return _hols;
	}


	inline constexpr calendar::_cache::_cache(const calendar& cal)
		: non_business_days{ cal.get_schedule().get_period() }
	{
		const auto [f, u] = cal.get_schedule().get_period().from_until();
		for (
			auto d = f;
			d <= u;
			d = std::chrono::sys_days{ d } + std::chrono::days{ 1 }
		)
			non_business_days[d] = cal._is_non_business_day(d);

		// this could be done in one pass instead: the weekend of each day first, then non_business_days[h] = true for each holiday h of the schedule,
		// without a lookup in the schedule for every day (measured as about 30% faster to make all of static data in Release, 40% in Debug) - kept simple for now
	}


	inline constexpr void calendar::_cache::substitute(
		const std::chrono::year_month_day& out,
		const std::chrono::year_month_day& in,
		const weekend& we
	)
	{
		non_business_days[out] = we.is_weekend(out); // we allow a holiday on a weekend
		non_business_days[in] = true;
	}

}
