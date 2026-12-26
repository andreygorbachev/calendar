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

// should this header (and the others in this folder) move into a subdirectory, e.g. <calendar/static_data.h>?
// it would match <fin_calendar/static_data.h> (the financial calendars, in the fin-calendar project), which is in one because both can not be <static_data.h>
// to be decided before v1.0 for all the public headers of the project, as it changes the includes of all the users

#include <period.h>
#include <calendar.h>
#include <schedule.h>

#include <chrono>
#include <map>
#include <string_view>


namespace gregorian
{

	namespace static_data
	{

		// what the schedule of a calendar contains:
		// - for a calendar of a place (a country, state, province or city) - the days which are public holidays there by law, whether or not they fall on a weekend:
		//   when the law moves a holiday falling on a weekend to another day (e.g. bank holidays in the UK, Australia Day in Australia), only the day it is moved to
		//   is included, and when the law adds another day while the original day remains a public holiday (e.g. Boxing Day in Australia, a Sunday holiday in Japan),
		//   both days are included (calendar::substitute and calendar::add_substitutes, see calendar.h)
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
		// - the same rules apply where a calendar is not for a tz location (a state, a country, an institution or a market, e.g. Pacific/New_Zealand, Europe/MPC),
		//   and a state may be named by its city, as tz does (e.g. Australia/Sydney for New South Wales)
		// - C++ names for a calendar (namespaces, make_..._calendar_versions functions) and the names of the files they are in use the same spelling,
		//   with '_' for a space (New_Zealand, New_Zealand.cpp, New_Zealand_test.cpp)
		// - CMake project and target names use '_' for "belongs to" and '-' to join words (calendar_static-data, calendar_static-data_test)
		// - a leading '_' marks something internal (a function, a class or a namespace); in astronomy, the internal functions of each chapter of Meeus
		//   are in an internal namespace (astronomy::_equinoxes_solstices, astronomy::_moon_phases, and the shared ones in _julian_day and _angles), so they can be named after the symbols in the book
		//   without a '_' of their own (T, E, M, JDE0 - also, names starting with '_' and an upper-case letter are reserved in C++),
		//   and the interface (e.g. astronomy::march_equinox, astronomy::new_moon) is in astronomy itself
		// - the financial calendars in fin-calendar are named by their FpML business center codes instead (e.g. USGS), or by a name of our own if there is no code (e.g. US/SOFR)

		// versions:
		// - each version has what was publicly known on its date: the known parts as known then, and after them the generated part, if there is one
		// - the priority is the latest version (its known part and its generated part); older versions are kept as well as the sources allow,
		//   with any doubts about them documented in comments for specialists to sort out later
		// - a version's date is the day a change first became publicly known for certain:
		//   for a law, the day it was passed (not royal assent, which is a formality), or the day its signature was publicly announced (not an unannounced signing date);
		//   for a decree or a proclamation, its official publication or declaration; for a published schedule, its publication (e.g. the date of the news release)
		// - a version comes when a new date or rule becomes known, not when the change is first decided: a law which leaves its start date to a later decree
		//   has its version at the decree (see the Emperor's Birthday in Japan.cpp), and a postponement with no new dates yet is not a version
		// - a version follows an announcement (a law, a decree, a news release); a web page is a source only as the record of an announcement
		//   (e.g. a release which refers to its website for the dates), so a change on a web page without an announcement is not a version (it might be an error on the page),
		//   while an announcement which is wrong and corrected later is a version with the wrong dates, until the version with the correction (see SIFMA 2015 in USA.cpp in fin-calendar)
		// - when we do not know when a year was first published, but it is the same as the generated one, it does not need a separate version (see NFP in USA.cpp in fin-calendar)
		// - a suspension (e.g. of a publication) is a version with no future dates and no generated part (see NFP in USA.cpp in fin-calendar)

		// how a new version is made from the previous one (see England in UK.cpp):
		// - the announcements are numbered in their order (0 is before any of them), and the number of a version, a known schedule and a generated schedule
		//   is the number of the announcement which introduced it: a version uses the latest known and generated schedules up to its own number
		// - a known schedule is made of a list of dates per year, shared by the versions; a year which has different dates in the known schedules of different versions
		//   has a list for each of them (a, then b, c)
		// - the known schedule of a version grows (a further year is added) only while the version is the latest: when the next version comes it stays as it was,
		//   as an older version should not have what was not known at its time; so it ends with the year when the next version came, or with a later year
		//   if that was already announced (e.g. the Diamond Jubilee of 2012, announced in January 2010) or is known to have been already published;
		//   the years after that are generated, so the start of the generated schedule depends on the version
		// - the older versions (their data) are not touched unless there is a need to: an error found against the source, or a missing announcement or an earlier history found;
		//   a new version, a further known year or a tidier layout is not such a need (so some older versions have longer known schedules than described above, from before this rule)
		// - the years between an announcement and the year it is for are in the known schedule as well (as there are no gaps in it), as they were known then
		//   (e.g. 2011 before the Royal wedding was announced)
		// - a one-off holiday (or a one-off move of a holiday): a new known schedule, which goes at least to the year affected, the same rules for the generated schedule
		// - a new (or changed) regular rule: a new generated schedule, and a new known schedule if it covers any year from the introduction of the rule
		//   (if the rule starts after the known years, the previous rules are used for the years in between)
		// - where the holidays are defined by law, regulations, proclamations etc, these are the source, and a published list of dates (e.g. https://www.gov.uk/bank-holidays)
		//   is just a convenience: a further year on such a list is not a new version, and how far the known years go is a convention;
		//   if the list does not agree with the rules and the announcements, it is checked against the source, and if the list is wrong it is corrected here, with a comment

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

		// all the versions of a calendar, by the date each of them applies from (without the versions which are the same as the previous one)
		// (internal: it is here only for fin-calendar_static-data, which makes some of its calendars from the calendars here, with all their versions)
		[[nodiscard]] auto _locate_calendar_versions(std::string_view tz_name) -> const std::map<std::chrono::year_month_day, calendar>&;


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
