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

#include <known_schedule.h>

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <business_day_adjusters.h>

#include "matariki_holiday.h"

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		namespace New_Zealand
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
			// (the Holidays Act 2003 is to be replaced by the Employment Leave Act 2026 from 6 August 2028 - https://legislation.govt.nz/act/public/2026/48/en/latest/ -
			// which keeps the same public holidays and the same rules for them, renumbered: section 44(1) becomes section 52(1) (in a different order),
			// section 44(4) becomes section 52(2), section 45 becomes section 59 and section 45A becomes section 60;
			// it changes who is entitled to a public holiday and how it is paid (the "otherwise working day" test), but not the days, so no new calendar version is needed)
			//
			// when Christmas Day, Boxing Day, New Year's Day or 2 January falls on a weekend (section 45), or Waitangi Day or ANZAC Day does (section 45A, from 1 January 2014),
			// the public holiday is on the weekend day for an employee who would otherwise work on that day,
			// but on the following Monday (or the following Tuesday, for a Sunday in section 45) for an employee who would not -
			// these calendars follow an employee working from Monday to Friday, so they hold only the Monday (or Tuesday), not the weekend day
			//
			// regional anniversary days are not national holidays ("observed locally by custom and practice" and "generally prescribed by regional or city councils"),
			// so they are not included here - they are in the regional calendars (Pacific/Wellington and Pacific/Auckland below)
			// (other anniversary days: Nelson, Taranaki, Otago, Southland, South Canterbury, Hawke's Bay, Canterbury, Marlborough, Westland and Chatham Islands)
			//
			// New Zealand Business Day (NZBD) - a market convention of the New Zealand Financial Markets Association (NZFMA), not a legal calendar:
			// "New Zealand Business Day" Guidance (28 April 2025, effective from 6 October 2025) -
			// https://www.nzfma.org/files/market-conventions/NZFMA-New-Zealand-Business-Day-Guidance---28-Apr-2025.pdf
			// at the moment its non-business days are the national public holidays (anniversary days are business days), as in this calendar,
			// so NZBD in fin-calendar is a copy of this calendar (from 28 April 2025, when the NZFMA adopted it)

			namespace National
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				//
				// 1 - section 45A, a new rule from 2014 (Waitangi Day and ANZAC Day were not moved from a weekend before 1 January 2014)
				//     the Holidays (Full Recognition of Waitangi Day and ANZAC Day) Amendment Bill was passed by Parliament on 17 April 2013 -
				//     https://www.rnz.co.nz/news/political/133037/bill-making-some-mondays-a-holiday-passed - and came into force on 1 January 2014
				//
				// 2 - Matariki, a new rule from 2022 (_2022a and the later years), known as a public holiday in stages:
				//     - 4 February 2021 - the Prime Minister announced the holiday and its first date, 24 June 2022 -
				//       https://www.rnz.co.nz/news/national/435789/prime-minister-jacinda-ardern-reveals-date-of-first-matariki-public-holiday
				//     - 2 July 2021 - the Government announced the dates for 2022 to 2052 (proposed, as the Bill was still to be introduced) -
				//       https://www.rnz.co.nz/news/national/445990/matariki-public-holiday-dates-for-next-30-years-announced
				//     - 7 April 2022 - Parliament passed Te Kahui o Matariki Public Holiday Bill (third reading) -
				//       https://thespinoff.co.nz/politics/07-04-2022/matariki-holiday-officially-on-the-calendar-as-bill-passes-its-final-reading
				//     the version with Matariki starts on 7 April 2022, when Parliament decided on it (royal assent followed a few days later, as a formality),
				//     as until then the proposal could still have changed or not gone ahead - an alternative calendar could start from an announcement instead
				//
				// 3 - Queen Elizabeth II Memorial Day (_2022b), a one-off public holiday on 26 September 2022, announced by the Prime Minister on 12 September 2022 -
				//     https://www.rnz.co.nz/news/national/474609/cabinet-announces-one-off-public-holiday-to-mark-death-of-queen-elizabeth-ii -
				//     and passed by Parliament on 20 September 2022 (Queen Elizabeth II Memorial Day Bill, third reading under urgency) -
				//     https://www.rnz.co.nz/news/national/475167/law-passes-under-urgency-to-allow-public-holiday-honouring-queen

				// 2010 is the earliest year Employment New Zealand gives; 1999 to 2009 are from the pages of the Department of Labour (its predecessor), as archived by the Internet Archive
				// (before 1 April 2004 the public holidays were under the Holidays Act 1981; the Department of Labour's dates for those years give the same days as the rules below)

				// from the Department of Labour (archived) - https://web.archive.org/web/20000916151458/http://www.nzir.dol.govt.nz:80/rights/leave/dates/1999.html
				const auto _1999 = schedule::dates
				{
					1999y / January / 1d, // New Year's Day
					1999y / January / 4d, // Day after New Year's Day (Saturday 2 January, moved to Monday)
					1999y / February / 6d, // Waitangi Day (Saturday, not moved before section 45A)
					1999y / April / 2d, // Good Friday
					1999y / April / 5d, // Easter Monday
					1999y / April / 25d, // ANZAC Day (Sunday, not moved before section 45A)
					1999y / June / 7d, // Queen's Birthday
					1999y / October / 25d, // Labour Day
					1999y / December / 27d, // Christmas Day (Saturday 25 December, moved to Monday)
					1999y / December / 28d, // Boxing Day (Sunday 26 December, moved to Tuesday)
				};

				// from https://web.archive.org/web/20000914053432/http://www.nzir.dol.govt.nz:80/rights/leave/dates/2000.html
				const auto _2000 = schedule::dates
				{
					2000y / January / 3d, // New Year's Day (Saturday 1 January, moved to Monday)
					2000y / January / 4d, // Day after New Year's Day (Sunday 2 January, moved to Tuesday)
					2000y / February / 6d, // Waitangi Day (Sunday, not moved before section 45A)
					2000y / April / 21d, // Good Friday
					2000y / April / 24d, // Easter Monday
					2000y / April / 25d, // ANZAC Day
					2000y / June / 5d, // Queen's Birthday
					2000y / October / 23d, // Labour Day
					2000y / December / 25d, // Christmas Day
					2000y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20000916151509/http://www.nzir.dol.govt.nz:80/rights/leave/dates/2001.html
				const auto _2001 = schedule::dates
				{
					2001y / January / 1d, // New Year's Day
					2001y / January / 2d, // Day after New Year's Day
					2001y / February / 6d, // Waitangi Day
					2001y / April / 13d, // Good Friday
					2001y / April / 16d, // Easter Monday
					2001y / April / 25d, // ANZAC Day
					2001y / June / 4d, // Queen's Birthday
					2001y / October / 22d, // Labour Day
					2001y / December / 25d, // Christmas Day
					2001y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20000916151530/http://www.nzir.dol.govt.nz:80/rights/leave/dates/2002.html
				const auto _2002 = schedule::dates
				{
					2002y / January / 1d, // New Year's Day
					2002y / January / 2d, // Day after New Year's Day
					2002y / February / 6d, // Waitangi Day
					2002y / March / 29d, // Good Friday
					2002y / April / 1d, // Easter Monday
					2002y / April / 25d, // ANZAC Day
					2002y / June / 3d, // Queen's Birthday
					2002y / October / 28d, // Labour Day
					2002y / December / 25d, // Christmas Day
					2002y / December / 26d, // Boxing Day
				};

				// from the Department of Labour (archived) - https://web.archive.org/web/20051228123132/http://www.ers.dol.govt.nz/holidays_act_2003/dates/2003_5.html
				const auto _2003 = schedule::dates
				{
					2003y / January / 1d, // New Year's Day
					2003y / January / 2d, // Day after New Year's Day
					2003y / February / 6d, // Waitangi Day
					2003y / April / 18d, // Good Friday
					2003y / April / 21d, // Easter Monday
					2003y / April / 25d, // ANZAC Day
					2003y / June / 2d, // Queen's Birthday
					2003y / October / 27d, // Labour Day
					2003y / December / 25d, // Christmas Day
					2003y / December / 26d, // Boxing Day
				};

				const auto _2004 = schedule::dates
				{
					2004y / January / 1d, // New Year's Day
					2004y / January / 2d, // Day after New Year's Day
					2004y / February / 6d, // Waitangi Day
					2004y / April / 9d, // Good Friday
					2004y / April / 12d, // Easter Monday
					2004y / April / 25d, // ANZAC Day (Sunday, not moved before section 45A)
					2004y / June / 7d, // Queen's Birthday
					2004y / October / 25d, // Labour Day
					2004y / December / 27d, // Christmas Day (Saturday 25 December, moved to Monday)
					2004y / December / 28d, // Boxing Day (Sunday 26 December, moved to Tuesday)
				};

				const auto _2005 = schedule::dates
				{
					2005y / January / 3d, // New Year's Day (Saturday 1 January, moved to Monday)
					2005y / January / 4d, // Day after New Year's Day (Sunday 2 January, moved to Tuesday)
					2005y / February / 6d, // Waitangi Day (Sunday, not moved before section 45A)
					2005y / March / 25d, // Good Friday
					2005y / March / 28d, // Easter Monday
					2005y / April / 25d, // ANZAC Day
					2005y / June / 6d, // Queen's Birthday
					2005y / October / 24d, // Labour Day
					2005y / December / 26d, // Boxing Day
					2005y / December / 27d, // Christmas Day (Sunday 25 December, moved to Tuesday)
				};

				// from the Department of Labour (archived) - https://web.archive.org/web/20120101203455/http://www.dol.govt.nz/er/holidaysandleave/publicholidays/publicholidaydates/past-dates.asp
				const auto _2006 = schedule::dates
				{
					2006y / January / 2d, // Day after New Year's Day
					2006y / January / 3d, // New Year's Day (Sunday 1 January, moved to Tuesday)
					2006y / February / 6d, // Waitangi Day
					2006y / April / 14d, // Good Friday
					2006y / April / 17d, // Easter Monday
					2006y / April / 25d, // ANZAC Day
					2006y / June / 5d, // Queen's Birthday
					2006y / October / 23d, // Labour Day
					2006y / December / 25d, // Christmas Day
					2006y / December / 26d, // Boxing Day
				};

				const auto _2007 = schedule::dates
				{
					2007y / January / 1d, // New Year's Day
					2007y / January / 2d, // Day after New Year's Day
					2007y / February / 6d, // Waitangi Day
					2007y / April / 6d, // Good Friday
					2007y / April / 9d, // Easter Monday
					2007y / April / 25d, // ANZAC Day
					2007y / June / 4d, // Queen's Birthday
					2007y / October / 22d, // Labour Day
					2007y / December / 25d, // Christmas Day
					2007y / December / 26d, // Boxing Day
				};

				const auto _2008 = schedule::dates
				{
					2008y / January / 1d, // New Year's Day
					2008y / January / 2d, // Day after New Year's Day
					2008y / February / 6d, // Waitangi Day
					2008y / March / 21d, // Good Friday
					2008y / March / 24d, // Easter Monday
					2008y / April / 25d, // ANZAC Day
					2008y / June / 2d, // Queen's Birthday
					2008y / October / 27d, // Labour Day
					2008y / December / 25d, // Christmas Day
					2008y / December / 26d, // Boxing Day
				};

				const auto _2009 = schedule::dates
				{
					2009y / January / 1d, // New Year's Day
					2009y / January / 2d, // Day after New Year's Day
					2009y / February / 6d, // Waitangi Day
					2009y / April / 10d, // Good Friday
					2009y / April / 13d, // Easter Monday
					2009y / April / 25d, // ANZAC Day (Saturday, not moved before section 45A)
					2009y / June / 1d, // Queen's Birthday
					2009y / October / 26d, // Labour Day
					2009y / December / 25d, // Christmas Day
					2009y / December / 28d, // Boxing Day (Saturday 26 December, moved to Monday)
				};

				// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
				const auto _2010 = schedule::dates
				{
					2010y / January / 1d, // New Year's Day
					2010y / January / 4d, // Day after New Year's Day ("Saturday 2 January or Monday 4 January" - Monday for those who do not work on Saturday)
					2010y / February / 6d, // Waitangi Day (Saturday, not moved before section 45A)
					2010y / April / 2d, // Good Friday
					2010y / April / 5d, // Easter Monday
					2010y / April / 25d, // ANZAC Day (Sunday, not moved before section 45A)
					2010y / June / 7d, // Queen's Birthday
					2010y / October / 25d, // Labour Day
					2010y / December / 27d, // Christmas Day ("Saturday 25 December or Monday 27 December" - Monday for those who do not work on Saturday)
					2010y / December / 28d, // Boxing Day ("Sunday 26 December or Tuesday 28 December" - Tuesday for those who do not work on Sunday)
				};

				const auto _2011 = schedule::dates
				{
					2011y / January / 3d, // New Year's Day ("Saturday 1 January or Monday 3 January" - Monday for those who do not work on Saturday)
					2011y / January / 4d, // Day after New Year's Day ("Sunday 2 January or Tuesday 4 January" - Tuesday for those who do not work on Sunday)
					2011y / February / 6d, // Waitangi Day (Sunday, not moved before section 45A)
					2011y / April / 22d, // Good Friday
					2011y / April / 25d, // Easter Monday and ANZAC Day (the same day, so a single holiday - section 44(4))
					2011y / June / 6d, // Queen's Birthday
					2011y / October / 24d, // Labour Day
					2011y / December / 26d, // Boxing Day
					2011y / December / 27d, // Christmas Day ("Sunday 25 December or Tuesday 27 December" - Tuesday for those who do not work on Sunday)
				};

				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // Day after New Year's Day
					2012y / January / 3d, // New Year's Day ("Sunday 1 January or Tuesday 3 January" - Tuesday for those who do not work on Sunday)
					2012y / February / 6d, // Waitangi Day
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // ANZAC Day
					2012y / June / 4d, // Queen's Birthday
					2012y / October / 22d, // Labour Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 2d, // Day after New Year's Day
					2013y / February / 6d, // Waitangi Day
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // ANZAC Day
					2013y / June / 3d, // Queen's Birthday
					2013y / October / 28d, // Labour Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 2d, // Day after New Year's Day
					2014y / February / 6d, // Waitangi Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // ANZAC Day
					2014y / June / 2d, // Queen's Birthday
					2014y / October / 27d, // Labour Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 2d, // Day after New Year's Day
					2015y / February / 6d, // Waitangi Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday
					2015y / April / 27d, // ANZAC Day (25 April is on Saturday) - marked with "*" in the source (not explained there)
					2015y / June / 1d, // Queen's Birthday
					2015y / October / 26d, // Labour Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (26 December is on Saturday) - marked with "**" in the source (not explained there)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 4d, // Day after New Year's Day (2 January is on Saturday)
					2016y / February / 8d, // Waitangi Day (6 February is on Saturday) - marked with "*" in the source (not explained there)
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // ANZAC Day
					2016y / June / 6d, // Queen's Birthday
					2016y / October / 24d, // Labour Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (25 December is on Sunday)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // Day after New Year's Day
					2017y / January / 3d, // New Year's Day (1 January is on Sunday)
					2017y / February / 6d, // Waitangi Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // ANZAC Day
					2017y / June / 5d, // Queen's Birthday
					2017y / October / 23d, // Labour Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 2d, // Day after New Year's Day
					2018y / February / 6d, // Waitangi Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // ANZAC Day
					2018y / June / 4d, // Queen's Birthday
					2018y / October / 22d, // Labour Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 2d, // Day after New Year's Day
					2019y / February / 6d, // Waitangi Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // ANZAC Day
					2019y / June / 3d, // Queen's Birthday
					2019y / October / 28d, // Labour Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 2d, // Day after New Year's Day
					2020y / February / 6d, // Waitangi Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / April / 27d, // ANZAC Day (25 April is on Saturday)
					2020y / June / 1d, // Queen's Birthday
					2020y / October / 26d, // Labour Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (26 December is on Saturday)
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 4d, // Day after New Year's Day (2 January is on Saturday)
					2021y / February / 8d, // Waitangi Day (6 February is on Saturday)
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday
					2021y / April / 26d, // ANZAC Day (25 April is on Sunday)
					2021y / June / 7d, // Queen's Birthday
					2021y / October / 25d, // Labour Day
					2021y / December / 27d, // Christmas Day (25 December is on Saturday)
					2021y / December / 28d, // Boxing Day (26 December is on Sunday)
				};

				// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
				const auto _2022a = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (1 January is on Saturday)
					2022y / January / 4d, // Day after New Year's Day (2 January is on Sunday)
					2022y / February / 7d, // Waitangi Day (6 February is on Sunday)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // ANZAC Day
					2022y / June / 6d, // Queen's Birthday
					2022y / June / 24d, // Matariki (the first one)
					2022y / October / 24d, // Labour Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (25 December is on Sunday)
				};

				// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
				const auto _2022b = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (1 January is on Saturday)
					2022y / January / 4d, // Day after New Year's Day (2 January is on Sunday)
					2022y / February / 7d, // Waitangi Day (6 February is on Sunday)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // ANZAC Day
					2022y / June / 6d, // Queen's Birthday
					2022y / June / 24d, // Matariki (the first one)
					2022y / September / 26d, // Queen Elizabeth II Memorial Day (a one-off public holiday, Queen Elizabeth II Memorial Day Act 2022)
					2022y / October / 24d, // Labour Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (25 December is on Sunday)
				};

				// 2023 to 2025 from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // Day after New Year's Day
					2023y / January / 3d, // New Year's Day (1 January is on Sunday)
					2023y / February / 6d, // Waitangi Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // ANZAC Day
					2023y / June / 5d, // King's Birthday
					2023y / July / 14d, // Matariki
					2023y / October / 23d, // Labour Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 2d, // Day after New Year's Day
					2024y / February / 6d, // Waitangi Day
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // ANZAC Day
					2024y / June / 3d, // King's Birthday
					2024y / June / 28d, // Matariki
					2024y / October / 28d, // Labour Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 2d, // Day after New Year's Day
					2025y / February / 6d, // Waitangi Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // ANZAC Day
					2025y / June / 2d, // King's Birthday
					2025y / June / 20d, // Matariki
					2025y / October / 27d, // Labour Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// 2026 and 2027 from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
				// (the page gives "Saturday 25 April or Monday 26 April" for ANZAC Day 2027, but 25 April 2027 is a Sunday)
				const auto _2026 = schedule::dates
				{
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
				};

				const auto _2027 = schedule::dates
				{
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


				static auto _make_known_schedule_0() -> schedule // before section 45A
				{
					return _make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013,
					}); // the later years are not here, as their lists are by the new rules
				}

				static auto _make_known_schedule_1() -> schedule // after section 45A
				{
					return _make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021,
					}); // the later years are not here, as their lists are by the new rule (with Matariki)
				}

				static auto _make_known_schedule_2() -> schedule // after Matariki
				{
					return _make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023, _2024, _2025, _2026, _2027,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after Queen Elizabeth II Memorial Day
				{
					return _make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026, _2027,
					});
				}


				// rules from the Holidays Act 2003 (as above) - only the moved day is held for a holiday on a weekend (an employee working from Monday to Friday)
				// (and from the Employment Leave Act 2026 from 6 August 2028, which gives the same days, with the same wording)
				//
				// the holidays moved from a weekend are in calendars of their own, so substitute(Following) moves each of them to the day the Act says:
				// - section 45 (Christmas Day, Boxing Day, New Year's Day and 2 January): a Saturday to the following Monday, a Sunday to the following Tuesday
				//   (the following Monday is then always taken by the other holiday of the pair, so Following gives the Tuesday)
				// - section 45A (Waitangi Day and ANZAC Day, from 1 January 2014): a Saturday or a Sunday to the following Monday, even if that Monday is another public holiday
				//   (e.g. in 2038 ANZAC Day is on Sunday 25 April, so it is moved to Monday 26 April, which is Easter Monday;
				//   Easter Monday is not in that calendar, so Following does not move ANZAC Day on to the Tuesday);
				//   before section 45A they are not moved (they stay on a Saturday or Sunday)
				// the other holidays are not moved, and if 2 holidays fall on the same day they are treated as 1 day (section 44(4), from 6 August 2028: section 52(2)),
				// which combining the schedules does (as for ANZAC Day and Easter Monday in 2011, both on Monday 25 April, with no additional day)

				static auto _make_generated_schedule(util::years_period period, bool with_45A, bool with_Matariki) -> schedule
				{
					const auto DayAfterNewYearsDay = named_holiday{ January / 2d };

					const auto rules_45 = annual_holiday_storage{
						&NewYearsDay, // section 44(1)(c), moved under section 45 (from 6 August 2028: section 52(1)(a), section 59)
						&DayAfterNewYearsDay, // section 44(1)(d), moved under section 45 (section 52(1)(b), section 59)
						&ChristmasDay, // section 44(1)(a), moved under section 45 (section 52(1)(j), section 59)
						&BoxingDay, // section 44(1)(b), moved under section 45 (section 52(1)(k), section 59)
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_45
						)
					};
					cal1.substitute(Following);

					const auto WaitangiDay = named_holiday{ February / 6d }; // Waitangi Day Act 1976
					const auto AnzacDay = named_holiday{ April / 25d }; // ANZAC Day Act 1966

					const auto rules_45A = annual_holiday_storage{
						&WaitangiDay, // section 44(1)(e), moved under section 45A (section 52(1)(c), section 60)
						&AnzacDay, // section 44(1)(h), moved under section 45A (section 52(1)(f), section 60)
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_45A
						)
					};
					if (with_45A)
						cal2.substitute(Following);

					const auto KingsBirthday = weekday_indexed_holiday{ June / Monday[1] }; // "observed on the first Monday in June"
					const auto LabourDay = weekday_indexed_holiday{ October / Monday[4] }; // "the fourth Monday in October"

					auto rules_not_moved = annual_holiday_storage{
						&GoodFriday, // section 44(1)(f) (from 6 August 2028: section 52(1)(d))
						&EasterMonday, // section 44(1)(g) (section 52(1)(e))
						&KingsBirthday, // section 44(1)(i) (section 52(1)(g)) - always a Monday
						&LabourDay, // section 44(1)(j) (section 52(1)(i)) - always a Monday
					};
					if (with_Matariki)
						rules_not_moved.push_back(&Matariki); // section 44(1)(ia) (section 52(1)(h)) - always a Friday

					const auto s3 = make_holiday_schedule(
						period,
						rules_not_moved
					);

					return cal1.get_schedule() | cal2.get_schedule() | s3;
				}

				static auto _make_generated_schedule_0() -> schedule // before section 45A
				{
					return _make_generated_schedule(years_period{ 2014y, Epoch.get_until().year() }, false, false);
				}

				static auto _make_generated_schedule_1() -> schedule // after section 45A
				{
					return _make_generated_schedule(years_period{ 2022y, Epoch.get_until().year() }, true, false);
				}

				static auto _make_generated_schedule_2() -> schedule // after Matariki
				{
					return _make_generated_schedule(years_period{ 2028y, Epoch.get_until().year() }, true, true);
				}

			}


			auto make_New_Zealand_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					National::_make_known_schedule_0() +
					National::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					National::_make_known_schedule_1() +
					National::_make_generated_schedule_1()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					National::_make_known_schedule_2() +
					National::_make_generated_schedule_2()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					National::_make_known_schedule_3() +
					National::_make_generated_schedule_2()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2013y / April / 17d, std::move(cal1) }, // Parliament passed the Holidays (Full Recognition of Waitangi Day and ANZAC Day) Amendment Bill (see above)
					{ 2022y / April / 7d, std::move(cal2) }, // Parliament passed Te Kahui o Matariki Public Holiday Bill - announced earlier (see above)
					{ 2022y / September / 12d, std::move(cal3) }, // so the new calendar is available from the day of announcement - passed by Parliament on 20 September 2022 (see above)
				};
			}


			// provincial anniversary days - section 44(1)(k) of the Holidays Act 2003: "the day of the anniversary of a province or the day locally observed as that day";
			// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
			// "Provincial anniversary days are generally observed on the Monday nearest to the actual day"
			// (some provinces have exceptions - not covered here);
			// the nearest Monday is never more than 3 days away (and there is never a tie), so it is the first Monday on or after 3 days before the actual day

			const auto _WellingtonActualDay = named_holiday{ January / 22d };
			const auto _WellingtonFrom = offset_holiday{ &_WellingtonActualDay, days{ -3 } };
			const auto _WellingtonAnniversaryDay = weekday_on_or_after_holiday{ &_WellingtonFrom, Monday }; // "observed on the Monday nearest to the actual day"

			const auto _AucklandActualDay = named_holiday{ January / 29d };
			const auto _AucklandFrom = offset_holiday{ &_AucklandActualDay, days{ -3 } };
			const auto _AucklandAnniversaryDay = weekday_on_or_after_holiday{ &_AucklandFrom, Monday }; // "observed on the Monday nearest to the actual day"


			// Wellington - national public holidays (as Pacific/New_Zealand above) and Wellington Anniversary Day
			// (the whole province is closed on that day)
			//
			// Wellington Anniversary Day - section 44(1)(k) of the Holidays Act 2003 ("the day of the anniversary of a province or the day locally observed as that day"),
			// for Wellington province (actual day 22 January), observed on the Monday nearest to the actual day
			// (https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates)

			namespace Wellington
			{

				// only the anniversary days are here (one a year, so they are in one list), the other holidays are as for National
				const auto _anniversary_days = schedule::dates
				{
					// from the Department of Labour (archived) - https://web.archive.org/web/20000916151458/http://www.nzir.dol.govt.nz:80/rights/leave/dates/1999.html
					1999y / January / 25d, // Wellington Anniversary Day
					2000y / January / 24d, // Wellington Anniversary Day
					2001y / January / 22d, // Wellington Anniversary Day
					2002y / January / 21d, // Wellington Anniversary Day

					// from the Department of Labour (archived) - https://web.archive.org/web/20051228123132/http://www.ers.dol.govt.nz/holidays_act_2003/dates/2003_5.html
					2003y / January / 20d, // Wellington Anniversary Day
					2004y / January / 19d, // Wellington Anniversary Day
					2005y / January / 24d, // Wellington Anniversary Day

					// from the Department of Labour (archived) - https://web.archive.org/web/20120101203455/http://www.dol.govt.nz/er/holidaysandleave/publicholidays/publicholidaydates/past-dates.asp
					2006y / January / 23d, // Wellington Anniversary Day
					2007y / January / 22d, // Wellington Anniversary Day
					2008y / January / 21d, // Wellington Anniversary Day
					2009y / January / 19d, // Wellington Anniversary Day

					// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
					2010y / January / 25d, // Wellington Anniversary Day
					2011y / January / 24d, // Wellington Anniversary Day
					2012y / January / 23d, // Wellington Anniversary Day
					2013y / January / 21d, // Wellington Anniversary Day
					2014y / January / 20d, // Wellington Anniversary Day
					2015y / January / 19d, // Wellington Anniversary Day
					2016y / January / 25d, // Wellington Anniversary Day
					2017y / January / 23d, // Wellington Anniversary Day
					2018y / January / 22d, // Wellington Anniversary Day
					2019y / January / 21d, // Wellington Anniversary Day
					2020y / January / 20d, // Wellington Anniversary Day
					2021y / January / 25d, // Wellington Anniversary Day
					2022y / January / 24d, // Wellington Anniversary Day
					2023y / January / 23d, // Wellington Anniversary Day
					2024y / January / 22d, // Wellington Anniversary Day
					2025y / January / 20d, // Wellington Anniversary Day

					// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
					2026y / January / 19d, // Wellington Anniversary Day
					2027y / January / 25d, // Wellington Anniversary Day
				};


				// the same for all the versions, as the anniversary day rule was the same in all the years covered
				static auto _make_anniversary_schedule() -> schedule
				{
					const auto rules = annual_holiday_storage{
						&_WellingtonAnniversaryDay, // section 44(1)(k) - always a Monday from 19 to 25 January, so never on another public holiday
					};

					return schedule{ _anniversary_days } + make_holiday_schedule(years_period{ 2028y, Epoch.get_until().year() }, rules);
				}

			}


			auto make_Wellington_calendar_versions() -> _calendar_versions
			{
				// the same versions as Pacific/New_Zealand
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_0() + National::_make_generated_schedule_0()) |
					Wellington::_make_anniversary_schedule()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_1() + National::_make_generated_schedule_1()) |
					Wellington::_make_anniversary_schedule()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_2() + National::_make_generated_schedule_2()) |
					Wellington::_make_anniversary_schedule()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_3() + National::_make_generated_schedule_2()) |
					Wellington::_make_anniversary_schedule()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2013y / April / 17d, std::move(cal1) }, // as Pacific/New_Zealand
					{ 2022y / April / 7d, std::move(cal2) }, // as Pacific/New_Zealand
					{ 2022y / September / 12d, std::move(cal3) }, // as Pacific/New_Zealand
				};
			}


			// Auckland - national public holidays (as Pacific/New_Zealand above) and Auckland Anniversary Day
			// (the whole province is closed on that day)
			//
			// Auckland Anniversary Day - section 44(1)(k) of the Holidays Act 2003 ("the day of the anniversary of a province or the day locally observed as that day"),
			// for Auckland province (actual day 29 January), observed on the Monday nearest to the actual day
			// (https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates)

			namespace Auckland
			{

				// only the anniversary days are here (one a year, so they are in one list), the other holidays are as for National
				const auto _anniversary_days = schedule::dates
				{
					// from the Department of Labour (archived) - https://web.archive.org/web/20000916151458/http://www.nzir.dol.govt.nz:80/rights/leave/dates/1999.html
					1999y / February / 1d, // Auckland Anniversary Day
					2000y / January / 31d, // Auckland Anniversary Day
					2001y / January / 29d, // Auckland Anniversary Day
					2002y / January / 28d, // Auckland Anniversary Day

					// from the Department of Labour (archived) - https://web.archive.org/web/20051228123132/http://www.ers.dol.govt.nz/holidays_act_2003/dates/2003_5.html
					2003y / January / 27d, // Auckland Anniversary Day
					2004y / January / 26d, // Auckland Anniversary Day
					2005y / January / 31d, // Auckland Anniversary Day

					// from the Department of Labour (archived) - https://web.archive.org/web/20120101203455/http://www.dol.govt.nz/er/holidaysandleave/publicholidays/publicholidaydates/past-dates.asp
					2006y / January / 30d, // Auckland Anniversary Day
					2007y / January / 29d, // Auckland Anniversary Day
					2008y / January / 28d, // Auckland Anniversary Day
					2009y / January / 26d, // Auckland Anniversary Day

					// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/previous-years-public-holidays-and-anniversary-dates
					2010y / February / 1d, // Auckland Anniversary Day
					2011y / January / 31d, // Auckland Anniversary Day
					2012y / January / 30d, // Auckland Anniversary Day
					2013y / January / 28d, // Auckland Anniversary Day
					2014y / January / 27d, // Auckland Anniversary Day
					2015y / January / 26d, // Auckland Anniversary Day
					2016y / February / 1d, // Auckland Anniversary Day
					2017y / January / 30d, // Auckland Anniversary Day
					2018y / January / 29d, // Auckland Anniversary Day
					2019y / January / 28d, // Auckland Anniversary Day
					2020y / January / 27d, // Auckland Anniversary Day
					2021y / February / 1d, // Auckland Anniversary Day
					2022y / January / 31d, // Auckland Anniversary Day
					2023y / January / 30d, // Auckland Anniversary Day
					2024y / January / 29d, // Auckland Anniversary Day
					2025y / January / 27d, // Auckland Anniversary Day

					// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
					2026y / January / 26d, // Auckland Anniversary Day
					2027y / February / 1d, // Auckland Anniversary Day
				};


				// the same for all the versions, as the anniversary day rule was the same in all the years covered
				static auto _make_anniversary_schedule() -> schedule
				{
					const auto rules = annual_holiday_storage{
						&_AucklandAnniversaryDay, // section 44(1)(k) - always a Monday from 26 January to 1 February, so never on another public holiday
					};

					return schedule{ _anniversary_days } + make_holiday_schedule(years_period{ 2028y, Epoch.get_until().year() }, rules);
				}

			}


			auto make_Auckland_calendar_versions() -> _calendar_versions
			{
				// the same versions as Pacific/New_Zealand
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_0() + National::_make_generated_schedule_0()) |
					Auckland::_make_anniversary_schedule()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_1() + National::_make_generated_schedule_1()) |
					Auckland::_make_anniversary_schedule()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_2() + National::_make_generated_schedule_2()) |
					Auckland::_make_anniversary_schedule()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					(National::_make_known_schedule_3() + National::_make_generated_schedule_2()) |
					Auckland::_make_anniversary_schedule()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2013y / April / 17d, std::move(cal1) }, // as Pacific/New_Zealand
					{ 2022y / April / 7d, std::move(cal2) }, // as Pacific/New_Zealand
					{ 2022y / September / 12d, std::move(cal3) }, // as Pacific/New_Zealand
				};
			}

		}

	}

}
