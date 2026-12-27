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
				//   (SFS 2026:1659 amends section 2 again, from a day the Government decides - to be checked)

				constexpr auto _Epiphany = named_holiday{ January / 6d }; // trettondedag jul
				constexpr auto _FirstOfMay = named_holiday{ May / 1d }; // första maj
				constexpr auto _NationalDay = named_holiday{ June / 6d }; // nationaldagen
				constexpr auto _June20 = named_holiday{ June / 20d };
				constexpr auto _MidsummerDay = weekday_on_or_after_holiday{ &_June20, Saturday }; // midsommardagen, the Saturday from June 20 to June 26
				constexpr auto _October31 = named_holiday{ October / 31d };
				constexpr auto _AllSaintsDay = weekday_on_or_after_holiday{ &_October31, Saturday }; // alla helgons dag, the Saturday from October 31 to November 6

				// the known dates are from "Public holidays" of the member states, published for each year in the Official Journal of the European Union (C series),
				// all retrieved on 27 December 2026; the Act is the source and the lists are a convenience (see static_data.h), and they have errors:
				// each one was compared with the Act, and where they do not agree the dates are from the Act, with a comment

				const auto _2012 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2012/033/07 (7 February 2012)
					2012y / January / 1d, // Nyårsdagen
					2012y / January / 6d, // Trettondedag jul
					2012y / April / 6d, // Långfredagen
					2012y / April / 8d, // Påskdagen
					2012y / April / 9d, // Annandag påsk
					2012y / May / 1d, // Första maj
					2012y / May / 17d, // Kristi himmelsfärdsdag
					2012y / May / 27d, // Pingstdagen
					2012y / June / 6d, // Nationaldagen
					2012y / June / 23d, // Midsommardagen
					2012y / November / 3d, // Alla helgons dag
					2012y / December / 25d, // Juldagen
					2012y / December / 26d, // Annandag jul
				};

				const auto _2013 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2013/037/09 (9 February 2013),
					// which leaves out Nationaldagen (added from the Act)
					2013y / January / 1d, // Nyårsdagen
					2013y / January / 6d, // Trettondedag jul
					2013y / March / 29d, // Långfredagen
					2013y / March / 31d, // Påskdagen
					2013y / April / 1d, // Annandag påsk
					2013y / May / 1d, // Första maj
					2013y / May / 9d, // Kristi himmelsfärdsdag
					2013y / May / 19d, // Pingstdagen
					2013y / June / 6d, // Nationaldagen - not in the list, from the Act
					2013y / June / 22d, // Midsommardagen
					2013y / November / 2d, // Alla helgons dag
					2013y / December / 25d, // Juldagen
					2013y / December / 26d, // Annandag jul
				};

				const auto _2014 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2013/378/15 (24 December 2013),
					// which leaves out Påskdagen, Nationaldagen and Pingstdagen (added from the Act)
					2014y / January / 1d, // Nyårsdagen
					2014y / January / 6d, // Trettondedag jul
					2014y / April / 18d, // Långfredagen
					2014y / April / 20d, // Påskdagen - not in the list, from the Act
					2014y / April / 21d, // Annandag påsk
					2014y / May / 1d, // Första maj
					2014y / May / 29d, // Kristi himmelsfärdsdag
					2014y / June / 6d, // Nationaldagen - not in the list, from the Act
					2014y / June / 8d, // Pingstdagen - not in the list, from the Act
					2014y / June / 21d, // Midsommardagen
					2014y / November / 1d, // Alla helgons dag
					2014y / December / 25d, // Juldagen
					2014y / December / 26d, // Annandag jul
				};

				const auto _2015 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2014/463/05 (23 December 2014)
					2015y / January / 1d, // Nyårsdagen
					2015y / January / 6d, // Trettondedag jul
					2015y / April / 3d, // Långfredagen
					2015y / April / 5d, // Påskdagen
					2015y / April / 6d, // Annandag påsk
					2015y / May / 1d, // Första maj
					2015y / May / 14d, // Kristi himmelsfärdsdag
					2015y / May / 24d, // Pingstdagen
					2015y / June / 6d, // Nationaldagen
					2015y / June / 20d, // Midsommardagen
					2015y / October / 31d, // Alla helgons dag
					2015y / December / 25d, // Juldagen
					2015y / December / 26d, // Annandag jul
				};

				const auto _2016 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2016/019/04 (20 January 2016),
					// which has Långfredagen on 23 March, a Wednesday (corrected from the Act: the Friday before Påskdagen)
					2016y / January / 1d, // Nyårsdagen
					2016y / January / 6d, // Trettondedag jul
					2016y / March / 25d, // Långfredagen - not in the list, from the Act
					2016y / March / 27d, // Påskdagen
					2016y / March / 28d, // Annandag påsk
					2016y / May / 1d, // Första maj
					2016y / May / 5d, // Kristi himmelsfärdsdag
					2016y / May / 15d, // Pingstdagen
					2016y / June / 6d, // Nationaldagen
					2016y / June / 25d, // Midsommardagen
					2016y / November / 5d, // Alla helgons dag
					2016y / December / 25d, // Juldagen
					2016y / December / 26d, // Annandag jul
				};

				const auto _2017 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2017/013/03 (14 January 2017)
					2017y / January / 1d, // Nyårsdagen
					2017y / January / 6d, // Trettondedag jul
					2017y / April / 14d, // Långfredagen
					2017y / April / 16d, // Påskdagen
					2017y / April / 17d, // Annandag påsk
					2017y / May / 1d, // Första maj
					2017y / May / 25d, // Kristi himmelsfärdsdag
					2017y / June / 4d, // Pingstdagen
					2017y / June / 6d, // Nationaldagen
					2017y / June / 24d, // Midsommardagen
					2017y / November / 4d, // Alla helgons dag
					2017y / December / 25d, // Juldagen
					2017y / December / 26d, // Annandag jul
				};

				const auto _2018 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2018/008/06 (11 January 2018)
					2018y / January / 1d, // Nyårsdagen
					2018y / January / 6d, // Trettondedag jul
					2018y / March / 30d, // Långfredagen
					2018y / April / 1d, // Påskdagen
					2018y / April / 2d, // Annandag påsk
					2018y / May / 1d, // Första maj
					2018y / May / 10d, // Kristi himmelsfärdsdag
					2018y / May / 20d, // Pingstdagen
					2018y / June / 6d, // Nationaldagen
					2018y / June / 23d, // Midsommardagen
					2018y / November / 3d, // Alla helgons dag
					2018y / December / 25d, // Juldagen
					2018y / December / 26d, // Annandag jul
				};

				const auto _2019 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2018/466/13 (28 December 2018)
					2019y / January / 1d, // Nyårsdagen
					2019y / January / 6d, // Trettondedag jul
					2019y / April / 19d, // Långfredagen
					2019y / April / 21d, // Påskdagen
					2019y / April / 22d, // Annandag påsk
					2019y / May / 1d, // Första maj
					2019y / May / 30d, // Kristi himmelsfärdsdag
					2019y / June / 6d, // Nationaldagen
					2019y / June / 9d, // Pingstdagen
					2019y / June / 22d, // Midsommardagen
					2019y / November / 2d, // Alla helgons dag
					2019y / December / 25d, // Juldagen
					2019y / December / 26d, // Annandag jul
				};

				const auto _2020 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2020/031/03 (30 January 2020),
					// which has the days on weekdays only, with Midsommarafton, Julafton and Nyårsafton
					// (these are not public holidays by the Act, so they are left out; the holidays on a weekend are added from the Act)
					2020y / January / 1d, // Nyårsdagen
					2020y / January / 6d, // Trettondedag jul
					2020y / April / 10d, // Långfredagen
					2020y / April / 12d, // Påskdagen - not in the list, from the Act
					2020y / April / 13d, // Annandag påsk
					2020y / May / 1d, // Första maj
					2020y / May / 21d, // Kristi himmelsfärdsdag
					2020y / May / 31d, // Pingstdagen - not in the list, from the Act
					2020y / June / 6d, // Nationaldagen - not in the list, from the Act
					2020y / June / 20d, // Midsommardagen - not in the list, from the Act
					2020y / October / 31d, // Alla helgons dag - not in the list, from the Act
					2020y / December / 25d, // Juldagen
					2020y / December / 26d, // Annandag jul - not in the list, from the Act
				};

				const auto _2021 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2020/451/02 (29 December 2020)
					2021y / January / 1d, // Nyårsdagen
					2021y / January / 6d, // Trettondedag jul
					2021y / April / 2d, // Långfredagen
					2021y / April / 4d, // Påskdagen
					2021y / April / 5d, // Annandag påsk
					2021y / May / 1d, // Första maj
					2021y / May / 13d, // Kristi himmelsfärdsdag
					2021y / May / 23d, // Pingstdagen
					2021y / June / 6d, // Nationaldagen
					2021y / June / 26d, // Midsommardagen
					2021y / November / 6d, // Alla helgons dag
					2021y / December / 25d, // Juldagen
					2021y / December / 26d, // Annandag jul
				};

				const auto _2022 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2022/021/04 (14 January 2022),
					// which also has Midsommarafton (24 June, not a public holiday by the Act, so left out)
					2022y / January / 1d, // Nyårsdagen
					2022y / January / 6d, // Trettondedag jul
					2022y / April / 15d, // Långfredagen
					2022y / April / 17d, // Påskdagen
					2022y / April / 18d, // Annandag påsk
					2022y / May / 1d, // Första maj
					2022y / May / 26d, // Kristi himmelsfärdsdag
					2022y / June / 5d, // Pingstdagen
					2022y / June / 6d, // Nationaldagen
					2022y / June / 25d, // Midsommardagen
					2022y / November / 5d, // Alla helgons dag
					2022y / December / 25d, // Juldagen
					2022y / December / 26d, // Annandag jul
				};

				const auto _2023 = schedule::dates
				{
					// from https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:C2023/039/07 (1 February 2023),
					// which leaves out Annandag påsk and Kristi himmelsfärdsdag (added from the Act)
					2023y / January / 1d, // Nyårsdagen
					2023y / January / 6d, // Trettondedag jul
					2023y / April / 7d, // Långfredagen
					2023y / April / 9d, // Påskdagen
					2023y / April / 10d, // Annandag påsk - not in the list, from the Act
					2023y / May / 1d, // Första maj
					2023y / May / 18d, // Kristi himmelsfärdsdag - not in the list, from the Act
					2023y / May / 28d, // Pingstdagen
					2023y / June / 6d, // Nationaldagen
					2023y / June / 24d, // Midsommardagen
					2023y / November / 4d, // Alla helgons dag
					2023y / December / 25d, // Juldagen
					2023y / December / 26d, // Annandag jul
				};

				const auto _2024 = schedule::dates
				{
					// from https://eur-lex.europa.eu/eli/C/2024/1292/oj (1 February 2024)
					2024y / January / 1d, // Nyårsdagen
					2024y / January / 6d, // Trettondedag jul
					2024y / March / 29d, // Långfredagen
					2024y / March / 31d, // Påskdagen
					2024y / April / 1d, // Annandag påsk
					2024y / May / 1d, // Första maj
					2024y / May / 9d, // Kristi himmelsfärdsdag
					2024y / May / 19d, // Pingstdagen
					2024y / June / 6d, // Nationaldagen
					2024y / June / 22d, // Midsommardagen
					2024y / November / 2d, // Alla helgons dag
					2024y / December / 25d, // Juldagen
					2024y / December / 26d, // Annandag jul
				};

				const auto _2025 = schedule::dates
				{
					// from https://eur-lex.europa.eu/eli/C/2024/7517/oj (20 December 2024)
					2025y / January / 1d, // Nyårsdagen
					2025y / January / 6d, // Trettondedag jul
					2025y / April / 18d, // Långfredagen
					2025y / April / 20d, // Påskdagen
					2025y / April / 21d, // Annandag påsk
					2025y / May / 1d, // Första maj
					2025y / May / 29d, // Kristi himmelsfärdsdag
					2025y / June / 6d, // Nationaldagen
					2025y / June / 8d, // Pingstdagen
					2025y / June / 21d, // Midsommardagen
					2025y / November / 1d, // Alla helgons dag
					2025y / December / 25d, // Juldagen
					2025y / December / 26d, // Annandag jul
				};

				const auto _2026 = schedule::dates
				{
					// from https://eur-lex.europa.eu/eli/C/2025/6771/oj (22 December 2025)
					2026y / January / 1d, // Nyårsdagen
					2026y / January / 6d, // Trettondedag jul
					2026y / April / 3d, // Långfredagen
					2026y / April / 5d, // Påskdagen
					2026y / April / 6d, // Annandag påsk
					2026y / May / 1d, // Första maj
					2026y / May / 14d, // Kristi himmelsfärdsdag
					2026y / May / 24d, // Pingstdagen
					2026y / June / 6d, // Nationaldagen
					2026y / June / 20d, // Midsommardagen
					2026y / October / 31d, // Alla helgons dag
					2026y / December / 25d, // Juldagen
					2026y / December / 26d, // Annandag jul
				};


				static auto _make_known_schedule() -> schedule
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026,
					});
				}


				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // nyårsdagen
						&_Epiphany,
						&GoodFriday, // långfredagen
						&EasterSunday, // påskdagen
						&EasterMonday, // annandag påsk
						&_FirstOfMay,
						&AscensionDay, // Kristi himmelsfärdsdag
						&WhitSunday, // pingstdagen
						&_NationalDay,
						&_MidsummerDay,
						&_AllSaintsDay,
						&ChristmasDay, // juldagen
						&BoxingDay // annandag jul
					};

					return make_holiday_schedule(period, rules);
				}

			}


			// Sweden's public holidays by law (the Act on Public Holidays, see Stockholm above), from 2012
			auto make_Stockholm_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Stockholm::_make_known_schedule() +
					Stockholm::_make_generated_schedule(util::years_period{ 2027y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
