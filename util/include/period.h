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
#include <format>
#include <string>
#include <utility>
#include <algorithm>
#include <stdexcept>
#include <compare>
#include <concepts>
#include <type_traits>


namespace gregorian
{

	namespace util
	{

		// a point in time of a period, e.g. std::chrono::year_month_day, std::chrono::year_month, std::chrono::year or std::chrono::sys_days
		// (these are small, so we copy them rather than refer to them)
		// ToDo: this is different from the rest of the library, which mostly returns (and takes) objects by const reference,
		// even small ones (e.g. schedule::get_period(), calendar::get_weekend(), weekend::get_we(), and many parameters of std::chrono types) -
		// consider which convention to follow consistently
		template<typename T>
		concept period_point = std::regular<T> && std::totally_ordered<T> && std::is_trivially_copyable_v<T>;


		// it seems that std::chrono assumes that the period is closed, i.e. [from, until]
		// (which is somewhat different from C++, which uses half-open intervals [from, until))
		// here we follow the same convention of a closed period
		template<period_point T> class period final
		{

		public:

			constexpr period() noexcept = default;

			// throw std::domain_error if from or until is not .ok() (if T has it), and std::out_of_range if from is after until
			explicit constexpr period(T from, T until);
			explicit constexpr period(std::pair<T, T> from_until);

		public:

			[[nodiscard]] friend constexpr auto operator==(const period& p1, const period& p2) noexcept -> bool = default;
			[[nodiscard]] friend constexpr auto operator<=>(const period& p1, const period& p2) noexcept -> std::strong_ordering = delete;

		public:

			// from and until are returned by value (they are small, see period_point),
			// so that they can not outlive a temporary period
			// (e.g. const auto& d = ts.get_period().get_until(); where time_series::get_period() returns by value)
			[[nodiscard]] constexpr auto get_from() const noexcept -> T;
			[[nodiscard]] constexpr auto get_until() const noexcept -> T;

		public:

			[[nodiscard]] constexpr auto from_until() const -> std::pair<T, T>;

			[[nodiscard]] constexpr auto contains(const T& x) const noexcept -> bool;
			[[nodiscard]] constexpr auto contains(const period& p) const noexcept -> bool;

		private:

			T _from;
			T _until;

		};


		using days_period = period<std::chrono::year_month_day>;
		using months_period = period<std::chrono::year_month>;
		using years_period = period<std::chrono::year>;
		// maybe period<std::chrono::sys_days> should not be used directly, but only through days_period?


		[[nodiscard]] constexpr auto operator+(const days_period& p1, const days_period& p2) -> days_period;
		[[nodiscard]] constexpr auto operator+(const months_period& p1, const months_period& p2) -> months_period;
		[[nodiscard]] constexpr auto operator+(const years_period& p1, const years_period& p2) -> years_period;

		[[nodiscard]] constexpr auto operator&(const days_period& p1, const days_period& p2) -> days_period;
		[[nodiscard]] constexpr auto operator|(const days_period& p1, const days_period& p2) -> days_period;


		// for the messages of the exceptions: a point or a period as text, if T can be formatted (e.g. "2023-05-01", "2023-05-01 to 2023-05-31")
		template<period_point T>
		auto _to_string(const T& x) -> std::string
		{
			if constexpr (std::formattable<T, char>)
				return std::format("{}", x); // a date which is not .ok() comes out as e.g. "2023-02-30 is not a valid date"
			else
				return "?";
		}

		template<period_point T>
		auto _to_string(const period<T>& p) -> std::string
		{
			return _to_string(p.get_from()) + " to " + _to_string(p.get_until());
		}


		template<period_point T>
		constexpr period<T>::period(T from, T until) :
			_from{ std::move(from) },
			_until{ std::move(until) }
		{
			if constexpr (requires { _from.ok(); })
			{
				if (!_from.ok())
					throw std::domain_error{ _to_string(_from) };
				if (!_until.ok())
					throw std::domain_error{ _to_string(_until) };
			}

			if (_from > _until)
				throw std::out_of_range{ _to_string(_from) + " is after " + _to_string(_until) };
		}

		template<period_point T>
		constexpr period<T>::period(std::pair<T, T> from_until) :
			period<T>(std::move(from_until.first), std::move(from_until.second))
		{
		}


		template<period_point T>
		constexpr auto period<T>::get_from() const noexcept -> T
		{
			return _from;
		}

		template<period_point T>
		constexpr auto period<T>::get_until() const noexcept -> T
		{
			return _until;
		}


		template<period_point T>
		constexpr auto period<T>::from_until() const -> std::pair<T, T>
		{
			return{ _from, _until };
		}

		template<period_point T>
		constexpr auto period<T>::contains(const T& x) const noexcept -> bool
		{
			return _from <= x && x <= _until;
		}

		template<period_point T>
		constexpr auto period<T>::contains(const period& p) const noexcept -> bool
		{
			return _from <= p._from && p._until <= _until;
		}


		// the operators are declared straight after the class, but defined only here, after the member functions which they use:
		// when they were defined before them, Clang could not evaluate them at compile time
		// (period is a template, and get_from and get_until were not instantiated by then)
		constexpr auto operator+(const days_period& p1, const days_period& p2) -> days_period
		{
			if (std::chrono::sys_days{ p2.get_from() } - std::chrono::sys_days{ p1.get_until() } != std::chrono::days{ 1 })
				throw std::out_of_range{ _to_string(p1) + " is not followed straight away by " + _to_string(p2) };

			return days_period{ p1.get_from(), p2.get_until() };
		}

		constexpr auto operator+(const months_period& p1, const months_period& p2) -> months_period
		{
			if (p2.get_from() - p1.get_until() != std::chrono::months{ 1 })
				throw std::out_of_range{ _to_string(p1) + " is not followed straight away by " + _to_string(p2) };

			return months_period{ p1.get_from(), p2.get_until() };
		}

		constexpr auto operator+(const years_period& p1, const years_period& p2) -> years_period
		{
			if (p2.get_from() - p1.get_until() != std::chrono::years{ 1 })
				throw std::out_of_range{ _to_string(p1) + " is not followed straight away by " + _to_string(p2) };

			return years_period{ p1.get_from(), p2.get_until() };
		}


		constexpr auto operator&(const days_period& p1, const days_period& p2) -> days_period
		{
			if (p1.get_from() > p2.get_from())
				return p2 & p1;

			return days_period{ std::max(p1.get_from(), p2.get_from()), std::min(p1.get_until(), p2.get_until()) };
		}

		constexpr auto operator|(const days_period& p1, const days_period& p2) -> days_period
		{
			if (p1.get_from() > p2.get_from())
				return p2 | p1;

			if (p1.get_until() < p2.get_from())
				throw std::out_of_range{ _to_string(p1) + " and " + _to_string(p2) + " do not overlap" };

			return days_period{ std::min(p1.get_from(), p2.get_from()), std::max(p1.get_until(), p2.get_until()) };
		}

	}

}
