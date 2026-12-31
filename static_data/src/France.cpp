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

		namespace France
		{

			namespace Paris // France (the country, named by its capital, a tzdata zone - Paris adds no holidays of its own by law)
			{

				// from Code du travail, article L3133-1 (https://code.travail.gouv.fr/code-du-travail/l3133-1, retrieved on December 31, 2026, updated on August 10, 2016;
				// the list of days is the one of the Code since its recodification of 2008): « Les fêtes légales ci-après désignées sont des jours fériés » (the legal holidays named below are public holidays):
				// le 1er janvier (New Year's Day), le lundi de Pâques (Easter Monday), le 1er mai (May 1), le 8 mai (Victory in Europe Day), l'Ascension (Ascension Day),
				// le lundi de Pentecôte (Whit Monday), le 14 juillet (Bastille Day), l'Assomption (Assumption Day), la Toussaint (All Saints' Day), le 11 novembre (Armistice Day)
				// and le jour de Noël (Christmas Day)
				// (the list of each year: https://www.service-public.gouv.fr/particuliers/vosdroits/F2405, checked against this calendar for 2026 and 2027 on December 31, 2026)
				//
				// - no holiday is moved: a holiday on a Saturday or a Sunday stays where it is, with no other day
				// - only May 1 is a day off for all employees by law (article L3133-4), the others are days off by a collective agreement or by the employer,
				//   but they are all public holidays (jours fériés), so they are all here
				// - Whit Monday stays a public holiday, although it is often the journée de solidarité (a day of work without pay, articles L3133-7 to L3133-12)
				// - Alsace-Moselle (Bas-Rhin, Haut-Rhin and Moselle) also has Good Friday (in the communes with a Protestant church or a mixed one) and December 26,
				//   and the overseas departments have a day for the abolition of slavery - not Paris, so not here
				// - the Code du travail has no way to add other days (e.g. by decree), so a single version covers the Epoch

				constexpr auto _FirstOfMay = named_holiday{ May / 1d }; // le 1er mai (fête du Travail)
				constexpr auto _VictoryInEuropeDay = named_holiday{ May / 8d }; // le 8 mai (Victoire 1945)
				constexpr auto _BastilleDay = named_holiday{ July / 14d }; // le 14 juillet (fête nationale)
				constexpr auto _AssumptionDay = named_holiday{ August / 15d }; // l'Assomption
				constexpr auto _AllSaintsDay = named_holiday{ November / 1d }; // la Toussaint
				constexpr auto _ArmisticeDay = named_holiday{ November / 11d }; // le 11 novembre (Armistice 1918)

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // le 1er janvier
						&EasterMonday, // le lundi de Pâques
						&_FirstOfMay,
						&_VictoryInEuropeDay,
						&AscensionDay, // l'Ascension
						&WhitMonday, // le lundi de Pentecôte
						&_BastilleDay,
						&_AssumptionDay,
						&_AllSaintsDay,
						&_ArmisticeDay,
						&ChristmasDay // le jour de Noël
					};

					return make_holiday_schedule(period, rules);
				}

			}


			// France's public holidays by law (Code du travail, see Paris above), from 2012
			auto make_Paris_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Paris::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
