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
#include <weekend.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		namespace Switzerland
		{

			// NOTE: not yet compliant with what the schedule of a calendar of a place should contain (see static_data.h) - to be fixed later:
			// public holidays in Zurich are not moved when they fall on a weekend, so they remain public holidays (as in the generated part from 2027),
			// but the known part (1999 to 2026) is implied from SARON history (which only has business days), so holidays falling on a Saturday or Sunday
			// are missing there (e.g. 1 August 2026)

			// https://www.zuerich.com/en/inform-plan/useful-information-and-services/opening-hours-and-public-holidays/feiertage

			const auto _BerchtoldsDay = named_holiday{ January / 2d };
			const auto _LabourDay = named_holiday{ May / 1d };
			const auto _SwissNationalDay = named_holiday{ August / 1d };

			// 1999 to 2023 are implied from SARON history (which starts in 1999, so 1999 is partial and has no dates)

			const auto _2000 = schedule::dates
			{
				2000y / April / 21d, // Friday
				2000y / April / 24d, // Monday
				2000y / May / 1d, // Monday
				2000y / June / 1d, // Thursday
				2000y / June / 12d, // Monday
				2000y / August / 1d, // Tuesday
				2000y / December / 25d, // Monday
				2000y / December / 26d, // Tuesday
			};

			const auto _2001 = schedule::dates
			{
				2001y / January / 1d, // Monday
				2001y / January / 2d, // Tuesday
				2001y / April / 13d, // Friday
				2001y / April / 16d, // Monday
				2001y / May / 1d, // Tuesday
				2001y / May / 24d, // Thursday
				2001y / June / 4d, // Monday
				2001y / August / 1d, // Wednesday
				2001y / December / 25d, // Tuesday
				2001y / December / 26d, // Wednesday
			};

			const auto _2002 = schedule::dates
			{
				2002y / January / 1d, // Tuesday
				2002y / January / 2d, // Wednesday
				2002y / March / 29d, // Friday
				2002y / April / 1d, // Monday
				2002y / May / 1d, // Wednesday
				2002y / May / 9d, // Thursday
				2002y / May / 20d, // Monday
				2002y / August / 1d, // Thursday
				2002y / December / 25d, // Wednesday
				2002y / December / 26d, // Thursday
			};

			const auto _2003 = schedule::dates
			{
				2003y / January / 1d, // Wednesday
				2003y / January / 2d, // Thursday
				2003y / April / 18d, // Friday
				2003y / April / 21d, // Monday
				2003y / May / 1d, // Thursday
				2003y / May / 29d, // Thursday
				2003y / June / 9d, // Monday
				2003y / August / 1d, // Friday
				2003y / December / 25d, // Thursday
				2003y / December / 26d, // Friday
			};

			const auto _2004 = schedule::dates
			{
				2004y / January / 1d, // Thursday
				2004y / January / 2d, // Friday
				2004y / April / 9d, // Friday
				2004y / April / 12d, // Monday
				2004y / May / 20d, // Thursday
				2004y / May / 31d, // Monday
			};

			const auto _2005 = schedule::dates
			{
				2005y / March / 25d, // Friday
				2005y / March / 28d, // Monday
				2005y / May / 5d, // Thursday
				2005y / May / 16d, // Monday
				2005y / August / 1d, // Monday
				2005y / December / 26d, // Monday
			};

			const auto _2006 = schedule::dates
			{
				2006y / January / 2d, // Monday
				2006y / April / 14d, // Friday
				2006y / April / 17d, // Monday
				2006y / May / 1d, // Monday
				2006y / May / 25d, // Thursday
				2006y / June / 5d, // Monday
				2006y / August / 1d, // Tuesday
				2006y / December / 25d, // Monday
				2006y / December / 26d, // Tuesday
			};

			const auto _2007 = schedule::dates
			{
				2007y / January / 1d, // Monday
				2007y / January / 2d, // Tuesday
				2007y / April / 6d, // Friday
				2007y / April / 9d, // Monday
				2007y / May / 1d, // Tuesday
				2007y / May / 17d, // Thursday
				2007y / May / 28d, // Monday
				2007y / August / 1d, // Wednesday
				2007y / December / 25d, // Tuesday
				2007y / December / 26d, // Wednesday
			};

			const auto _2008 = schedule::dates
			{
				2008y / January / 1d, // Tuesday
				2008y / January / 2d, // Wednesday
				2008y / March / 21d, // Friday
				2008y / March / 24d, // Monday
				2008y / May / 1d, // Thursday
				2008y / May / 12d, // Monday
				2008y / August / 1d, // Friday
				2008y / December / 25d, // Thursday
				2008y / December / 26d, // Friday
			};

			const auto _2009 = schedule::dates
			{
				2009y / January / 1d, // Thursday
				2009y / January / 2d, // Friday
				2009y / April / 10d, // Friday
				2009y / April / 13d, // Monday
				2009y / May / 1d, // Friday
				2009y / May / 21d, // Thursday
				2009y / June / 1d, // Monday
				2009y / December / 25d, // Friday
			};

			const auto _2010 = schedule::dates
			{
				2010y / January / 1d, // Friday
				2010y / April / 2d, // Friday
				2010y / April / 5d, // Monday
				2010y / May / 13d, // Thursday
				2010y / May / 24d, // Monday
			};

			const auto _2011 = schedule::dates
			{
				2011y / April / 22d, // Friday
				2011y / April / 25d, // Monday
				2011y / June / 2d, // Thursday
				2011y / June / 13d, // Monday
				2011y / August / 1d, // Monday
				2011y / December / 26d, // Monday
			};

			const auto _2012 = schedule::dates
			{
				2012y / January / 2d, // Monday
				2012y / April / 6d, // Friday
				2012y / April / 9d, // Monday
				2012y / May / 1d, // Tuesday
				2012y / May / 17d, // Thursday
				2012y / May / 28d, // Monday
				2012y / August / 1d, // Wednesday
				2012y / December / 25d, // Tuesday
				2012y / December / 26d, // Wednesday
			};

			const auto _2013 = schedule::dates
			{
				2013y / January / 1d, // Tuesday
				2013y / January / 2d, // Wednesday
				2013y / March / 29d, // Friday
				2013y / April / 1d, // Monday
				2013y / May / 1d, // Wednesday
				2013y / May / 9d, // Thursday
				2013y / May / 20d, // Monday
				2013y / August / 1d, // Thursday
				2013y / December / 25d, // Wednesday
				2013y / December / 26d, // Thursday
			};

			const auto _2014 = schedule::dates
			{
				2014y / January / 1d, // Wednesday
				2014y / January / 2d, // Thursday
				2014y / April / 18d, // Friday
				2014y / April / 21d, // Monday
				2014y / May / 1d, // Thursday
				2014y / May / 29d, // Thursday
				2014y / June / 9d, // Monday
				2014y / August / 1d, // Friday
				2014y / December / 25d, // Thursday
				2014y / December / 26d, // Friday
			};

			const auto _2015 = schedule::dates
			{
				2015y / January / 1d, // Thursday
				2015y / January / 2d, // Friday
				2015y / April / 3d, // Friday
				2015y / April / 6d, // Monday
				2015y / May / 1d, // Friday
				2015y / May / 14d, // Thursday
				2015y / May / 25d, // Monday
				2015y / December / 25d, // Friday
			};

			const auto _2016 = schedule::dates
			{
				2016y / January / 1d, // Friday
				2016y / March / 25d, // Friday
				2016y / March / 28d, // Monday
				2016y / May / 5d, // Thursday
				2016y / May / 16d, // Monday
				2016y / August / 1d, // Monday
				2016y / December / 26d, // Monday
			};

			const auto _2017 = schedule::dates
			{
				2017y / January / 2d, // Monday
				2017y / April / 14d, // Friday
				2017y / April / 17d, // Monday
				2017y / May / 1d, // Monday
				2017y / May / 25d, // Thursday
				2017y / June / 5d, // Monday
				2017y / August / 1d, // Tuesday
				2017y / December / 25d, // Monday
				2017y / December / 26d, // Tuesday
			};

			const auto _2018 = schedule::dates
			{
				2018y / January / 1d, // Monday
				2018y / January / 2d, // Tuesday
				2018y / March / 30d, // Friday
				2018y / April / 2d, // Monday
				2018y / May / 1d, // Tuesday
				2018y / May / 10d, // Thursday
				2018y / May / 21d, // Monday
				2018y / August / 1d, // Wednesday
				2018y / December / 25d, // Tuesday
				2018y / December / 26d, // Wednesday
			};

			const auto _2019 = schedule::dates
			{
				2019y / January / 1d, // Tuesday
				2019y / January / 2d, // Wednesday
				2019y / April / 19d, // Friday
				2019y / April / 22d, // Monday
				2019y / May / 1d, // Wednesday
				2019y / May / 30d, // Thursday
				2019y / June / 10d, // Monday
				2019y / August / 1d, // Thursday
				2019y / December / 25d, // Wednesday
				2019y / December / 26d, // Thursday
			};

			const auto _2020 = schedule::dates
			{
				2020y / January / 1d, // Wednesday
				2020y / January / 2d, // Thursday
				2020y / April / 10d, // Friday
				2020y / April / 13d, // Monday
				2020y / May / 1d, // Friday
				2020y / May / 21d, // Thursday
				2020y / June / 1d, // Monday
				2020y / December / 25d, // Friday
			};

			const auto _2021 = schedule::dates
			{
				2021y / January / 1d, // Friday
				2021y / April / 2d, // Friday
				2021y / April / 5d, // Monday
				2021y / May / 13d, // Thursday
				2021y / May / 24d, // Monday
			};

			const auto _2022 = schedule::dates
			{
				2022y / April / 15d, // Friday
				2022y / April / 18d, // Monday
				2022y / May / 26d, // Thursday
				2022y / June / 6d, // Monday
				2022y / August / 1d, // Monday
				2022y / December / 26d, // Monday
			};

			const auto _2023 = schedule::dates
			{
				2023y / January / 2d, // Monday
				2023y / April / 7d, // Friday
				2023y / April / 10d, // Monday
				2023y / May / 1d, // Monday
				2023y / May / 18d, // Thursday
				2023y / May / 29d, // Monday
				2023y / August / 1d, // Tuesday
				2023y / December / 25d, // Monday
				2023y / December / 26d, // Tuesday
			};

			const auto _2024 = schedule::dates
			{
				2024y / January / 1d, // New Year's Day
				2024y / January / 2d, // Berchtholdstag
				2024y / March / 29d, // Good Friday
				2024y / April / 1d, // Easter Monday
				2024y / May / 1d, // Labour Day
				2024y / May / 9d, // Ascension Day
				2024y / May / 20d, // Whitmonday
				2024y / August / 1d, // National Day
//				2024y / December / 24d, // Christmas Eve
				2024y / December / 25d, // Christmas
				2024y / December / 26d, // St. Stephen's Day
//				2024y / December / 31d, // New Year's Eve
			};

			const auto _2025 = schedule::dates
			{
				2025y / January / 1d, // New Year's Day
				2025y / January / 2d, // Berchtholdstag
				2025y / April / 18d, // Good Friday
				2025y / April / 21d, // Easter Monday
				2025y / May / 1d, // Labour Day
				2025y / May / 29d, // Ascension Day
				2025y / June / 9d, // Whitmonday
				2025y / August / 1d, // National Day
//				2025y / December / 24d, // Christmas Eve
				2025y / December / 25d, // Christmas
				2025y / December / 26d, // St. Stephen's Day
//				2025y / December / 31d, // New Year's Eve
			};

			const auto _2026 = schedule::dates
			{
				2026y / January / 1d, // New Year's Day
				2026y / January / 2d, // Berchtholdstag
				2026y / April / 3d, // Good Friday
				2026y / April / 6d, // Easter Monday
				2026y / May / 1d, // Labour Day
				2026y / May / 14d, // Ascension Day
				2026y / May / 25d, // Whitmonday
//				2026y / December / 24d, // Christmas Eve
				2026y / December / 25d, // Christmas
//				2026y / December / 31d, // New Year's Eve
			};


			static auto _make_known_schedule_0() -> schedule
			{
				const auto _1999 = schedule{
					days_period{ 1999y / FirstDayOfJanuary, 1999y / LastDayOfDecember },
					schedule::dates{}
				}; // no dates, so it can not be in _make_known_schedule below

				return _1999 + _make_known_schedule({
					_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
					_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
					_2020, _2021, _2022, _2023, _2024, _2025, _2026,
				});
			}

			static auto _make_generated_schedule_0() -> schedule
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_BerchtoldsDay,
					&GoodFriday,
					&EasterMonday,
					// Sechseläuten (afternoon only)
					&_LabourDay,
					&AscensionDay,
					&WhitMonday,
					&_SwissNationalDay,
					// Knabenschiessen (afternoon only)
					&ChristmasDay,
					&BoxingDay, // St.Stephen’s Day
					// &NewYearsEve // Most businesses in Zurich are open on New Year’s Eve but usually shut between 4 PM and 6 PM.
				};

				return make_holiday_schedule(
					util::years_period{ 2027y, Epoch.get_until().year() },
					rules
				);
			}


			// from https://www.six-group.com/en/market-data/news-tools/trading-currency-holiday-calendar.html#/
			// (could be incorrect as it lists ChristmasEve and NewYearsEve as holidays, which might be exchange holidays, but not Zurich holidays)
			auto make_Zurich_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0() +
					_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}