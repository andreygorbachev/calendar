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

#include "weekend.h"
#include "schedule.h"
#include "business_day_adjuster_interface.h"

#include <utility>
#include <chrono>
#include <compare>
#include <ranges>


namespace gregorian // should the namespace be called civil?
{

	class calendar // std::chrono::time_zone has a name, should we also have a name in calendar? (if we provide the database I would say yes)
	{

	public:

		explicit calendar(weekend we, schedule hols);

	public:

		// equality - calendars are equal if they have the same weekend and the same schedule (so they are substitutable for each other,
		// including get_weekend() and get_schedule()), as for std::strong_ordering::equal
#ifdef _MSC_BUILD 
		[[nodiscard]] friend auto operator==(const calendar& cal1, const calendar& cal2) noexcept -> bool;
		[[nodiscard]] friend auto operator<=>(const calendar& cal1, const calendar& cal2) noexcept -> std::strong_ordering = delete;
#else
		friend auto operator==(const calendar& cal1, const calendar& cal2) noexcept -> bool;
		friend auto operator<=>(const calendar& cal1, const calendar& cal2) noexcept -> std::strong_ordering = delete;
#endif

		// equivalence - calendars are equivalent if they have the same business days (and non-business days) over the same period,
		// even if their weekends or schedules are different (e.g. a holiday on a weekend), as for std::weak_ordering::equivalent;
		// equal calendars are always equivalent, but not the other way around
#ifdef _MSC_BUILD 
		[[nodiscard]] friend auto equivalent(const calendar& cal1, const calendar& cal2) noexcept -> bool;
#else
		friend auto equivalent(const calendar& cal1, const calendar& cal2) noexcept -> bool;
#endif

	public:

		[[nodiscard]] auto is_non_business_day(const std::chrono::year_month_day& ymd) const -> bool;

		[[nodiscard]] auto is_non_business_day(const std::chrono::sys_days& sd) const -> bool;

	public:

		[[nodiscard]] auto is_business_day(const std::chrono::year_month_day& ymd) const -> bool;

		[[nodiscard]] auto is_business_day(const std::chrono::sys_days& sd) const -> bool;

		[[nodiscard]] auto count_business_days(const util::days_period& p) const -> std::size_t;

		[[nodiscard]] auto count_business_days(const util::period<std::chrono::sys_days>& p) const -> std::size_t;

		// should below be standalone functions instead of member functions?

		// is returning schedule the right thing to do?
		[[nodiscard]] auto make_business_days_schedule(util::days_period p) const -> schedule;

		[[nodiscard]] auto make_business_days_schedule(const util::period<std::chrono::sys_days>& p) const -> schedule;

		// or should we have a class business_day (which would take a calendar in a constructor)
		// .ok() would check if that is or not a good business day
		// operator+=(days) would be a natural way to represent shift_business_days
		// should be able to naturally convert to year_month_day and sys_days
		// would it help with itaration over business days (within a period)? (or do iterate over days and drop non business days)

	public:

		void substitute(const business_day_adjuster& a);

	public:

		[[nodiscard]] auto get_weekend() const noexcept -> const weekend&;
		[[nodiscard]] auto get_schedule() const noexcept -> const schedule&;

	private:

		auto _is_non_business_day(const std::chrono::year_month_day& ymd) const noexcept -> bool;

	private:

		weekend _we;
		schedule _hols;

	private:

		struct _cache
		{
			explicit _cache(const calendar& cal);

			void substitute(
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



#ifdef _MSC_BUILD 
	[[nodiscard]] inline auto operator==(const calendar& cal1, const calendar& cal2) noexcept -> bool
#else
	inline auto operator==(const calendar& cal1, const calendar& cal2) noexcept -> bool
#endif
	{
		return cal1._we == cal2._we && cal1._hols == cal2._hols;
		// _cch is derived from _we and _hols (and substitute keeps them consistent), so it does not need to be compared
	}

#ifdef _MSC_BUILD 
	[[nodiscard]] inline auto equivalent(const calendar& cal1, const calendar& cal2) noexcept -> bool
#else
	inline auto equivalent(const calendar& cal1, const calendar& cal2) noexcept -> bool
#endif
	{
		return cal1._cch.non_business_days == cal2._cch.non_business_days;
	}


	[[nodiscard]] inline auto operator|(const calendar& cal1, const calendar& cal2) -> calendar
	{
		const auto p = cal1.get_schedule().get_period() & cal2.get_schedule().get_period();
		const auto s = cal1.get_schedule() | cal2.get_schedule();

		return calendar{
			cal1.get_weekend() | cal2.get_weekend(),
			schedule{ p, s.get_dates() }
		};
	}

	[[nodiscard]] inline auto operator&(const calendar& cal1, const calendar& cal2) -> calendar
	{
		return calendar{
			cal1.get_weekend() & cal2.get_weekend(),
			cal1.get_schedule() & cal2.get_schedule()
		};
	}


	inline calendar::calendar(
		weekend we,
		schedule hols
	) :	_we{ std::move(we) },
		_hols{ std::move(hols) },
		_cch{ *this }
	{
	}


	inline auto calendar::_is_non_business_day(const std::chrono::year_month_day& ymd) const noexcept -> bool
	{
		return _we.is_weekend(ymd) || _hols.contains(ymd);
	}


	inline void calendar::substitute(const business_day_adjuster& a)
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


	inline auto calendar::is_non_business_day(const std::chrono::year_month_day& ymd) const -> bool
	{
		return _cch.non_business_days[ymd];
	}

	inline auto calendar::is_non_business_day(const std::chrono::sys_days& sd) const -> bool
	{
		return _cch.non_business_days[sd];
	}

	inline auto calendar::is_business_day(const std::chrono::year_month_day& ymd) const -> bool
	{
		return !is_non_business_day(ymd);
	}

	inline auto calendar::is_business_day(const std::chrono::sys_days& sd) const -> bool
	{
		return !is_non_business_day(sd);
	}

	// alternative implementation would be to cache the number of business days per month (and possibly per year)
	// like described in the following article:
	// https://www.clarusft.com/implementing-bus252-daycount-convention/
	// or to cache the substituted holidays in an ordered vector, so we know how many holidays are between
	// from and until, which we'll need to further adjust by the number of weekends between the same 2 dates
	inline auto calendar::count_business_days(const util::days_period& period) const -> std::size_t
	{
		const auto non_business_days = _cch.non_business_days.count(period);
		const auto calendar_days =
			std::chrono::sys_days{ period.get_until() } - std::chrono::sys_days{ period.get_from() };

		using namespace std::chrono;
		return calendar_days.count() - non_business_days + 1uz;
	}

	inline auto calendar::count_business_days(const util::period<std::chrono::sys_days>& p) const -> std::size_t
	{
		const auto non_business_days = _cch.non_business_days.count(p);
		const auto calendar_days = p.get_until() - p.get_from();

		using namespace std::chrono;
		return calendar_days.count() - non_business_days + 1uz;
	}

	inline auto calendar::make_business_days_schedule(util::days_period p) const -> schedule
	{
		const auto is_bd = [this](const std::chrono::year_month_day& ymd)
		{
			return is_business_day(ymd);
		};

#ifdef _MSC_BUILD
		auto s =
			util::iota(p) |
			std::views::filter(is_bd) |
			std::ranges::to<schedule::dates>();
#else
		auto _s =
			util::iota(p) |
			std::views::filter(is_bd);

		auto s = schedule::dates{};
		for (const auto& bd : _s)
			s.insert(s.end(), bd);
#endif

		return schedule{ std::move(p), std::move(s)	};
	}

	inline auto calendar::make_business_days_schedule(const util::period<std::chrono::sys_days>& p) const -> schedule
	{
		// or implement directly?
		return make_business_days_schedule(
			util::days_period{ p.get_from(), p.get_until() }
		);
	}


	inline auto calendar::get_weekend() const noexcept -> const weekend&
	{
		return _we;
	}

	inline auto calendar::get_schedule() const noexcept -> const schedule&
	{
		return _hols;
	}


	inline calendar::_cache::_cache(const calendar& cal)
		: non_business_days{ cal.get_schedule().get_period() }
	{
		const auto [f, u] = cal.get_schedule().get_period().from_until();
		for (
			auto d = f;
			d <= u;
			d = std::chrono::sys_days{ d } + std::chrono::days{ 1 }
		)
			non_business_days[d] = cal._is_non_business_day(d);
	}


	inline void calendar::_cache::substitute(
		const std::chrono::year_month_day& out,
		const std::chrono::year_month_day& in,
		const weekend& we
	)
	{
		non_business_days[out] = we.is_weekend(out); // we allow a holiday on a weekend
		non_business_days[in] = true;
	}

}
