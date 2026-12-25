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
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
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

		namespace Switzerland
		{

			namespace Zurich // the canton of Zurich (named by its capital, a tzdata zone) - public holidays in Switzerland are set by the cantons (apart from August 1)
			{

				// from Ruhetags- und Ladenöffnungsgesetz (LS 822.4, the Act on Public Rest Days and Shop Opening Hours, June 26, 2000), section 1, paragraph 1
				// (https://www.zh.ch/de/politik-staat/gesetze-beschluesse/gesetzessammlung/zhlex-ls/erlass-822_4-2000_06_26-2004_05_01-045.html,
				// retrieved on December 25, 2026: the version in force since May 1, 2004 is the current one, so a single version covers the Epoch) -
				// « Öffentliche Ruhetage sind » (public rest days are): a. Sonntage (Sundays), b. Neujahrstag (New Year's Day), Karfreitag (Good Friday),
				// Ostermontag (Easter Monday), 1. Mai (Labour Day), Auffahrtstag (Ascension Day), Pfingstmontag (Whit Monday), 1. August (Swiss National Day),
				// Weihnachtstag (Christmas Day) and Stephanstag (26. Dezember) (St. Stephen's Day)
				//
				// - a day which falls on a Saturday or a Sunday is not moved
				// - Berchtoldstag (January 2) is not in the Act, so it is not here, although the banks are closed on it (see CHZU in fin-calendar)
				// - Sechseläuten and Knabenschiessen (Monday afternoons in the city of Zurich) are not in the Act either
				// - paragraph 2 also names the high holidays (hohe Feiertage), with more restrictions: the ones which are not in the list above are always on a Sunday
				//   (Ostersonntag, Pfingstsonntag and Eidgenössischer Bettag), so they are not here

				const auto _LabourDay = named_holiday{ May / 1d }; // 1. Mai
				const auto _SwissNationalDay = named_holiday{ August / 1d }; // 1. August

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // Neujahrstag
						&GoodFriday, // Karfreitag
						&EasterMonday, // Ostermontag
						&_LabourDay,
						&AscensionDay, // Auffahrtstag
						&WhitMonday, // Pfingstmontag
						&_SwissNationalDay,
						&ChristmasDay, // Weihnachtstag
						&BoxingDay // Stephanstag
					};

					return make_holiday_schedule(period, rules);
				}

			}



			// the public holidays of the canton of Zurich by law (see Zurich above), from 2012
			auto make_Zurich_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Zurich::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
