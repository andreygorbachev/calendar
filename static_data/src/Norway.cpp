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

		namespace Norway
		{

			namespace Oslo // Norway (the country, named by its capital, a tzdata zone - Oslo adds no holidays of its own by law)
			{

				// from Lov om helligdager og helligdagsfred (LOV-1995-02-24-12, the Act on Public Holidays and Holiday Peace), section 2
				// (https://lovdata.no/dokument/NL/lov/1995-02-24-12, retrieved on December 24, 2026, last changed by LOV-2021-05-07-34): « Følgende dager er helligdag » (these days are public holidays):
				// a. vanlige søndager (ordinary Sundays), b. nyttårsdag (New Year's Day, January 1), c. skjærtorsdag (Maundy Thursday, the last Thursday before Easter Day),
				// d. langfredag (Good Friday, the last Friday before Easter Day), e. første påskedag (Easter Day, « første søndag etter første fullmåne som inntreffer på eller etter 21. mars »),
				// f. annen påskedag (Easter Monday), g. Kristi Himmelfartsdag (Ascension Day, the sixth Thursday after Easter Day), h. første pinsedag (Whit Sunday, the seventh Sunday after Easter Day),
				// i. annen pinsedag (Whit Monday), j. første juledag (Christmas Day, December 25), k. annen juledag (Boxing Day, December 26)
				// and from Lov om 1 og 17 mai som høgtidsdager (LOV-1947-04-26-1, the Act on 1 and 17 May as Public Holidays), section 1 (https://lovdata.no/dokument/NL/lov/1947-04-26-1,
				// retrieved on December 24, 2026, last changed by LOV-2003-03-14-16): « 1. og 17. mai er høgtidsdager og skal være jamstelt med søndager »
				// (1 and 17 May are public holidays and are to be treated like Sundays - but not for the church ceremonies or the holiday peace)
				//
				// Easter Day: the Act defines it by the astronomical full moon (the first Sunday after the first full moon on or after March 21), but Easter in Norway
				// is the usual (Gregorian, ecclesiastical) Easter, so this calendar uses that (_Easter):
				// - read literally (the full moon of "Astronomical Algorithms" by J.Meeus, as in astronomy, on its date in Norway, UTC+1, and the first Sunday after that day),
				//   the Act would give another Easter Day in 11 years from 1995 to 2112: 2019, 2038, 2045, 2049, 2057, 2069, 2076, 2089, 2095, 2096 and 2106
				//   (e.g. in 2019 the full moon was early on March 21, Norway time, so the literal reading gives March 24, but Easter Day in Norway was April 21, as elsewhere in the west;
				//   the dates of Maundy Thursday, Good Friday, Easter Monday, Ascension Day, Whit Sunday and Whit Monday would move with it)
				// - the wording is from LOV-2011-08-26-40 (in force from January 1, 2012), which removed « (ved skuddår 20. mars) » (in leap years March 20)
				//   from the original wording of 1995 (https://lovdata.no/dokument/LTI/lov/1995-02-24-12) - the same days either way, as the usual Easter is used
				// - should Norway ever follow the literal wording, it would need a new version (and the full moons are in astronomy already)
				//
				// - no holiday is moved: a holiday on a Saturday or a Sunday stays where it is, with no other day
				// - Easter Day and Whit Sunday are included, although they are always on a Sunday, as the Act names them (as for Poland and Sweden)
				// - the Act has no way to add other days (e.g. by proclamation), and section 2 has had no other change since 2012, so a single version covers the Epoch
				//
				// to be added later (as a separate calendar): the financial calendar (Norges Bank), which NOWA follows

				const auto _FirstOfMay = named_holiday{ May / 1d }; // 1. mai (offentlig høgtidsdag)
				const auto _ConstitutionDay = named_holiday{ May / 17d }; // 17. mai (offentlig høgtidsdag, grunnlovsdagen)

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // nyttårsdag
						&MaundyThursday, // skjærtorsdag
						&GoodFriday, // langfredag
						&EasterSunday, // første påskedag
						&EasterMonday, // annen påskedag
						&_FirstOfMay,
						&_ConstitutionDay,
						&AscensionDay, // Kristi Himmelfartsdag
						&WhitSunday, // første pinsedag
						&WhitMonday, // annen pinsedag
						&ChristmasDay, // første juledag
						&BoxingDay // annen juledag
					};

					return make_holiday_schedule(period, rules);
				}

			}



			// Norway's public holidays by law (the Act on Public Holidays and Holiday Peace and the Act on 1 and 17 May, see Oslo above), from 2012
			auto make_Oslo_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Oslo::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
