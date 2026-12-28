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
#include <compare>


namespace gregorian
{

	// a number of business days (can be negative), as std::chrono::days is a number of days, with the same interface
	// (ToDo: std::chrono::days also has *, / and % (by a number), zero(), min(), max() and abs - add them if they are needed)
	//
	// but this is not a std::chrono::duration: how long a business day is depends on the calendar and on where we start from,
	// but a duration has a fixed length, so it would convert to (and from) std::chrono::days
	class business_days final
	{

	public:

		using rep = std::chrono::days::rep;

	public:

		constexpr business_days() noexcept = default; // not initialised, but business_days{} is 0 (as for std::chrono::days)

		explicit constexpr business_days(rep count) noexcept;

	public:

		[[nodiscard]] friend constexpr auto operator==(const business_days& bds1, const business_days& bds2) noexcept -> bool = default;
		[[nodiscard]] friend constexpr auto operator<=>(const business_days& bds1, const business_days& bds2) noexcept -> std::strong_ordering = default;

	public:

		[[nodiscard]] constexpr auto operator+() const noexcept -> business_days;
		[[nodiscard]] constexpr auto operator-() const noexcept -> business_days;

		constexpr auto operator++() noexcept -> business_days&;
		constexpr auto operator++(int) noexcept -> business_days;
		constexpr auto operator--() noexcept -> business_days&;
		constexpr auto operator--(int) noexcept -> business_days;

		constexpr auto operator+=(const business_days& bds) noexcept -> business_days&;
		constexpr auto operator-=(const business_days& bds) noexcept -> business_days&;

	public:

		[[nodiscard]] constexpr auto count() const noexcept -> rep;

	private:

		rep _count;

	};



	inline constexpr business_days::business_days(rep count) noexcept :
		_count{ count }
	{
	}


	inline constexpr auto business_days::operator+() const noexcept -> business_days
	{
		return *this;
	}

	inline constexpr auto business_days::operator-() const noexcept -> business_days
	{
		return business_days{ -_count };
	}


	inline constexpr auto business_days::operator++() noexcept -> business_days&
	{
		++_count;
		return *this;
	}

	inline constexpr auto business_days::operator++(int) noexcept -> business_days
	{
		const auto result = *this;
		++*this;
		return result;
	}

	inline constexpr auto business_days::operator--() noexcept -> business_days&
	{
		--_count;
		return *this;
	}

	inline constexpr auto business_days::operator--(int) noexcept -> business_days
	{
		const auto result = *this;
		--*this;
		return result;
	}


	inline constexpr auto business_days::operator+=(const business_days& bds) noexcept -> business_days&
	{
		_count += bds._count;
		return *this;
	}

	inline constexpr auto business_days::operator-=(const business_days& bds) noexcept -> business_days&
	{
		_count -= bds._count;
		return *this;
	}


	[[nodiscard]] inline constexpr auto operator+(const business_days& bds1, const business_days& bds2) noexcept -> business_days
	{
		auto result = bds1;
		result += bds2;
		return result;
	}

	[[nodiscard]] inline constexpr auto operator-(const business_days& bds1, const business_days& bds2) noexcept -> business_days
	{
		auto result = bds1;
		result -= bds2;
		return result;
	}


	inline constexpr auto business_days::count() const noexcept -> rep
	{
		return _count;
	}

}
