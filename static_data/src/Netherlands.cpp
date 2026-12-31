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

		namespace Netherlands
		{

			namespace Amsterdam // the Netherlands (the country, named by its capital, a tzdata zone - Amsterdam adds no holidays of its own by law)
			{

				// from Algemene termijnenwet (BWBR0002448, the General Time Limits Act), article 3 (https://wetten.overheid.nl/BWBR0002448/, retrieved on December 31, 2026,
				// the version in force since October 10, 2010): « Algemeen erkende feestdagen in de zin van deze wet zijn: de Nieuwjaarsdag, de Christelijke tweede Paas- en Pinksterdag,
				// de beide Kerstdagen, de Hemelvaartsdag, de dag waarop de verjaardag van de Koning wordt gevierd en de vijfde mei » (the generally recognised holidays are:
				// New Year's Day, Easter Monday and Whit Monday, Christmas Day and Boxing Day, Ascension Day, the day on which the King's birthday is celebrated and May 5)
				// and « Voor de toepassing van deze wet wordt de Goede Vrijdag met de in het vorige lid genoemde dagen gelijkgesteld » (Good Friday is treated as one of them)
				// (the list of each year: https://www.rijksoverheid.nl/onderwerpen/arbeidsovereenkomst-en-cao/vraag-en-antwoord/officiele-feestdagen, checked against
				// this calendar for 2027 and 2028 on December 31, 2026)
				//
				// - the Netherlands has no other law of public holidays: the Act is about time limits, but its list is the one in use (e.g. in collective agreements);
				//   no law gives a day off on them (whether a holiday is a day off is up to a collective agreement or the employment contract)
				// - Liberation Day (May 5) is here every year, as in the Act, although many collective agreements give a day off only every five years (2015, 2020, 2025, ...)
				// - Easter Day and Whit Sunday are not here, as the Act does not name them (they are always on a Sunday), although rijksoverheid.nl lists them
				// - the days which a royal decree treats as holidays for the Act (article 3, paragraph 3: e.g. the Fridays after Ascension Day, when the government offices are closed,
				//   such as May 15, 2026 by the decree of July 1, 2025, https://zoek.officielebekendmakingen.nl/stcrt-2025-24713.pdf) are not public holidays, so they are not here
				// - no holiday is moved to a working day: a holiday on a Saturday or a Sunday stays where it is
				//
				// the King's birthday (Queen's Day before 2014):
				// - Koninginnedag (Queen's Day) on April 30, or on April 29 when April 30 is a Sunday, by the royal decree of April 24, 1980, nr. 11
				// - Koningsdag (King's Day) on April 27 from January 1, 2014, or on April 26 when April 27 is a Sunday, by the decree of January 30, 2013, nr. 13.000173
				//   (https://zoek.officielebekendmakingen.nl/stcrt-2013-4075.pdf, published again in Staatscourant 2013 nr. 4075, February 19, 2013), which revoked the decree of 1980;
				//   announced on January 28, 2013 (https://www.royal-house.nl/latest/news/2013/1/28/kings-day-on-27-april-from-2014), the day of the announcement of the abdication
				//   (so April 30, 2013, the day of the abdication and the inauguration, was the last Queen's Day)

				// the day, or the day before when it is a Sunday (e.g. King's Day)
				class _sunday_preceding_holiday final : public annual_holiday
				{

				public:

					explicit constexpr _sunday_preceding_holiday(month_day md) noexcept : _md{ md } {}

				private:

					constexpr auto _make_holiday(const year& y) const noexcept -> year_month_day final
					{
						const auto d = sys_days{ y / _md };
						return year_month_day{ weekday{ d } == Sunday ? d - days{ 1 } : d };
					}

				private:

					month_day _md;

				};

				constexpr auto _QueensDay = _sunday_preceding_holiday{ April / 30d }; // Koninginnedag
				constexpr auto _KingsDay = _sunday_preceding_holiday{ April / 27d }; // Koningsdag
				constexpr auto _LiberationDay = named_holiday{ May / 5d }; // de vijfde mei (Bevrijdingsdag)

				static auto _make_generated_schedule(util::years_period period, const annual_holiday* kings_birthday) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // Nieuwjaarsdag
						&GoodFriday, // Goede Vrijdag
						&EasterMonday, // tweede Paasdag
						kings_birthday,
						&_LiberationDay,
						&AscensionDay, // Hemelvaartsdag
						&WhitMonday, // tweede Pinksterdag
						&ChristmasDay, // eerste Kerstdag
						&BoxingDay // tweede Kerstdag
					};

					return make_holiday_schedule(period, rules);
				}

				// 0 - with Queen's Day
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					return _make_generated_schedule(period, &_QueensDay);
				}

				// 1 - with King's Day (from 2014)
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					return _make_generated_schedule(period, &_KingsDay);
				}

			}


			// the Netherlands' public holidays by law (the Algemene termijnenwet, see Amsterdam above), from 2012
			auto make_Amsterdam_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Amsterdam::_make_generated_schedule_0(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Amsterdam::_make_generated_schedule_0(util::years_period{ Epoch.get_from().year(), 2013y }) +
					Amsterdam::_make_generated_schedule_1(util::years_period{ 2014y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2013y / January / 28d, std::move(cal1) }, // King's Day announced
				};
			}

		}

	}

}
