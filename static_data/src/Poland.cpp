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
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <schedule.h>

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


		namespace Poland
		{

			constexpr auto _ThreeKingsDay = named_holiday{ January / 6d };
			constexpr auto _LabourDay = named_holiday{ May / 1d };
			constexpr auto _ConstitutionDay = named_holiday{ May / 3d };
			constexpr auto _AssumptionDay = named_holiday{ August / 15d };
			constexpr auto _AllSaintsDay = named_holiday{ November / 1d };
			constexpr auto _IndependenceDay = named_holiday{ November / 11d };

			// Ustawa z dnia 18 stycznia 1951 r. o dniach wolnych od pracy, art. 1 pkt 1 (consolidated text Dz. U. 2020 poz. 1920)
			// https://eli.gov.pl/eli/DU/2020/1920/ogl
			// (Easter Sunday and Pentecost are listed there although they are always on a Sunday - lit. c and g; no holiday is moved when it falls on a weekend;
			// Epiphany was added from 1 January 2011 by the Act of 24 September 2010, Dz. U. 2010 nr 224 poz. 1459, so the same rules cover the Epoch up to Christmas Eve below;
			// art. 1a, added in April 2020 by Dz. U. 2020 poz. 695, allows the Prime Minister to set another day off by a regulation during an epidemic - no such regulation was found)

			// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
			// 1 - 12 November 2018, a one-off holiday for the 100th anniversary of regaining independence (_2018b) - announced on 7 November 2018,
			//     when the Sejm passed the final text of the Act and the President signed it (first passed by the Sejm in October, then amended by the Senate)
			//     Ustawa z dnia 7 listopada 2018 r. (Dz. U. 2018 poz. 2117) - https://isap.sejm.gov.pl/isap.nsf/download.xsp/WDU20180002117/T/D20182117L.pdf
			//     (the process - https://sejm.gov.pl/Sejm8.nsf/PrzebiegProc.xsp?id=4F142196F501F973C125832E0061A327)
			// 2 - Christmas Eve, a new rule from 2025 (_2025b and _2026) - announced on 27 December 2024, when the President's office announced
			//     that the Act of 6 December 2024 was signed (on 24 December 2024)
			//     Ustawa z dnia 6 grudnia 2024 r. (Dz. U. 2024 poz. 1965) - https://eli.gov.pl/eli/DU/2024/1965/ogl
			//     (consolidated text Dz. U. 2025 poz. 296)

			// the known dates are from the lists published for each year (all retrieved on 27 December 2026):
			// - "Public holidays" of the member states, in the Official Journal of the European Union (C series), up to 2019
			//   (the later ones often leave out the holidays on a Sunday, and in the one for 2026 the dates of Easter Sunday, Easter Monday
			//   and Corpus Christi of Poland are the ones of 2025, so it is not used for these years)
			// - Zielona Linia, the information centre of the public employment services (zielonalinia.gov.pl), for 2017 and from 2019

			const auto _2012 = schedule::dates
			{
				// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2012/033/07 (7 February 2012)
				2012y / January / 1d, // New Year's Day
				2012y / January / 6d, // Epiphany
				2012y / April / 8d, // Easter Sunday
				2012y / April / 9d, // Easter Monday
				2012y / May / 1d, // Labor Day
				2012y / May / 3d, // Constitution Day
				2012y / May / 27d, // Pentecost
				2012y / June / 7d, // Corpus Christi
				2012y / August / 15d, // Assumption of the Blessed Virgin Mary
				2012y / November / 1d, // All Saints' Day
				2012y / November / 11d, // Independence Day
				2012y / December / 25d, // Christmas Day
				2012y / December / 26d, // St.Stephen's Day
			};

			const auto _2013 = schedule::dates
			{
				// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2013/037/09 (9 February 2013)
				2013y / January / 1d, // New Year's Day
				2013y / January / 6d, // Epiphany
				2013y / March / 31d, // Easter Sunday
				2013y / April / 1d, // Easter Monday
				2013y / May / 1d, // Labor Day
				2013y / May / 3d, // Constitution Day
				2013y / May / 19d, // Pentecost
				2013y / May / 30d, // Corpus Christi
				2013y / August / 15d, // Assumption of the Blessed Virgin Mary
				2013y / November / 1d, // All Saints' Day
				2013y / November / 11d, // Independence Day
				2013y / December / 25d, // Christmas Day
				2013y / December / 26d, // St.Stephen's Day
			};

			const auto _2014 = schedule::dates
			{
				// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2013/378/15 (24 December 2013)
				2014y / January / 1d, // New Year's Day
				2014y / January / 6d, // Epiphany
				2014y / April / 20d, // Easter Sunday
				2014y / April / 21d, // Easter Monday
				2014y / May / 1d, // Labor Day
				2014y / May / 3d, // Constitution Day
				2014y / June / 8d, // Pentecost
				2014y / June / 19d, // Corpus Christi
				2014y / August / 15d, // Assumption of the Blessed Virgin Mary
				2014y / November / 1d, // All Saints' Day
				2014y / November / 11d, // Independence Day
				2014y / December / 25d, // Christmas Day
				2014y / December / 26d, // St.Stephen's Day
			};

			const auto _2015 = schedule::dates
			{
				// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2014/463/05 (23 December 2014),
				// which leaves out Pentecost (added from the Act)
				2015y / January / 1d, // New Year's Day
				2015y / January / 6d, // Epiphany
				2015y / April / 5d, // Easter Sunday
				2015y / April / 6d, // Easter Monday
				2015y / May / 1d, // Labor Day
				2015y / May / 3d, // Constitution Day
				2015y / May / 24d, // Pentecost
				2015y / June / 4d, // Corpus Christi
				2015y / August / 15d, // Assumption of the Blessed Virgin Mary
				2015y / November / 1d, // All Saints' Day
				2015y / November / 11d, // Independence Day
				2015y / December / 25d, // Christmas Day
				2015y / December / 26d, // St.Stephen's Day
			};

			const auto _2016 = schedule::dates
			{
				// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2016/019/04 (20 January 2016)
				2016y / January / 1d, // New Year's Day
				2016y / January / 6d, // Epiphany
				2016y / March / 27d, // Easter Sunday
				2016y / March / 28d, // Easter Monday
				2016y / May / 1d, // Labor Day
				2016y / May / 3d, // Constitution Day
				2016y / May / 15d, // Pentecost
				2016y / May / 26d, // Corpus Christi
				2016y / August / 15d, // Assumption of the Blessed Virgin Mary
				2016y / November / 1d, // All Saints' Day
				2016y / November / 11d, // Independence Day
				2016y / December / 25d, // Christmas Day
				2016y / December / 26d, // St.Stephen's Day
			};

			const auto _2017 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/wolne-od-pracy-w-2017-roku/ (5 December 2016)
				// and https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2017/013/03 (14 January 2017)
				2017y / January / 1d, // New Year's Day
				2017y / January / 6d, // Epiphany
				2017y / April / 16d, // Easter Sunday
				2017y / April / 17d, // Easter Monday
				2017y / May / 1d, // Labor Day
				2017y / May / 3d, // Constitution Day
				2017y / June / 4d, // Pentecost
				2017y / June / 15d, // Corpus Christi
				2017y / August / 15d, // Assumption of the Blessed Virgin Mary
				2017y / November / 1d, // All Saints' Day
				2017y / November / 11d, // Independence Day
				2017y / December / 25d, // Christmas Day
				2017y / December / 26d, // St.Stephen's Day
			};

			const auto _2018a = schedule::dates
			{
				// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2018/008/06 (11 January 2018),
				// which leaves out Pentecost (added from the Act), without the holiday announced later
				2018y / January / 1d, // New Year's Day
				2018y / January / 6d, // Epiphany
				2018y / April / 1d, // Easter Sunday
				2018y / April / 2d, // Easter Monday
				2018y / May / 1d, // Labor Day
				2018y / May / 3d, // Constitution Day
				2018y / May / 20d, // Pentecost
				2018y / May / 31d, // Corpus Christi
				2018y / August / 15d, // Assumption of the Blessed Virgin Mary
				2018y / November / 1d, // All Saints' Day
				2018y / November / 11d, // Independence Day
				2018y / December / 25d, // Christmas Day
				2018y / December / 26d, // St.Stephen's Day
			};

			const auto _2018b = schedule::dates
			{
				// as _2018a, with the 100th anniversary of regaining independence
				2018y / January / 1d, // New Year's Day
				2018y / January / 6d, // Epiphany
				2018y / April / 1d, // Easter Sunday
				2018y / April / 2d, // Easter Monday
				2018y / May / 1d, // Labor Day
				2018y / May / 3d, // Constitution Day
				2018y / May / 20d, // Pentecost
				2018y / May / 31d, // Corpus Christi
				2018y / August / 15d, // Assumption of the Blessed Virgin Mary
				2018y / November / 1d, // All Saints' Day
				2018y / November / 11d, // Independence Day
				2018y / November / 12d, // 100th Anniversary of Regaining Independence
				2018y / December / 25d, // Christmas Day
				2018y / December / 26d, // St.Stephen's Day
			};

			const auto _2019 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/dni-wolne-od-pracy-w-2019-roku/ (23 October 2018)
				// and https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2018/466/13 (28 December 2018)
				2019y / January / 1d, // New Year's Day
				2019y / January / 6d, // Epiphany
				2019y / April / 21d, // Easter Sunday
				2019y / April / 22d, // Easter Monday
				2019y / May / 1d, // Labor Day
				2019y / May / 3d, // Constitution Day
				2019y / June / 9d, // Pentecost
				2019y / June / 20d, // Corpus Christi
				2019y / August / 15d, // Assumption of the Blessed Virgin Mary
				2019y / November / 1d, // All Saints' Day
				2019y / November / 11d, // Independence Day
				2019y / December / 25d, // Christmas Day
				2019y / December / 26d, // St.Stephen's Day
			};

			const auto _2020 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/dni-wolne-od-pracy-w-2020-roku/ (20 November 2019)
				2020y / January / 1d, // New Year's Day
				2020y / January / 6d, // Epiphany
				2020y / April / 12d, // Easter Sunday
				2020y / April / 13d, // Easter Monday
				2020y / May / 1d, // Labor Day
				2020y / May / 3d, // Constitution Day
				2020y / May / 31d, // Pentecost
				2020y / June / 11d, // Corpus Christi
				2020y / August / 15d, // Assumption of the Blessed Virgin Mary
				2020y / November / 1d, // All Saints' Day
				2020y / November / 11d, // Independence Day
				2020y / December / 25d, // Christmas Day
				2020y / December / 26d, // St.Stephen's Day
			};

			const auto _2021 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/dni-wolne-w-2021-roku-w-polsce/ (22 December 2020)
				2021y / January / 1d, // New Year's Day
				2021y / January / 6d, // Epiphany
				2021y / April / 4d, // Easter Sunday
				2021y / April / 5d, // Easter Monday
				2021y / May / 1d, // Labor Day
				2021y / May / 3d, // Constitution Day
				2021y / May / 23d, // Pentecost
				2021y / June / 3d, // Corpus Christi
				2021y / August / 15d, // Assumption of the Blessed Virgin Mary
				2021y / November / 1d, // All Saints' Day
				2021y / November / 11d, // Independence Day
				2021y / December / 25d, // Christmas Day
				2021y / December / 26d, // St.Stephen's Day
			};

			const auto _2022 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/dni-wolne-od-pracy-w-2022-roku/ (17 November 2021)
				2022y / January / 1d, // New Year's Day
				2022y / January / 6d, // Epiphany
				2022y / April / 17d, // Easter Sunday
				2022y / April / 18d, // Easter Monday
				2022y / May / 1d, // Labor Day
				2022y / May / 3d, // Constitution Day
				2022y / June / 5d, // Pentecost
				2022y / June / 16d, // Corpus Christi
				2022y / August / 15d, // Assumption of the Blessed Virgin Mary
				2022y / November / 1d, // All Saints' Day
				2022y / November / 11d, // Independence Day
				2022y / December / 25d, // Christmas Day
				2022y / December / 26d, // St.Stephen's Day
			};

			const auto _2023 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/swieta-wolne-od-pracy-w-2023-roku/ (7 December 2022)
				2023y / January / 1d, // New Year's Day
				2023y / January / 6d, // Epiphany
				2023y / April / 9d, // Easter Sunday
				2023y / April / 10d, // Easter Monday
				2023y / May / 1d, // Labor Day
				2023y / May / 3d, // Constitution Day
				2023y / May / 28d, // Pentecost
				2023y / June / 8d, // Corpus Christi
				2023y / August / 15d, // Assumption of the Blessed Virgin Mary
				2023y / November / 1d, // All Saints' Day
				2023y / November / 11d, // Independence Day
				2023y / December / 25d, // Christmas Day
				2023y / December / 26d, // St.Stephen's Day
			};

			const auto _2024 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/swieta-wolne-od-pracy-w-2024-roku/ (22 December 2023)
				2024y / January / 1d, // New Year's Day
				2024y / January / 6d, // Epiphany
				2024y / March / 31d, // Easter Sunday
				2024y / April / 1d, // Easter Monday
				2024y / May / 1d, // Labor Day
				2024y / May / 3d, // Constitution Day
				2024y / May / 19d, // Pentecost
				2024y / May / 30d, // Corpus Christi
				2024y / August / 15d, // Assumption of the Blessed Virgin Mary
				2024y / November / 1d, // All Saints' Day
				2024y / November / 11d, // Independence Day
				2024y / December / 25d, // Christmas Day
				2024y / December / 26d, // St.Stephen's Day
			};

			const auto _2025a = schedule::dates
			{
				// from https://zielonalinia.gov.pl/dni-wolne-od-pracy-i-niedziele-handlowe-w-2025-r/ (18 October 2024),
				// before Christmas Eve was announced
				2025y / January / 1d, // New Year's Day
				2025y / January / 6d, // Epiphany
				2025y / April / 20d, // Easter Sunday
				2025y / April / 21d, // Easter Monday
				2025y / May / 1d, // Labor Day
				2025y / May / 3d, // Constitution Day
				2025y / June / 8d, // Pentecost
				2025y / June / 19d, // Corpus Christi
				2025y / August / 15d, // Assumption of the Blessed Virgin Mary
				2025y / November / 1d, // All Saints' Day
				2025y / November / 11d, // Independence Day
				2025y / December / 25d, // Christmas Day
				2025y / December / 26d, // St.Stephen's Day
			};

			const auto _2025b = schedule::dates
			{
				// as _2025a, with Christmas Eve
				2025y / January / 1d, // New Year's Day
				2025y / January / 6d, // Epiphany
				2025y / April / 20d, // Easter Sunday
				2025y / April / 21d, // Easter Monday
				2025y / May / 1d, // Labor Day
				2025y / May / 3d, // Constitution Day
				2025y / June / 8d, // Pentecost
				2025y / June / 19d, // Corpus Christi
				2025y / August / 15d, // Assumption of the Blessed Virgin Mary
				2025y / November / 1d, // All Saints' Day
				2025y / November / 11d, // Independence Day
				2025y / December / 24d, // Christmas Eve
				2025y / December / 25d, // Christmas Day
				2025y / December / 26d, // St.Stephen's Day
			};

			const auto _2026 = schedule::dates
			{
				// from https://zielonalinia.gov.pl/swieta-wolne-od-pracy-w-2026-roku/
				2026y / January / 1d, // New Year's Day
				2026y / January / 6d, // Epiphany
				2026y / April / 5d, // Easter Sunday
				2026y / April / 6d, // Easter Monday
				2026y / May / 1d, // Labor Day
				2026y / May / 3d, // Constitution Day
				2026y / May / 24d, // Pentecost
				2026y / June / 4d, // Corpus Christi
				2026y / August / 15d, // Assumption of the Blessed Virgin Mary
				2026y / November / 1d, // All Saints' Day
				2026y / November / 11d, // Independence Day
				2026y / December / 24d, // Christmas Eve
				2026y / December / 25d, // Christmas Day
				2026y / December / 26d, // St.Stephen's Day
			};


			static auto _make_known_schedule_0() -> schedule // before the announcements
			{
				return make_known_schedule({
					_2012, _2013, _2014, _2015, _2016, _2017, _2018a, _2019,
				}); // the list for 2019 was already published (on 23 October 2018)
			}

			static auto _make_known_schedule_1() -> schedule // after 12 November 2018
			{
				return make_known_schedule({
					_2012, _2013, _2014, _2015, _2016, _2017, _2018b, _2019,
					_2020, _2021, _2022, _2023, _2024, _2025a,
				}); // 2026 is not here, as its list is by the new rule
			}

			static auto _make_known_schedule_2() -> schedule // after Christmas Eve
			{
				return make_known_schedule({
					_2012, _2013, _2014, _2015, _2016, _2017, _2018b, _2019,
					_2020, _2021, _2022, _2023, _2024, _2025b, _2026,
				});
			}


			static auto _make_generated_schedule_0(const years_period& period) -> schedule // before Christmas Eve (used by versions 0 and 1, as 1 was a one-off)
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_ThreeKingsDay,
					&_LabourDay,
					&_ConstitutionDay,
					&EasterSunday,
					&EasterMonday,
					&WhitSunday, // Pentecost (Zielone Świątki)
					&CorpusChristi,
					&_AssumptionDay,
					&_AllSaintsDay,
					&_IndependenceDay,
					&ChristmasDay,
					&BoxingDay
				};

				return make_holiday_schedule(period, rules);
			}

			static auto _make_generated_schedule_2(const years_period& period) -> schedule // after Christmas Eve
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_ThreeKingsDay,
					&_LabourDay,
					&_ConstitutionDay,
					&EasterSunday,
					&EasterMonday,
					&WhitSunday, // Pentecost (Zielone Świątki)
					&CorpusChristi,
					&_AssumptionDay,
					&_AllSaintsDay,
					&_IndependenceDay,
					&ChristmasEve,
					&ChristmasDay,
					&BoxingDay
				}; // we can make it from 0

				return make_holiday_schedule(period, rules);
			}


			auto make_Warsaw_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0() +
					_make_generated_schedule_0(years_period{ 2020y, Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_1() +
					_make_generated_schedule_0(years_period{ 2026y, Epoch.get_until().year() })
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_2() +
					_make_generated_schedule_2(years_period{ 2027y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2018y / November / 7d, std::move(cal1) },
					{ 2024y / December / 27d, std::move(cal2) },
				};
			}

		}

	}

}