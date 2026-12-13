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

#include "static_data.h"
#include "makers.h"

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <weekend.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		// New Zealand (national public holidays)
		//
		// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
		// "The Holidays Act 2003 lists the public holidays but generally does not set their dates",
		// some are set by their own Acts: Waitangi Day Act 1976, ANZAC Day Act 1966, Sovereign's Birthday Observance Act 1952
		// and Te Kahui o Matariki Public Holiday Act 2022
		//
		// the dates of the public holidays are in section 44(1) of the Holidays Act 2003 (version as at 20 December 2023 - https://www.legislation.govt.nz/act/public/2003/129/en/latest),
		// e.g. the Sovereign's birthday is "observed on the first Monday in June" and Labour Day is "the fourth Monday in October",
		// and Matariki is on the dates in Schedule 1 of Te Kahui o Matariki Public Holiday Act 2022 (listed up to 2052)
		// (the Holidays Act 2003 is to be replaced by the Employment Leave Act 2026 from 6 August 2028)
		//
		// when Christmas Day, Boxing Day, New Year's Day or 2 January falls on a weekend (section 45), or Waitangi Day or ANZAC Day does (section 45A, from 1 January 2014),
		// the public holiday is on the weekend day for an employee who would otherwise work on that day,
		// but on the following Monday (or the following Tuesday, for a Sunday in section 45) for an employee who would not -
		// these calendars follow an employee working from Monday to Friday, so they hold only the Monday (or Tuesday), not the weekend day
		//
		// regional anniversary days are not national holidays ("observed locally by custom and practice" and "generally prescribed by regional or city councils"),
		// so they are not included here - to be added later as separate calendars for Pacific/Auckland and Pacific/Wellington
		// (other anniversary days: Nelson, Taranaki, Otago, Southland, South Canterbury, Hawke's Bay, Canterbury, Marlborough, Westland and Chatham Islands)

		static auto _make_New_Zealand_known_schedule() -> schedule
		{
			auto holidays = schedule::dates{

				// 2026 and 2027 from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
				// (the page gives "Saturday 25 April or Monday 26 April" for ANZAC Day 2027, but 25 April 2027 is a Sunday)

				2026y / January / 1d, // New Year's Day
				2026y / January / 2d, // Day after New Year's Day
				2026y / February / 6d, // Waitangi Day
				2026y / April / 3d, // Good Friday
				2026y / April / 6d, // Easter Monday
				2026y / April / 27d, // ANZAC Day (25 April is on Saturday)
				2026y / June / 1d, // King's Birthday
				2026y / July / 10d, // Matariki
				2026y / October / 26d, // Labour Day
				2026y / December / 25d, // Christmas Day
				2026y / December / 28d, // Boxing Day (26 December is on Saturday)

				2027y / January / 1d, // New Year's Day
				2027y / January / 4d, // Day after New Year's Day (2 January is on Saturday)
				2027y / February / 8d, // Waitangi Day (6 February is on Saturday)
				2027y / March / 26d, // Good Friday
				2027y / March / 29d, // Easter Monday
				2027y / April / 26d, // ANZAC Day (25 April is on Sunday)
				2027y / June / 7d, // King's Birthday
				2027y / June / 25d, // Matariki
				2027y / October / 25d, // Labour Day
				2027y / December / 27d, // Christmas Day (25 December is on Saturday)
				2027y / December / 28d, // Boxing Day (26 December is on Sunday)
			};

			return schedule{
				days_period{ 2026y / FirstDayOfJanuary, 2027y / LastDayOfDecember },
				std::move(holidays)
			};
		}

		auto make_New_Zealand_calendar_versions() -> _calendar_versions
		{
			// only the known part to start with (rules and history to be added)
			auto cal = calendar{
				SaturdaySundayWeekend,
				_make_New_Zealand_known_schedule()
			};

			return {
				{ cal.get_schedule().get_period().get_from(), std::move(cal) },
			};
		}

	}

}
