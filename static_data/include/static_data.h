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
#include <calendar.h>
#include <schedule.h>

#include <chrono>
#include <string_view>


namespace gregorian
{

	namespace static_data
	{

		// what the schedule of a calendar contains:
		// - for a calendar of a place (a country, state, province or city) - the days which are public holidays there by law, whether or not they fall on a weekend:
		//   when the law moves a holiday falling on a weekend to another day (e.g. bank holidays in the UK, Australia Day in Australia), only the day it is moved to
		//   is included, and when the law adds another day while the original day remains a public holiday (e.g. Boxing Day in Australia, a Sunday holiday in Japan),
		//   both days are included
		// - for a calendar of an institution or a market (e.g. TARGET2, SIFMA, or the publication of a rate) - the days it is closed (or does not publish),
		//   as published by it
		// (so calendars with the same business days can still be different - see operator== and equivalent in calendar.h)

		// naming conventions:
		// - calendar names (tz_name below) follow the tz database naming rules (https://data.iana.org/time-zones/theory.html, retrieved 19 December 2026):
		//   Area/Location, mainstream English spelling, only ASCII letters, '.', '-' and '_' in each component, '_' for a space (America/New_York),
		//   no component longer than 14 characters or starting with '-', and no two names that differ only in case
		// - the same rules apply where a calendar is not for a tz location (a state, a country, an institution or a market, e.g. Pacific/New_Zealand, America/SIFMA),
		//   and a state may be named by its city, as tz does (e.g. Australia/Sydney for New South Wales)
		// - C++ names for a calendar (namespaces, make_..._calendar_versions functions) and the names of the files they are in use the same spelling,
		//   with '_' for a space (New_Zealand, New_Zealand.cpp, New_Zealand_test.cpp)
		// - CMake project and target names use '_' for "belongs to" and '-' to join words (calendar_static-data, calendar_static-data_test)
		// - to be decided for fin-calendar: whether financial calendars keep tz-like names (America/SIFMA), use FpML business center codes (USGS), or both (see USA.cpp)

		// when a new holiday is introduced on ymd is it effective from that day? or from the next day?
		// if it could be used just to initialise the cache, then we should not make it [[nodiscard]]
		[[nodiscard]] auto locate_calendar(std::string_view tz_name, std::chrono::year_month_day as_of_date) -> const calendar&; // or should it return const calendar* like locate_zone?
		// or is it more of a locale thing, rather than a time zone?
		// has tz_data "as of date" functionality?
		// should we pass parametes by value or by const reference?


		constexpr auto Epoch = util::period{
			std::chrono::year{ 2012 } / FirstDayOfJanuary, // all calendars should include holidays from at least this day
			std::chrono::year{ 2112 } / LastDayOfDecember
		}; // or should it be in years?
		// we probably want 2001-2100

		// from Wikipedia:
		// The 21st century is the current century in the Anno Domini or Common Era, in accordance with the Gregorian calendar.
		// It began on 1 January 2001 (MMI), and will end on 31 December 2100 (MMC).
		// It is the first century of the 3rd millennium.

	}

}
