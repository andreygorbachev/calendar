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

#include "annual_holiday_interface.h"
#include "schedule.h"

#include <equinoxes_solstices.h>

#include <chrono>
#include <utility>


namespace gregorian
{

	class named_holiday final : public annual_holiday
	{

	public:

		explicit constexpr named_holiday(std::chrono::month_day md) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::month_day _md;

	};



	class _easter_holiday final : public annual_holiday
	{

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	};



	class offset_holiday final : public annual_holiday
	{

	public:

		// offset_holiday stores a pointer to holiday - is there a better way to do this?
		explicit constexpr offset_holiday(const annual_holiday* const holiday, std::chrono::days offset) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		const annual_holiday* _holiday;
		std::chrono::days _offset;

	};



	class weekday_indexed_holiday final : public annual_holiday
	{

	public:

		explicit constexpr weekday_indexed_holiday(std::chrono::month_weekday mwd) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::month_weekday _mwd;

	};


	// the first given weekday on or after another holiday (e.g. Midsummer Day in Sweden, the Saturday from June 20 to June 26,
	// is the first Saturday on or after June 20: weekday_on_or_after_holiday{ &June20, Saturday }, with June20 a named_holiday);
	// with offset_holiday it also makes the nearest weekday (e.g. a New Zealand anniversary day, see New_Zealand.cpp)
	// as offset_holiday, it can give a day in the next year (e.g. the first Saturday on or after December 29), see make_holiday_schedule
	class weekday_on_or_after_holiday final : public annual_holiday
	{

	public:

		// weekday_on_or_after_holiday stores a pointer to holiday (as offset_holiday does)
		explicit constexpr weekday_on_or_after_holiday(const annual_holiday* const holiday, std::chrono::weekday wd) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		const annual_holiday* _holiday;
		std::chrono::weekday _wd;

	};


	// the last given weekday on or before another holiday (e.g. Victoria Day in Canada, the Monday immediately preceding May 25,
	// is the last Monday on or before May 24: weekday_on_or_before_holiday{ &May24, Monday }, with May24 a named_holiday)
	// as offset_holiday, it can give a day in the previous year (e.g. the last Saturday on or before January 2)
	class weekday_on_or_before_holiday final : public annual_holiday
	{

	public:

		// weekday_on_or_before_holiday stores a pointer to holiday (as offset_holiday does)
		explicit constexpr weekday_on_or_before_holiday(const annual_holiday* const holiday, std::chrono::weekday wd) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		const annual_holiday* _holiday;
		std::chrono::weekday _wd;

	};


	class weekday_last_holiday final : public annual_holiday
	{

	public:

		explicit constexpr weekday_last_holiday(std::chrono::month_weekday_last mwd) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::month_weekday_last _mwd;

	};



	// equinoxes and solstices (from "Astronomical Algorithms" second edition 1998 by J.Meeus, see equinoxes_solstices.h in astronomy):
	// the holiday is the date of the instant at a UTC offset - 0 by default (e.g. 9 hours for Japan, whose Equinox Days are the dates in JST);
	// the instants are in TD, not UT, but that is within minutes, so it changes a date only for an equinox or solstice within minutes of midnight

	class vernal_equinox final : public annual_holiday
	{

	public:

		explicit constexpr vernal_equinox(const std::chrono::minutes utc_offset = std::chrono::minutes{ 0 }) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::minutes _utc_offset;

	};



	class summer_solstice final : public annual_holiday
	{

	public:

		explicit constexpr summer_solstice(const std::chrono::minutes utc_offset = std::chrono::minutes{ 0 }) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::minutes _utc_offset;

	};



	class autumnal_equinox final : public annual_holiday
	{

	public:

		explicit constexpr autumnal_equinox(const std::chrono::minutes utc_offset = std::chrono::minutes{ 0 }) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::minutes _utc_offset;

	};



	class winter_solstice final : public annual_holiday
	{

	public:

		explicit constexpr winter_solstice(const std::chrono::minutes utc_offset = std::chrono::minutes{ 0 }) noexcept;

	private:

		constexpr auto _make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day final;

	private:

		std::chrono::minutes _utc_offset;

	};



	inline constexpr named_holiday::named_holiday(std::chrono::month_day md) noexcept :
		_md{ std::move(md) }
	{
	}


	inline constexpr auto named_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return { y, _md.month(), _md.day() };
	}



	// from https://en.wikipedia.org/wiki/Date_of_Easter

	inline constexpr auto _easter_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		const auto Y = static_cast<int>(y);

		const auto a = Y % 19;

		const auto b = Y / 100;

		const auto c = Y % 100;

		const auto d = b / 4;

		const auto e = b % 4;

		const auto g = (8 * b + 13) / 25;

		const auto h = (19 * a + b - d - g + 15) % 30;

		const auto i = c / 4;

		const auto k = c % 4;

		const auto l = (32 + 2 * e + 2 * i - h - k) % 7;

		const auto m = (a + 11 * h + 19 * l) / 433;

		const auto n = (h + l - 7 * m + 90) / 25;

		const auto p = (h + l - 7 * m + 33 * n + 19) % 32;

		return { y, std::chrono::month{ static_cast<unsigned>(n) }, std::chrono::day{ static_cast<unsigned>(p) } };
	}



	inline constexpr offset_holiday::offset_holiday(const annual_holiday* const holiday, std::chrono::days offset) noexcept :
		_holiday{ holiday },
		_offset{ std::move(offset) }
	{
	}


	inline constexpr auto offset_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		const auto d = _holiday->make_holiday(y);
		return std::chrono::sys_days{ d } + _offset;
	}



	inline constexpr weekday_indexed_holiday::weekday_indexed_holiday(std::chrono::month_weekday mwd) noexcept :
		_mwd{ std::move(mwd) }
	{
	}


	inline constexpr auto weekday_indexed_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return { _mwd.weekday_indexed() / _mwd.month() / y };
	}



	inline constexpr weekday_last_holiday::weekday_last_holiday(std::chrono::month_weekday_last mwd) noexcept :
		_mwd{ std::move(mwd) }
	{
	}


	inline constexpr auto weekday_last_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return { _mwd.weekday_last() / _mwd.month() / y };
	}


	inline constexpr weekday_on_or_after_holiday::weekday_on_or_after_holiday(const annual_holiday* const holiday, std::chrono::weekday wd) noexcept :
		_holiday{ holiday },
		_wd{ std::move(wd) }
	{
	}


	inline constexpr auto weekday_on_or_after_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		const auto d = std::chrono::sys_days{ _holiday->make_holiday(y) };
		return d + (_wd - std::chrono::weekday{ d }); // weekday difference is from 0 to 6 days
	}


	inline constexpr weekday_on_or_before_holiday::weekday_on_or_before_holiday(const annual_holiday* const holiday, std::chrono::weekday wd) noexcept :
		_holiday{ holiday },
		_wd{ std::move(wd) }
	{
	}


	inline constexpr auto weekday_on_or_before_holiday::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		const auto d = std::chrono::sys_days{ _holiday->make_holiday(y) };
		return d - (std::chrono::weekday{ d } - _wd); // weekday difference is from 0 to 6 days
	}


	inline constexpr vernal_equinox::vernal_equinox(const std::chrono::minutes utc_offset) noexcept :
		_utc_offset{ utc_offset }
	{
	}

	inline constexpr auto vernal_equinox::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return std::chrono::year_month_day{ std::chrono::floor<std::chrono::days>(astronomy::march_equinox(y) + _utc_offset) }; // the date of the instant in TD, at the UTC offset
	}


	inline constexpr summer_solstice::summer_solstice(const std::chrono::minutes utc_offset) noexcept :
		_utc_offset{ utc_offset }
	{
	}

	inline constexpr auto summer_solstice::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return std::chrono::year_month_day{ std::chrono::floor<std::chrono::days>(astronomy::june_solstice(y) + _utc_offset) }; // the date of the instant in TD, at the UTC offset
	}


	inline constexpr autumnal_equinox::autumnal_equinox(const std::chrono::minutes utc_offset) noexcept :
		_utc_offset{ utc_offset }
	{
	}

	inline constexpr auto autumnal_equinox::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return std::chrono::year_month_day{ std::chrono::floor<std::chrono::days>(astronomy::september_equinox(y) + _utc_offset) }; // the date of the instant in TD, at the UTC offset
	}


	inline constexpr winter_solstice::winter_solstice(const std::chrono::minutes utc_offset) noexcept :
		_utc_offset{ utc_offset }
	{
	}

	inline constexpr auto winter_solstice::_make_holiday(const std::chrono::year& y) const noexcept -> std::chrono::year_month_day
	{
		return std::chrono::year_month_day{ std::chrono::floor<std::chrono::days>(astronomy::december_solstice(y) + _utc_offset) }; // the date of the instant in TD, at the UTC offset
	}



	inline constexpr auto NewYearsDay = named_holiday{ FirstDayOfJanuary };
	inline constexpr auto ChristmasDay = named_holiday{ std::chrono::December / std::chrono::day{ 25u } };

	inline constexpr auto NewYearsEve = named_holiday{ LastDayOfDecember };
	// NewYearsEve is created as a named_holiday (instead of an offset_holiday like ChrismasEve)
	// because we do not want to cross a year's boundary, which we would have to do otherwise

	inline constexpr auto _Easter = _easter_holiday{};

	// the days relative to Easter, named as in Wikipedia (the article titles, or a name they give: https://en.wikipedia.org/wiki/Maundy_Thursday,
	// https://en.wikipedia.org/wiki/Good_Friday, https://en.wikipedia.org/wiki/Holy_Saturday (also Easter Saturday or Easter Eve), https://en.wikipedia.org/wiki/Easter (Easter Sunday),
	// https://en.wikipedia.org/wiki/Easter_Monday, https://en.wikipedia.org/wiki/Feast_of_the_Ascension (Ascension Day), https://en.wikipedia.org/wiki/Pentecost (also Whit Sunday),
	// https://en.wikipedia.org/wiki/Whit_Monday, https://en.wikipedia.org/wiki/Feast_of_Corpus_Christi (Corpus Christi)) - a country's own name is in a comment where it is used
	inline constexpr auto MaundyThursday = offset_holiday{ &_Easter, std::chrono::days{ -3 } };
	inline constexpr auto GoodFriday = offset_holiday{ &_Easter, std::chrono::days{ -2 } };
	inline constexpr auto HolySaturday = offset_holiday{ &_Easter, std::chrono::days{ -1 } };
	inline constexpr auto EasterSunday = offset_holiday{ &_Easter, std::chrono::days{ 0 } };
	inline constexpr auto EasterMonday = offset_holiday{ &_Easter, std::chrono::days{ 1 } };
	inline constexpr auto AscensionDay = offset_holiday{ &_Easter, std::chrono::days{ 39 } };
	inline constexpr auto WhitSunday = offset_holiday{ &_Easter, std::chrono::days{ 49 } };
	inline constexpr auto WhitMonday = offset_holiday{ &_Easter, std::chrono::days{ 50 } };
	inline constexpr auto CorpusChristi = offset_holiday{ &_Easter, std::chrono::days{ 60 } };
	inline constexpr auto ChristmasEve = offset_holiday{ &ChristmasDay, std::chrono::days{ -1 } };
	inline constexpr auto BoxingDay = offset_holiday{ &ChristmasDay, std::chrono::days{ 1 } };

	inline constexpr auto MarchEquinox = vernal_equinox{};
	inline constexpr auto JuneSolstice = summer_solstice{};
	inline constexpr auto SeptemberEquinox = autumnal_equinox{};
	inline constexpr auto DecemberSolstice = winter_solstice{};

}
