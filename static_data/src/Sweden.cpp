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

		namespace Sweden
		{

			namespace Stockholm // Sweden (the country, named by its capital, a tzdata zone - Stockholm adds no holidays of its own by law)
			{

				// from Lag (1989:253) om allmänna helgdagar (the Act on Public Holidays), sections 1 and 2
				// (https://www.riksdagen.se/sv/dokument-och-lagar/dokument/svensk-forfattningssamling/lag-1989253-om-allmanna-helgdagar_sfs-1989-253/,
				// retrieved on December 24, 2026, "Ändrad: t.o.m. SFS 2004:1320") - the "allmän helgdag" of every Swedish act and regulation (« i lag eller annan författning »):
				// söndagar, däribland påskdagen och pingstdagen (Sundays, among them Easter Day and Whit Sunday), nyårsdagen (New Year's Day, January 1),
				// trettondedag jul (Epiphany, January 6), första maj (May 1), juldagen (Christmas Day, December 25), annandag jul (Boxing Day, December 26),
				// långfredagen (Good Friday, the Friday before Easter Day), annandag påsk (Easter Monday, the day after Easter Day),
				// Kristi himmelsfärdsdag (Ascension Day, the sixth Thursday after Easter Day), nationaldagen (National Day, June 6),
				// midsommardagen (Midsummer Day, the Saturday from June 20 to June 26) and alla helgons dag (All Saints' Day, the Saturday from October 31 to November 6)
				// (pingstdagen, Whit Sunday, is the seventh Sunday after Easter Day)
				//
				// the wording is from Lag (2004:1320) om ändring i lagen (1989:253) om allmänna helgdagar (issued on December 16, 2004, in force from April 1, 2005;
				// prop. 2004/05:23, bet. 2004/05:KU6, rskr. 2004/05:65; https://rkrattsdb.gov.se/SFSdoc/04/041320.PDF): it added National Day and removed
				// annandag pingst (Whit Monday, the last one in 2004), so a single version covers the Epoch
				// (the versions before, back to the Act's start on January 1, 1990, to be added later)
				//
				// - no holiday is moved: a holiday on a Saturday (Midsummer Day and All Saints' Day always are) or a Sunday stays where it is, with no other day
				// - Easter Day and Whit Sunday are included, although they are always on a Sunday, as the Act names them (as for Poland)
				// - not public holidays by law: midsommarafton (Midsummer Eve), julafton (Christmas Eve), nyårsafton (New Year's Eve), påskafton (Easter Saturday);
				//   the first three are like the holidays for statutory time limits: Lag (1930:173) om beräkning av lagstadgad tid (the Act on the Calculation
				//   of Statutory Time Periods), section 2 (in the wording of SFS 2022:931, https://svenskforfattningssamling.se/sites/default/files/sfs/2022-06/SFS2022-931.pdf):
				//   « Infaller den tid, då enligt lag eller särskild författning en åtgärd senast ska vidtas, på en söndag, annan allmän helgdag, lördag, midsommarafton,
				//   julafton eller nyårsafton, får åtgärden vidtas nästa vardag. » (a time limit ending on a Sunday, another public holiday, a Saturday, Midsummer Eve,
				//   Christmas Eve or New Year's Eve moves to the next weekday) - so not days of this calendar, but likely of the financial calendar
				//   (SFS 2026:1659 amends section 2 again, from a day the Government decides - to be checked when the financial calendar is added)
				//
				// the financial calendar (Stockholm and the days above) is Riksbank below, which SWESTR follows

				const auto _Epiphany = named_holiday{ January / 6d }; // trettondedag jul
				const auto _EasterDay = offset_holiday{ &_Easter, days{ 0 } }; // påskdagen
				const auto _FirstOfMay = named_holiday{ May / 1d }; // första maj
				const auto _WhitSunday = offset_holiday{ &_Easter, days{ 49 } }; // pingstdagen
				const auto _NationalDay = named_holiday{ June / 6d }; // nationaldagen
				const auto _June20 = named_holiday{ June / 20d };
				const auto _MidsummerDay = weekday_on_or_after_holiday{ &_June20, Saturday }; // midsommardagen, the Saturday from June 20 to June 26
				const auto _October31 = named_holiday{ October / 31d };
				const auto _AllSaintsDay = weekday_on_or_after_holiday{ &_October31, Saturday }; // alla helgons dag, the Saturday from October 31 to November 6

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // nyårsdagen
						&_Epiphany,
						&GoodFriday, // långfredagen
						&_EasterDay,
						&EasterMonday, // annandag påsk
						&_FirstOfMay,
						&AscensionDay, // Kristi himmelsfärdsdag
						&_WhitSunday,
						&_NationalDay,
						&_MidsummerDay,
						&_AllSaintsDay,
						&ChristmasDay, // juldagen
						&BoxingDay // annandag jul
					};

					return make_holiday_schedule(period, rules);
				}

			}



			namespace Riksbank // the Riksbank's banking days (a financial calendar, might move to fin-calendar)
			{

				// from Villkor för RIX och penningpolitiska instrument, Bilaga H1 - Definitioner (the Terms and Conditions for RIX and Monetary Policy Instruments,
				// Appendix H1 - Definitions), April 2025 (https://www.riksbank.se/globalassets/media/rix/svenska/2025/bilaga-h1-definitioner---gallande-fran-9-april.pdf,
				// retrieved on December 24, 2026; the same definition in April 2019, https://www.riksbank.se/globalassets/media/rix/svenska/2019/villkor-for-rix-och-penningpolitiska-instrument-bilaga-h1--definitioner.pdf):
				// « Bankdag » (banking day) is every day except Saturdays, Sundays, trettondag jul, långfredagen, annandag påsk, första maj, Kristi himmelsfärdsdag,
				// nationaldagen, midsommarafton, julafton, juldagen, annandag jul, nyårsafton and nyårsdagen, by the Swedish calendar
				// - so the public holidays of Stockholm (above; the ones it does not list are always on a Saturday or a Sunday) and Midsummer Eve, Christmas Eve and New Year's Eve,
				//   the days which Lag (1930:173) treats like holidays for time limits (see Stockholm above)
				//
				// SWESTR is published "every banking day" (https://www.riksbank.se/en-gb/statistics/swestr/process-for-the-publication-of-swestr/),
				// its averages and index too (Regel för administration av Swestr, section 1: « Riksbanken ska varje bankdag tillhandahålla noteringar för Swestr »)

				const auto _MidsummerEve = offset_holiday{ &Stockholm::_MidsummerDay, days{ -1 } }; // midsommarafton, the Friday from June 19 to June 25

			}



			// Sweden's public holidays by law (the Act on Public Holidays, see Stockholm above), from 2012
			auto make_Stockholm_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Stockholm::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}



			// the Riksbank's banking days (see Riksbank above): each Stockholm version and Midsummer Eve, Christmas Eve and New Year's Eve, the same version dates
			// - might move to fin-calendar
			auto make_Riksbank_calendar_versions() -> _calendar_versions
			{
				const auto eves = annual_holiday_storage{
					&Riksbank::_MidsummerEve, // midsommarafton
					&ChristmasEve, // julafton
					&NewYearsEve // nyårsafton
				};

				auto result = _calendar_versions{};
				for (const auto& [date, cal] : make_Stockholm_calendar_versions())
				{
					const auto& s = cal.get_schedule();
					const auto& p = s.get_period();

					result.emplace(
						date,
						calendar{
							SaturdaySundayWeekend,
							s | make_holiday_schedule(years_period{ p.get_from().year(), p.get_until().year() }, eves)
						}
					);
				}

				return result;
			}

		}

	}

}
