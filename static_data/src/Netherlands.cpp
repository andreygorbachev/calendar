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
#include "sunday_to_saturday_holiday.h"

#include <known_schedule.h>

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

		using _registry::make_known_schedule;


		namespace Netherlands
		{

			namespace Amsterdam // the Netherlands (the country, named by its capital, a tzdata zone - Amsterdam adds no holidays of its own by law)
			{

				// from Algemene termijnenwet (BWBR0002448, the General Time Limits Act), article 3 (https://wetten.overheid.nl/BWBR0002448/, retrieved on December 31, 2026,
				// the version in force since October 10, 2010): « Algemeen erkende feestdagen in de zin van deze wet zijn: de Nieuwjaarsdag, de Christelijke tweede Paas- en Pinksterdag,
				// de beide Kerstdagen, de Hemelvaartsdag, de dag waarop de verjaardag van de Koning wordt gevierd en de vijfde mei » (the generally recognised holidays are:
				// New Year's Day, Easter Monday and Whit Monday, Christmas Day and Boxing Day, Ascension Day, the day on which the King's birthday is celebrated and May 5)
				// and « Voor de toepassing van deze wet wordt de Goede Vrijdag met de in het vorige lid genoemde dagen gelijkgesteld » (Good Friday is treated as one of them)
				//
				// the lists of each year: rijksoverheid.nl (the government), which has a page with the official holidays (officiële feestdagen) of the current year and the next one
				// (from 2017 only the dates, before that the rules of the fixed days and the dates of Easter, Ascension Day and Pentecost for 2 or 3 years);
				// all the years published so far are here as the known dates (2012 to 2028), from the page and its captures by the Internet Archive (all retrieved on December 31, 2026):
				// A - January 27, 2012 (2012 to 2014): https://web.archive.org/web/20120127082014/http://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/welke-feestdagen-kent-nederland-en-wanneer-worden-ze-gevierd.html
				// B - January 21, 2013 (2013 to 2015), before King's Day was announced: https://web.archive.org/web/20130121103830/http://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/welke-feestdagen-kent-nederland-en-wanneer-worden-ze-gevierd.html
				// C - February 8, 2014 (2014 to 2016), with King's Day: https://web.archive.org/web/20140208053904/http://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/welke-feestdagen-kent-nederland-en-wanneer-worden-ze-gevierd.html
				// D - February 11, 2015 (2015 and 2016): https://web.archive.org/web/20150211072731/http://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/welke-feestdagen-kent-nederland-en-wanneer-worden-ze-gevierd.html
				// E - February 4, 2017 (2016 and 2017): https://web.archive.org/web/20170204125402/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// F - July 7, 2017 (2017 and 2018): https://web.archive.org/web/20170707045621/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// G - July 22, 2019 (2019): https://web.archive.org/web/20190722034915/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// H - November 7, 2020 (2020 and 2021): https://web.archive.org/web/20201107192906/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// I - January 17, 2022 (2022): https://web.archive.org/web/20220117072412/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// J - November 23, 2023 (2023 and 2024): https://web.archive.org/web/20231123201018/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// K - October 11, 2025 (2025 and 2026): https://web.archive.org/web/20251011072639/https://www.rijksoverheid.nl/onderwerpen/schoolvakanties/vraag-en-antwoord/officiele-feestdagen
				// the current page (2027 and 2028): https://www.rijksoverheid.nl/onderwerpen/arbeidsovereenkomst-en-cao/vraag-en-antwoord/officiele-feestdagen
				//
				// - the Netherlands has no other law of public holidays: the Act is about time limits, but its list is the one in use (e.g. in collective agreements);
				//   no law gives a day off on them (whether a holiday is a day off is up to a collective agreement or the employment contract)
				// - Liberation Day (May 5) is here every year, as in the Act, although many collective agreements give a day off only every five years (2015, 2020, 2025, ...)
				// - Easter Day and Whit Sunday are here, as rijksoverheid.nl lists them (eerste Paasdag and eerste Pinksterdag), although the Act does not name them (they are always on a Sunday)
				// - in 2016 Liberation Day and Ascension Day were on the same day (May 5)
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
				//
				// each announcement makes a new version of the calendar (0 is before any of them, see static_data.h):
				// 1 - King's Day (_2014b) - announced on January 28, 2013
				//
				// the known schedule of a version has the years published before the next version came (A and B for 0) or all of them for the latest version,
				// and the later years are generated; a year which has different lists in the known schedules of different versions has a list for each of them (a, then b)

				const auto _2012 = schedule::dates
				{
					// from A
					2012y / January / 1d, // Nieuwjaarsdag
					2012y / April / 6d, // Goede Vrijdag
					2012y / April / 8d, // eerste Paasdag
					2012y / April / 9d, // tweede Paasdag
					2012y / April / 30d, // Koninginnedag
					2012y / May / 5d, // Bevrijdingsdag
					2012y / May / 17d, // Hemelvaartsdag
					2012y / May / 27d, // eerste Pinksterdag
					2012y / May / 28d, // tweede Pinksterdag
					2012y / December / 25d, // eerste Kerstdag
					2012y / December / 26d, // tweede Kerstdag
				};

				const auto _2013 = schedule::dates
				{
					// from A, B
					2013y / January / 1d, // Nieuwjaarsdag
					2013y / March / 29d, // Goede Vrijdag
					2013y / March / 31d, // eerste Paasdag
					2013y / April / 1d, // tweede Paasdag
					2013y / April / 30d, // Koninginnedag
					2013y / May / 5d, // Bevrijdingsdag
					2013y / May / 9d, // Hemelvaartsdag
					2013y / May / 19d, // eerste Pinksterdag
					2013y / May / 20d, // tweede Pinksterdag
					2013y / December / 25d, // eerste Kerstdag
					2013y / December / 26d, // tweede Kerstdag
				};

				const auto _2014a = schedule::dates
				{
					// from A, B, with Queen's Day by the rule on the page
					2014y / January / 1d, // Nieuwjaarsdag
					2014y / April / 18d, // Goede Vrijdag
					2014y / April / 20d, // eerste Paasdag
					2014y / April / 21d, // tweede Paasdag
					2014y / April / 30d, // Koninginnedag
					2014y / May / 5d, // Bevrijdingsdag
					2014y / May / 29d, // Hemelvaartsdag
					2014y / June / 8d, // eerste Pinksterdag
					2014y / June / 9d, // tweede Pinksterdag
					2014y / December / 25d, // eerste Kerstdag
					2014y / December / 26d, // tweede Kerstdag
				};

				const auto _2014b = schedule::dates
				{
					// from C
					2014y / January / 1d, // Nieuwjaarsdag
					2014y / April / 18d, // Goede Vrijdag
					2014y / April / 20d, // eerste Paasdag
					2014y / April / 21d, // tweede Paasdag
					2014y / April / 26d, // Koningsdag
					2014y / May / 5d, // Bevrijdingsdag
					2014y / May / 29d, // Hemelvaartsdag
					2014y / June / 8d, // eerste Pinksterdag
					2014y / June / 9d, // tweede Pinksterdag
					2014y / December / 25d, // eerste Kerstdag
					2014y / December / 26d, // tweede Kerstdag
				};

				const auto _2015a = schedule::dates
				{
					// from B, with Queen's Day by the rule on the page
					2015y / January / 1d, // Nieuwjaarsdag
					2015y / April / 3d, // Goede Vrijdag
					2015y / April / 5d, // eerste Paasdag
					2015y / April / 6d, // tweede Paasdag
					2015y / April / 30d, // Koninginnedag
					2015y / May / 5d, // Bevrijdingsdag
					2015y / May / 14d, // Hemelvaartsdag
					2015y / May / 24d, // eerste Pinksterdag
					2015y / May / 25d, // tweede Pinksterdag
					2015y / December / 25d, // eerste Kerstdag
					2015y / December / 26d, // tweede Kerstdag
				};

				const auto _2015b = schedule::dates
				{
					// from C, D
					2015y / January / 1d, // Nieuwjaarsdag
					2015y / April / 3d, // Goede Vrijdag
					2015y / April / 5d, // eerste Paasdag
					2015y / April / 6d, // tweede Paasdag
					2015y / April / 27d, // Koningsdag
					2015y / May / 5d, // Bevrijdingsdag
					2015y / May / 14d, // Hemelvaartsdag
					2015y / May / 24d, // eerste Pinksterdag
					2015y / May / 25d, // tweede Pinksterdag
					2015y / December / 25d, // eerste Kerstdag
					2015y / December / 26d, // tweede Kerstdag
				};

				const auto _2016 = schedule::dates
				{
					// from C, D, E
					2016y / January / 1d, // Nieuwjaarsdag
					2016y / March / 25d, // Goede Vrijdag
					2016y / March / 27d, // eerste Paasdag
					2016y / March / 28d, // tweede Paasdag
					2016y / April / 27d, // Koningsdag
					2016y / May / 5d, // Bevrijdingsdag and Hemelvaartsdag
					2016y / May / 15d, // eerste Pinksterdag
					2016y / May / 16d, // tweede Pinksterdag
					2016y / December / 25d, // eerste Kerstdag
					2016y / December / 26d, // tweede Kerstdag
				};

				const auto _2017 = schedule::dates
				{
					// from E, F
					2017y / January / 1d, // Nieuwjaarsdag
					2017y / April / 14d, // Goede Vrijdag
					2017y / April / 16d, // eerste Paasdag
					2017y / April / 17d, // tweede Paasdag
					2017y / April / 27d, // Koningsdag
					2017y / May / 5d, // Bevrijdingsdag
					2017y / May / 25d, // Hemelvaartsdag
					2017y / June / 4d, // eerste Pinksterdag
					2017y / June / 5d, // tweede Pinksterdag
					2017y / December / 25d, // eerste Kerstdag
					2017y / December / 26d, // tweede Kerstdag
				};

				const auto _2018 = schedule::dates
				{
					// from F
					2018y / January / 1d, // Nieuwjaarsdag
					2018y / March / 30d, // Goede Vrijdag
					2018y / April / 1d, // eerste Paasdag
					2018y / April / 2d, // tweede Paasdag
					2018y / April / 27d, // Koningsdag
					2018y / May / 5d, // Bevrijdingsdag
					2018y / May / 10d, // Hemelvaartsdag
					2018y / May / 20d, // eerste Pinksterdag
					2018y / May / 21d, // tweede Pinksterdag
					2018y / December / 25d, // eerste Kerstdag
					2018y / December / 26d, // tweede Kerstdag
				};

				const auto _2019 = schedule::dates
				{
					// from G
					2019y / January / 1d, // Nieuwjaarsdag
					2019y / April / 19d, // Goede Vrijdag
					2019y / April / 21d, // eerste Paasdag
					2019y / April / 22d, // tweede Paasdag
					2019y / April / 27d, // Koningsdag
					2019y / May / 5d, // Bevrijdingsdag
					2019y / May / 30d, // Hemelvaartsdag
					2019y / June / 9d, // eerste Pinksterdag
					2019y / June / 10d, // tweede Pinksterdag
					2019y / December / 25d, // eerste Kerstdag
					2019y / December / 26d, // tweede Kerstdag
				};

				const auto _2020 = schedule::dates
				{
					// from H
					2020y / January / 1d, // Nieuwjaarsdag
					2020y / April / 10d, // Goede Vrijdag
					2020y / April / 12d, // eerste Paasdag
					2020y / April / 13d, // tweede Paasdag
					2020y / April / 27d, // Koningsdag
					2020y / May / 5d, // Bevrijdingsdag
					2020y / May / 21d, // Hemelvaartsdag
					2020y / May / 31d, // eerste Pinksterdag
					2020y / June / 1d, // tweede Pinksterdag
					2020y / December / 25d, // eerste Kerstdag
					2020y / December / 26d, // tweede Kerstdag
				};

				const auto _2021 = schedule::dates
				{
					// from H
					2021y / January / 1d, // Nieuwjaarsdag
					2021y / April / 2d, // Goede Vrijdag
					2021y / April / 4d, // eerste Paasdag
					2021y / April / 5d, // tweede Paasdag
					2021y / April / 27d, // Koningsdag
					2021y / May / 5d, // Bevrijdingsdag
					2021y / May / 13d, // Hemelvaartsdag
					2021y / May / 23d, // eerste Pinksterdag
					2021y / May / 24d, // tweede Pinksterdag
					2021y / December / 25d, // eerste Kerstdag
					2021y / December / 26d, // tweede Kerstdag
				};

				const auto _2022 = schedule::dates
				{
					// from I
					2022y / January / 1d, // Nieuwjaarsdag
					2022y / April / 15d, // Goede Vrijdag
					2022y / April / 17d, // eerste Paasdag
					2022y / April / 18d, // tweede Paasdag
					2022y / April / 27d, // Koningsdag
					2022y / May / 5d, // Bevrijdingsdag
					2022y / May / 26d, // Hemelvaartsdag
					2022y / June / 5d, // eerste Pinksterdag
					2022y / June / 6d, // tweede Pinksterdag
					2022y / December / 25d, // eerste Kerstdag
					2022y / December / 26d, // tweede Kerstdag
				};

				const auto _2023 = schedule::dates
				{
					// from J
					2023y / January / 1d, // Nieuwjaarsdag
					2023y / April / 7d, // Goede Vrijdag
					2023y / April / 9d, // eerste Paasdag
					2023y / April / 10d, // tweede Paasdag
					2023y / April / 27d, // Koningsdag
					2023y / May / 5d, // Bevrijdingsdag
					2023y / May / 18d, // Hemelvaartsdag
					2023y / May / 28d, // eerste Pinksterdag
					2023y / May / 29d, // tweede Pinksterdag
					2023y / December / 25d, // eerste Kerstdag
					2023y / December / 26d, // tweede Kerstdag
				};

				const auto _2024 = schedule::dates
				{
					// from J
					2024y / January / 1d, // Nieuwjaarsdag
					2024y / March / 29d, // Goede Vrijdag
					2024y / March / 31d, // eerste Paasdag
					2024y / April / 1d, // tweede Paasdag
					2024y / April / 27d, // Koningsdag
					2024y / May / 5d, // Bevrijdingsdag
					2024y / May / 9d, // Hemelvaartsdag
					2024y / May / 19d, // eerste Pinksterdag
					2024y / May / 20d, // tweede Pinksterdag
					2024y / December / 25d, // eerste Kerstdag
					2024y / December / 26d, // tweede Kerstdag
				};

				const auto _2025 = schedule::dates
				{
					// from K
					2025y / January / 1d, // Nieuwjaarsdag
					2025y / April / 18d, // Goede Vrijdag
					2025y / April / 20d, // eerste Paasdag
					2025y / April / 21d, // tweede Paasdag
					2025y / April / 26d, // Koningsdag
					2025y / May / 5d, // Bevrijdingsdag
					2025y / May / 29d, // Hemelvaartsdag
					2025y / June / 8d, // eerste Pinksterdag
					2025y / June / 9d, // tweede Pinksterdag
					2025y / December / 25d, // eerste Kerstdag
					2025y / December / 26d, // tweede Kerstdag
				};

				const auto _2026 = schedule::dates
				{
					// from K, and the current page
					2026y / January / 1d, // Nieuwjaarsdag
					2026y / April / 3d, // Goede Vrijdag
					2026y / April / 5d, // eerste Paasdag
					2026y / April / 6d, // tweede Paasdag
					2026y / April / 27d, // Koningsdag
					2026y / May / 5d, // Bevrijdingsdag
					2026y / May / 14d, // Hemelvaartsdag
					2026y / May / 24d, // eerste Pinksterdag
					2026y / May / 25d, // tweede Pinksterdag
					2026y / December / 25d, // eerste Kerstdag
					2026y / December / 26d, // tweede Kerstdag
				};

				const auto _2027 = schedule::dates
				{
					// from the current page
					2027y / January / 1d, // Nieuwjaarsdag
					2027y / March / 26d, // Goede Vrijdag
					2027y / March / 28d, // eerste Paasdag
					2027y / March / 29d, // tweede Paasdag
					2027y / April / 27d, // Koningsdag
					2027y / May / 5d, // Bevrijdingsdag
					2027y / May / 6d, // Hemelvaartsdag
					2027y / May / 16d, // eerste Pinksterdag
					2027y / May / 17d, // tweede Pinksterdag
					2027y / December / 25d, // eerste Kerstdag
					2027y / December / 26d, // tweede Kerstdag
				};

				const auto _2028 = schedule::dates
				{
					// from the current page
					2028y / January / 1d, // Nieuwjaarsdag
					2028y / April / 14d, // Goede Vrijdag
					2028y / April / 16d, // eerste Paasdag
					2028y / April / 17d, // tweede Paasdag
					2028y / April / 27d, // Koningsdag
					2028y / May / 5d, // Bevrijdingsdag
					2028y / May / 25d, // Hemelvaartsdag
					2028y / June / 4d, // eerste Pinksterdag
					2028y / June / 5d, // tweede Pinksterdag
					2028y / December / 25d, // eerste Kerstdag
					2028y / December / 26d, // tweede Kerstdag
				};


				static auto _make_known_schedule_0() -> schedule // before King's Day
				{
					return make_known_schedule({
						_2012, _2013, _2014a, _2015a,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after King's Day
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015b, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027, _2028,
					});
				}

				constexpr auto _April30 = named_holiday{ April / 30d };
				constexpr auto _QueensDay = sunday_to_saturday_holiday{ &_April30 }; // Koninginnedag
				constexpr auto _April27 = named_holiday{ April / 27d };
				constexpr auto _KingsDay = sunday_to_saturday_holiday{ &_April27 }; // Koningsdag
				constexpr auto _LiberationDay = named_holiday{ May / 5d }; // de vijfde mei (Bevrijdingsdag)

				// 0 - with Queen's Day
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // Nieuwjaarsdag
						&GoodFriday, // Goede Vrijdag
						&EasterSunday, // eerste Paasdag
						&EasterMonday, // tweede Paasdag
						&_QueensDay, // Koninginnedag
						&_LiberationDay,
						&AscensionDay, // Hemelvaartsdag
						&WhitSunday, // eerste Pinksterdag
						&WhitMonday, // tweede Pinksterdag
						&ChristmasDay, // eerste Kerstdag
						&BoxingDay // tweede Kerstdag
					};

					return make_holiday_schedule(period, rules);
				}

				// 1 - with King's Day (from 2014)
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // Nieuwjaarsdag
						&GoodFriday, // Goede Vrijdag
						&EasterSunday, // eerste Paasdag
						&EasterMonday, // tweede Paasdag
						&_KingsDay, // Koningsdag
						&_LiberationDay,
						&AscensionDay, // Hemelvaartsdag
						&WhitSunday, // eerste Pinksterdag
						&WhitMonday, // tweede Pinksterdag
						&ChristmasDay, // eerste Kerstdag
						&BoxingDay // tweede Kerstdag
					};

					return make_holiday_schedule(period, rules);
				}

			}


			// the Netherlands' public holidays by law (the Algemene termijnenwet, see Amsterdam above), from 2012
			auto make_Amsterdam_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Amsterdam::_make_known_schedule_0() +
					Amsterdam::_make_generated_schedule_0(util::years_period{ 2016y, Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Amsterdam::_make_known_schedule_1() +
					Amsterdam::_make_generated_schedule_1(util::years_period{ 2029y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2013y / January / 28d, std::move(cal1) }, // King's Day announced
				};
			}

		}

	}

}
