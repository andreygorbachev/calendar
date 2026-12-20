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
#include "victoria_day_holiday.h"
#include "makers.h"

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <business_day_adjusters.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		namespace Canada
		{

			// NOTE: not yet compliant with what the schedule of a calendar of a place should contain (see static_data.h) - to be decided and fixed later:
			// these calendars (Canada, Ontario and Quebec) look like the closing days of the Bank of Canada / financial markets rather than public holidays by law
			// - Canada: holidays falling on a weekend are moved to the following Monday (e.g. 3 July 2023 is included, Saturday 1 July 2023 - Canada Day - is not),
			//   except Remembrance Day (Saturday 11 November 2023 is included, with no Monday), while by law (Holidays Act, Interpretation Act) the holiday stays on its day
			//   (Canada Day only moves to 2 July when 1 July is a Sunday), and any day off in lieu is an employment matter
			// - Ontario: includes Remembrance Day and the Civic Holiday, which are not public holidays under Ontario law (Employment Standards Act, 2000)
			// - Quebec: Saint-Jean-Baptiste Day is kept on Saturday 24 June 2023 (by law it moves only from a Sunday, to 25 June), but the federal holidays are as for Canada above
			// so either they should be treated (and named) as financial market calendars, or rebuilt to follow federal and provincial law


			// from Wikipedia
			const auto _CanadaDay = named_holiday{ July / 1d }; // celebrates the anniversary of Canadian Confederation which occurred on July 1, 1867
			const auto _LabourDay = weekday_indexed_holiday{ September / Monday[1] }; // occurs on the first Monday in September
			const auto _NDTR = named_holiday{ September / 30d }; // National Day for Truth and Reconciliation // day of memorial to recognize the atrocities and multi-generational effects of the Canadian Indian residential school system
			const auto _ThanksgivingDay = weekday_indexed_holiday{ October / Monday[2] }; // held on the second Monday in October
			const auto _RemembranceDay = named_holiday{ November / 11d }; // is observed on 11 November to recall the end of First World War hostilities


			namespace Federal // should it be called National? (like in https://www.bankofcanada.ca/press/upcoming-events/bank-of-canada-holiday-schedule/)
			{

				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{
					2023y / January / 2d, // New Year
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 22d, // Victoria Day
					2023y / July / 3d, // Canada Day
					2023y / September / 4d, // Labour Day
					2023y / October / 2d, // National Day for Truth and Reconciliation
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 11d, // Remembrance Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day

					2024y / January / 1d, // New Year
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // National Day for Truth and Reconciliation
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day

					2025y / January / 1d, // New Year // Nationwide statutory holiday
					2025y / April / 18d, // Good Friday // Nationwide statutory holiday
					2025y / April / 21d, // Easter Monday // Federal statutory holiday, also observed in some provinces // this one is not 100% clear to me from https://en.wikipedia.org/wiki/Public_holidays_in_Canada
					2025y / May / 19d, // Victoria Day // Federal statutory holiday, also observed in some provinces
					2025y / July / 1d, // Canada Day // Nationwide statutory holiday
					2025y / September / 1d, // Labour Day // Nationwide statutory holiday
					2025y / September / 30d, // National Day for Truth and Reconciliation // Federal statutory holiday, also observed in some provinces
					2025y / October / 13d, // Thanksgiving Day // Federal statutory holiday, also observed in some provinces
					2025y / November / 11d, // Remembrance Day // Federal statutory holiday, also observed in some provinces
					2025y / December / 25d, // Christmas Day // Nationwide statutory holiday
					2025y / December / 26d, // Boxing Day // Federal statutory holiday, also observed in some provinces

					2026y / January / 1d, // New Year
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // National Day for Truth and Reconciliation
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (observed) // https://www.bankofcanada.ca/2026/12/boxing-day-2/
					};

					return schedule{
//						days_period{ Epoch.get_from(), 2030y / LastDayOfDecember },
						days_period{ 2023y / FirstDayOfJanuary, 2026y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_generated_schedule_part0() -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay,
						&_CanadaDay,
						&_LabourDay,
						&_NDTR,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
						&BoxingDay
					};

					const auto s = make_holiday_schedule(
						util::years_period{ 2027y, Epoch.get_until().year() },
						rules
					);

					// setup a calendar for the generated part only (to do substitution for the generated dates)
					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Following);

					return cal.get_schedule();
				}

			}


			namespace Ontario // should it be Toronto? (capital, ISDA business centre, tzdata zone)
			{

				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{
					2023y / August / 7d, // Civic Holiday

					2024y / August / 5d, // Civic Holiday

					2025y / August / 4d, // Civic Holiday

					2026y / August / 3d, // Civic Holiday

					2027y / August / 2d, // Civic Holiday // https://www.bankofcanada.ca/2027/08/civic-holiday/
					};

					return schedule{
//						days_period{ Epoch.get_from(), 2030y / LastDayOfDecember },
						days_period{ 2023y / FirstDayOfJanuary, 2027y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				// no generated part yet

			}


			namespace Quebec // should it be Montreal (ISDA business centre, tzdata link) or Quebec City (capital)?
			{

				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{
					2023y / June / 24d, // Saint-Jean-Baptiste Day // not clear if this should move from Saturday to Monday?

					2024y / June / 24d, // Saint-Jean-Baptiste Day

					2025y / June / 24d, // Saint-Jean-Baptiste Day

					2026y / June / 24d, // Saint-Jean-Baptiste Day
					};

					return schedule{
//						days_period{ Epoch.get_from(), 2030y / LastDayOfDecember },
						days_period{ 2023y / FirstDayOfJanuary, 2026y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				// no generated part yet

			}



			static auto _make_Federal_calendar() -> calendar
			{
				return calendar{
					SaturdaySundayWeekend,
					Federal::_make_known_schedule_part0() +
					Federal::_make_generated_schedule_part0()
				};
			}


			auto make_Federal_calendar_versions() -> _calendar_versions
			{
				auto cal0 = _make_Federal_calendar();

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// federal and Ontario holidays
			// (note that | gives the intersection of the periods, so the calendar ends with the Ontario known part, in 2027 for now)
			auto make_Ontario_calendar_versions() -> _calendar_versions
			{
				auto cal0 =
					_make_Federal_calendar() |
					calendar{ SaturdaySundayWeekend, Ontario::_make_known_schedule_part0() };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// federal and Quebec holidays
			// (note that | gives the intersection of the periods, so the calendar ends with the Quebec known part, in 2026 for now)
			auto make_Quebec_calendar_versions() -> _calendar_versions
			{
				auto cal0 =
					_make_Federal_calendar() |
					calendar{ SaturdaySundayWeekend, Quebec::_make_known_schedule_part0() };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
