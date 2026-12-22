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
		//   as published by it; a day with an early close (a half day) is not closed, so it is a business day (an early close can be noted in a comment)
		// (so calendars with the same business days can still be different - see operator== and equivalent in calendar.h)

		// what a calendar follows:
		// - a calendar follows the law, or the documentation of whoever maintains it (e.g. the Bank of Canada for CORRA)
		// - a place and its financial calendar are kept as separate calendars whenever they are legally different, even if they have been the same in practice so far
		//   (if they are the same, one calendar with a comment; if legally different but the same in practice, the financial one can be made from the civil one)

		// sources:
		// - only official or public sources (the law, a government, a central bank, a statistics office, a benchmark administrator, an exchange,
		//   a market association such as SIFMA), not commercial holiday databases
		// - every piece of data has its source in a comment next to it (a URL or the law, and the date it was retrieved)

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

		// versions:
		// - each version has what was publicly known on its date: the known parts as known then, and after them the generated part, if there is one
		// - the priority is the latest version (its known part and its generated part); older versions are kept as well as the sources allow,
		//   with any doubts about them documented in comments for specialists to sort out later
		// - a version's date is the day a change first became publicly known for certain:
		//   for a law, the day it was passed (not royal assent, which is a formality), or the day its signature was publicly announced (not an unannounced signing date);
		//   for a decree or a proclamation, its official publication or declaration; for a published schedule, its publication (e.g. the date of the news release)
		// - a version follows an announcement (a law, a decree, a news release); a web page is a source only as the record of an announcement
		//   (e.g. a release which refers to its website for the dates), so a change on a web page without an announcement is not a version (it might be an error on the page),
		//   while an announcement which is wrong and corrected later is a version with the wrong dates, until the version with the correction (see SIFMA 2015 in USA.cpp)
		// - when we do not know when a year was first published, but it is the same as the generated one, it does not need a separate version (see NFP in USA.cpp)
		// - a suspension (e.g. of a publication) is a version with no future dates and no generated part (see NFP in USA.cpp)

		// how a new version is made from the previous one:
		// - a new (or changed) regular rule: a new generated part, and a new known part if the known part covers any year from the introduction of the rule
		//   (e.g. Juneteenth in USA.cpp)
		// - a one-off holiday (or a one-off move of a holiday): the generated rules stay the same, and
		//   - if the year is in the known part, that part is split into before and after the announcement (part_a and part_b),
		//     the generated part does not change (e.g. the State Funeral in 2022 in UK.cpp)
		//   - if the year is the first generated one, the known part is extended to include it, and the generated part starts later
		//     (e.g. the Diamond Jubilee in 2012 in UK.cpp), so there is no part_a: the generated part was the "before"
		//   - if the year is further in the future, either the known part is extended through the years in between (if they are published),
		//     or the one-off is applied on top of the generated part, until the known part covers that year (no such case in UK.cpp so far)

		// calendars which are announced year by year and have no rule beyond the announced years (e.g. the MPC dates, see UK.cpp):
		// - such a calendar has only a known part (no generated part, as there is no rule to generate it from),
		//   so it ends at the end of the furthest year announced (or should it be the last date announced?), and a request beyond that throws std::out_of_range
		// - there is a version for each announcement, from the day it was published (e.g. the date of the news release),
		//   with only the years known on that day, so each version has its own end date
		// - a confirmation of provisional dates is a new version even when no date changes (it is a decision of the maintainers),
		//   it may come with the provisional dates for a further year, so the calendar also extends by a year (e.g. the MPC dates until 2020),
		//   or on its own, with the provisional dates for a further year in a separate later version (e.g. the MPC dates from 2021)

		// a version applies from its date (a convention): locate_calendar returns the latest version whose date is on or before as_of_date,
		// so a change announced on a day is already known on that day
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
