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

				// from Villkor för RIX och penningpolitiska instrument (the Terms and Conditions for RIX and Monetary Policy Instruments), November 2026, in force from November 16, 2026
				// (https://www.riksbank.se/globalassets/media/rix/villkor-for-rix-och-penningpolitiska-instrument.pdf, retrieved on December 24, 2026), Bilaga H1 - Definitioner (Appendix H1 - Definitions):
				// « Bankdag » (banking day) is every day except Saturdays, Sundays, trettondag jul, långfredagen, annandag påsk, första maj, Kristi himmelsfärdsdag,
				// nationaldagen, midsommarafton, julafton (« jul-afton »), juldagen, annandag jul, nyårsafton and nyårsdagen, by the Swedish calendar
				// (the same definition in April 2025, https://www.riksbank.se/globalassets/media/rix/svenska/2025/bilaga-h1-definitioner---gallande-fran-9-april.pdf,
				// and in April 2019, https://www.riksbank.se/globalassets/media/rix/svenska/2019/villkor-for-rix-och-penningpolitiska-instrument-bilaga-h1--definitioner.pdf)
				// - so the public holidays of Stockholm (above; the ones it does not list are always on a Saturday or a Sunday) and Midsummer Eve, Christmas Eve and New Year's Eve,
				//   the days which Lag (1930:173) treats like holidays for time limits (see Stockholm above)
				//
				// the known dates are from Svenska Bankföreningen (Finance Sweden, the banks' association), "Bankfria helgdagar 2026 och 2027" (bank holidays 2026 and 2027),
				// https://www.financesweden.se/for-bankkunder/oevriga-fragor/bankfria-helgdagar-2026-och-2027/ (published on November 30, 2026, retrieved on December 24, 2026):
				// the Riksbank refers to it for the days for payment handling (https://www.riksbank.se/sv/press-och-publicerat/kalender/helgdagar-2026/, updated on September 29, 2026:
				// « Information om dagar för betalningshantering bör hämtas från aktörer inom betalningssystemet eller från berörda banker »), and it adds
				// « För övrigt är alla svenska banker stängda på lördagar » (all Swedish banks are closed on Saturdays anyway);
				// earlier editions are not on the site any more, but some are in the Wayback Machine (searched on December 24, 2026, for "bankfri" in the addresses
				// on swedishbankers.se, the association's earlier site, and financesweden.se): 2017 and 2022 to 2026 (links at each year below);
				// none found for 2012 to 2016 and 2018 to 2021, so those years are in the known part with the dates from the rules, commented as having no currently known source
				// (the Wayback Machine was only partly available that day - to search again)
				//
				// the list also has påskafton (Easter Eve) and pingstafton (Whitsun Eve), which are not in the RIX definition, as they are always on a Saturday:
				// we keep them, as we keep the holidays on weekend days (see substitute and add_substitutes in calendar.h), so they are in the generated part as well
				// (from the Finance Sweden list, not from the RIX definition) - so the known and the generated parts agree
				//
				// SWESTR is published "every banking day" (https://www.riksbank.se/en-gb/statistics/swestr/process-for-the-publication-of-swestr/),
				// its averages and index too (Regel för administration av Swestr, section 1: « Riksbanken ska varje bankdag tillhandahålla noteringar för Swestr »)
				//
				// to check later: the move of RIX-RTGS to the Eurosystem's T2 platform (agreement of November 25, 2026, target February 2030) might change the banking days

				const auto _EasterEve = offset_holiday{ &_Easter, days{ -1 } }; // påskafton (from the Finance Sweden list), always a Saturday
				const auto _WhitsunEve = offset_holiday{ &_Easter, days{ 48 } }; // pingstafton (from the Finance Sweden list), always a Saturday
				const auto _MidsummerEve = offset_holiday{ &Stockholm::_MidsummerDay, days{ -1 } }; // midsommarafton, the Friday from June 19 to June 25

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto eves = annual_holiday_storage{
						&_EasterEve, // påskafton (from the Finance Sweden list)
						&_WhitsunEve, // pingstafton (from the Finance Sweden list)
						&_MidsummerEve, // midsommarafton
						&ChristmasEve, // julafton
						&NewYearsEve // nyårsafton
					};

					return Stockholm::_make_generated_schedule(period) | make_holiday_schedule(period, eves);
				}


				// 2012: no currently known source - the dates from the rules (the same as generated)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // Nyårsdagen
					2012y / January / 6d, // Trettondedag jul
					2012y / April / 6d, // Långfredagen
					2012y / April / 7d, // Påskafton
					2012y / April / 8d, // Påskdagen
					2012y / April / 9d, // Annandag påsk
					2012y / May / 1d, // Första maj
					2012y / May / 17d, // Kristi himmelsfärds dag
					2012y / May / 26d, // Pingstafton
					2012y / May / 27d, // Pingstdagen
					2012y / June / 6d, // Nationaldagen
					2012y / June / 22d, // Midsommarafton
					2012y / June / 23d, // Midsommardagen
					2012y / November / 3d, // Alla helgons dag
					2012y / December / 24d, // Julafton
					2012y / December / 25d, // Juldagen
					2012y / December / 26d, // Annandag jul
					2012y / December / 31d, // Nyårsafton
				};

				// 2013: no currently known source - the dates from the rules (the same as generated)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // Nyårsdagen
					2013y / January / 6d, // Trettondedag jul
					2013y / March / 29d, // Långfredagen
					2013y / March / 30d, // Påskafton
					2013y / March / 31d, // Påskdagen
					2013y / April / 1d, // Annandag påsk
					2013y / May / 1d, // Första maj
					2013y / May / 9d, // Kristi himmelsfärds dag
					2013y / May / 18d, // Pingstafton
					2013y / May / 19d, // Pingstdagen
					2013y / June / 6d, // Nationaldagen
					2013y / June / 21d, // Midsommarafton
					2013y / June / 22d, // Midsommardagen
					2013y / November / 2d, // Alla helgons dag
					2013y / December / 24d, // Julafton
					2013y / December / 25d, // Juldagen
					2013y / December / 26d, // Annandag jul
					2013y / December / 31d, // Nyårsafton
				};

				// 2014: no currently known source - the dates from the rules (the same as generated)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // Nyårsdagen
					2014y / January / 6d, // Trettondedag jul
					2014y / April / 18d, // Långfredagen
					2014y / April / 19d, // Påskafton
					2014y / April / 20d, // Påskdagen
					2014y / April / 21d, // Annandag påsk
					2014y / May / 1d, // Första maj
					2014y / May / 29d, // Kristi himmelsfärds dag
					2014y / June / 6d, // Nationaldagen
					2014y / June / 7d, // Pingstafton
					2014y / June / 8d, // Pingstdagen
					2014y / June / 20d, // Midsommarafton
					2014y / June / 21d, // Midsommardagen
					2014y / November / 1d, // Alla helgons dag
					2014y / December / 24d, // Julafton
					2014y / December / 25d, // Juldagen
					2014y / December / 26d, // Annandag jul
					2014y / December / 31d, // Nyårsafton
				};

				// 2015: no currently known source - the dates from the rules (the same as generated)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // Nyårsdagen
					2015y / January / 6d, // Trettondedag jul
					2015y / April / 3d, // Långfredagen
					2015y / April / 4d, // Påskafton
					2015y / April / 5d, // Påskdagen
					2015y / April / 6d, // Annandag påsk
					2015y / May / 1d, // Första maj
					2015y / May / 14d, // Kristi himmelsfärds dag
					2015y / May / 23d, // Pingstafton
					2015y / May / 24d, // Pingstdagen
					2015y / June / 6d, // Nationaldagen
					2015y / June / 19d, // Midsommarafton
					2015y / June / 20d, // Midsommardagen
					2015y / October / 31d, // Alla helgons dag
					2015y / December / 24d, // Julafton
					2015y / December / 25d, // Juldagen
					2015y / December / 26d, // Annandag jul
					2015y / December / 31d, // Nyårsafton
				};

				// 2016: no currently known source - the dates from the rules (the same as generated)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // Nyårsdagen
					2016y / January / 6d, // Trettondedag jul
					2016y / March / 25d, // Långfredagen
					2016y / March / 26d, // Påskafton
					2016y / March / 27d, // Påskdagen
					2016y / March / 28d, // Annandag påsk
					2016y / May / 1d, // Första maj
					2016y / May / 5d, // Kristi himmelsfärds dag
					2016y / May / 14d, // Pingstafton
					2016y / May / 15d, // Pingstdagen
					2016y / June / 6d, // Nationaldagen
					2016y / June / 24d, // Midsommarafton
					2016y / June / 25d, // Midsommardagen
					2016y / November / 5d, // Alla helgons dag
					2016y / December / 24d, // Julafton
					2016y / December / 25d, // Juldagen
					2016y / December / 26d, // Annandag jul
					2016y / December / 31d, // Nyårsafton
				};

				// "bankfria dagar 2017" (no publication date on the page; the first Wayback capture is of January 30, 2017), https://web.archive.org/web/20170130091228/http://www.swedishbankers.se/foer-bankkunder/oevriga-fraagor/bankfria-dagar-2017/
				// (this edition lists the days on weekdays only, apart from Nyårsdagen on a Sunday: the days on a weekend in 2017 which are not in it are added below
				// as generated, to be consistent with the other years - they have no source)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // Nyårsdagen
					2017y / January / 6d, // Trettondedag jul
					2017y / April / 14d, // Långfredagen
					2017y / April / 15d, // Påskafton - not in the list (no source), as generated
					2017y / April / 16d, // Påskdagen - not in the list (no source), as generated
					2017y / April / 17d, // Annandag påsk
					2017y / May / 1d, // Första maj
					2017y / May / 25d, // Kristi himmelsfärds dag
					2017y / June / 3d, // Pingstafton - not in the list (no source), as generated
					2017y / June / 4d, // Pingstdagen - not in the list (no source), as generated
					2017y / June / 6d, // Nationaldagen
					2017y / June / 23d, // Midsommarafton
					2017y / June / 24d, // Midsommardagen - not in the list (no source), as generated
					2017y / November / 4d, // Alla helgons dag - not in the list (no source), as generated
					2017y / December / 24d, // Julafton - not in the list (no source), as generated
					2017y / December / 25d, // Juldagen
					2017y / December / 26d, // Annandag jul
					2017y / December / 31d, // Nyårsafton - not in the list (no source), as generated
				};

				// 2018: no currently known source - the dates from the rules (the same as generated)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // Nyårsdagen
					2018y / January / 6d, // Trettondedag jul
					2018y / March / 30d, // Långfredagen
					2018y / March / 31d, // Påskafton
					2018y / April / 1d, // Påskdagen
					2018y / April / 2d, // Annandag påsk
					2018y / May / 1d, // Första maj
					2018y / May / 10d, // Kristi himmelsfärds dag
					2018y / May / 19d, // Pingstafton
					2018y / May / 20d, // Pingstdagen
					2018y / June / 6d, // Nationaldagen
					2018y / June / 22d, // Midsommarafton
					2018y / June / 23d, // Midsommardagen
					2018y / November / 3d, // Alla helgons dag
					2018y / December / 24d, // Julafton
					2018y / December / 25d, // Juldagen
					2018y / December / 26d, // Annandag jul
					2018y / December / 31d, // Nyårsafton
				};

				// 2019: no currently known source - the dates from the rules (the same as generated)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // Nyårsdagen
					2019y / January / 6d, // Trettondedag jul
					2019y / April / 19d, // Långfredagen
					2019y / April / 20d, // Påskafton
					2019y / April / 21d, // Påskdagen
					2019y / April / 22d, // Annandag påsk
					2019y / May / 1d, // Första maj
					2019y / May / 30d, // Kristi himmelsfärds dag
					2019y / June / 6d, // Nationaldagen
					2019y / June / 8d, // Pingstafton
					2019y / June / 9d, // Pingstdagen
					2019y / June / 21d, // Midsommarafton
					2019y / June / 22d, // Midsommardagen
					2019y / November / 2d, // Alla helgons dag
					2019y / December / 24d, // Julafton
					2019y / December / 25d, // Juldagen
					2019y / December / 26d, // Annandag jul
					2019y / December / 31d, // Nyårsafton
				};

				// 2020: no currently known source - the dates from the rules (the same as generated)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // Nyårsdagen
					2020y / January / 6d, // Trettondedag jul
					2020y / April / 10d, // Långfredagen
					2020y / April / 11d, // Påskafton
					2020y / April / 12d, // Påskdagen
					2020y / April / 13d, // Annandag påsk
					2020y / May / 1d, // Första maj
					2020y / May / 21d, // Kristi himmelsfärds dag
					2020y / May / 30d, // Pingstafton
					2020y / May / 31d, // Pingstdagen
					2020y / June / 6d, // Nationaldagen
					2020y / June / 19d, // Midsommarafton
					2020y / June / 20d, // Midsommardagen
					2020y / October / 31d, // Alla helgons dag
					2020y / December / 24d, // Julafton
					2020y / December / 25d, // Juldagen
					2020y / December / 26d, // Annandag jul
					2020y / December / 31d, // Nyårsafton
				};

				// 2021: no currently known source - the dates from the rules (the same as generated)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // Nyårsdagen
					2021y / January / 6d, // Trettondedag jul
					2021y / April / 2d, // Långfredagen
					2021y / April / 3d, // Påskafton
					2021y / April / 4d, // Påskdagen
					2021y / April / 5d, // Annandag påsk
					2021y / May / 1d, // Första maj
					2021y / May / 13d, // Kristi himmelsfärds dag
					2021y / May / 22d, // Pingstafton
					2021y / May / 23d, // Pingstdagen
					2021y / June / 6d, // Nationaldagen
					2021y / June / 25d, // Midsommarafton
					2021y / June / 26d, // Midsommardagen
					2021y / November / 6d, // Alla helgons dag
					2021y / December / 24d, // Julafton
					2021y / December / 25d, // Juldagen
					2021y / December / 26d, // Annandag jul
					2021y / December / 31d, // Nyårsafton
				};

				// "Bankfria helgdagar 2022" (published on January 3, 2022), https://web.archive.org/web/20221106094612/https://www.swedishbankers.se/foer-bankkunder/oevriga-fraagor/bankfria-helgdagar-2022/
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // Nyårsdagen
					2022y / January / 6d, // Trettondedag jul
					2022y / April / 15d, // Långfredagen
					2022y / April / 16d, // Påskafton
					2022y / April / 17d, // Påskdagen
					2022y / April / 18d, // Annandag påsk
					2022y / May / 1d, // Första maj
					2022y / May / 26d, // Kristi himmelsfärds dag
					2022y / June / 4d, // Pingstafton
					2022y / June / 5d, // Pingstdagen
					2022y / June / 6d, // Nationaldagen
					2022y / June / 24d, // Midsommarafton
					2022y / June / 25d, // Midsommardagen
					2022y / November / 5d, // Alla helgons dag
					2022y / December / 24d, // Julafton
					2022y / December / 25d, // Juldagen
					2022y / December / 26d, // Annandag jul
					2022y / December / 31d, // Nyårsafton
				};

				// "Bankfria helgdagar 2023" (published on January 9, 2023), https://web.archive.org/web/20231206142739/https://www.swedishbankers.se/foer-bankkunder/oevriga-fraagor/bankfria-helgdagar-2023/
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // Nyårsdagen
					2023y / January / 6d, // Trettondedag jul
					2023y / April / 7d, // Långfredagen
					2023y / April / 8d, // Påskafton
					2023y / April / 9d, // Påskdagen
					2023y / April / 10d, // Annandag påsk
					2023y / May / 1d, // Första maj
					2023y / May / 18d, // Kristi himmelsfärds dag
					2023y / May / 27d, // Pingstafton
					2023y / May / 28d, // Pingstdagen
					2023y / June / 6d, // Nationaldagen
					2023y / June / 23d, // Midsommarafton
					2023y / June / 24d, // Midsommardagen
					2023y / November / 4d, // Alla helgons dag
					2023y / December / 24d, // Julafton
					2023y / December / 25d, // Juldagen
					2023y / December / 26d, // Annandag jul
					2023y / December / 31d, // Nyårsafton
				};

				// "Bankfria helgdagar 2024" (published on January 12, 2024), https://web.archive.org/web/20240420225204/https://www.swedishbankers.se/foer-bankkunder/oevriga-fraagor/bankfria-helgdagar-2024/
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // Nyårsdagen
					2024y / January / 6d, // Trettondedag jul
					2024y / March / 29d, // Långfredagen
					2024y / March / 30d, // Påskafton
					2024y / March / 31d, // Påskdagen
					2024y / April / 1d, // Annandag påsk
					2024y / May / 1d, // Första maj
					2024y / May / 9d, // Kristi himmelsfärds dag
					2024y / May / 18d, // Pingstafton
					2024y / May / 19d, // Pingstdagen
					2024y / June / 6d, // Nationaldagen
					2024y / June / 21d, // Midsommarafton
					2024y / June / 22d, // Midsommardagen
					2024y / November / 2d, // Alla helgons dag
					2024y / December / 24d, // Julafton
					2024y / December / 25d, // Juldagen
					2024y / December / 26d, // Annandag jul
					2024y / December / 31d, // Nyårsafton
				};

				// "Bankfria helgdagar 2025" (published on January 9, 2025), https://web.archive.org/web/20250114173541/https://www.financesweden.se/for-bankkunder/oevriga-fragor/bankfria-helgdagar-2025/
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // Nyårsdagen
					2025y / January / 6d, // Trettondedag jul
					2025y / April / 18d, // Långfredagen
					2025y / April / 19d, // Påskafton
					2025y / April / 20d, // Påskdagen
					2025y / April / 21d, // Annandag påsk
					2025y / May / 1d, // Första maj
					2025y / May / 29d, // Kristi himmelsfärds dag
					2025y / June / 6d, // Nationaldagen
					2025y / June / 7d, // Pingstafton
					2025y / June / 8d, // Pingstdagen
					2025y / June / 20d, // Midsommarafton
					2025y / June / 21d, // Midsommardagen
					2025y / November / 1d, // Alla helgons dag
					2025y / December / 24d, // Julafton
					2025y / December / 25d, // Juldagen
					2025y / December / 26d, // Annandag jul
					2025y / December / 31d, // Nyårsafton
				};

				// "Bankfria helgdagar 2026" (published on January 26, 2026; the same 2026 dates again in "Bankfria helgdagar 2026 och 2027", published on November 30, 2026, https://www.financesweden.se/for-bankkunder/oevriga-fragor/bankfria-helgdagar-2026-och-2027/), https://web.archive.org/web/20260126173525/https://www.financesweden.se/for-bankkunder/oevriga-fragor/bankfria-helgdagar-2026/
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // Nyårsdagen
					2026y / January / 6d, // Trettondedag jul
					2026y / April / 3d, // Långfredagen
					2026y / April / 4d, // Påskafton
					2026y / April / 5d, // Påskdagen
					2026y / April / 6d, // Annandag påsk
					2026y / May / 1d, // Första maj
					2026y / May / 14d, // Kristi himmelsfärds dag
					2026y / May / 23d, // Pingstafton
					2026y / May / 24d, // Pingstdagen
					2026y / June / 6d, // Nationaldagen
					2026y / June / 19d, // Midsommarafton
					2026y / June / 20d, // Midsommardagen
					2026y / October / 31d, // Alla helgons dag
					2026y / December / 24d, // Julafton
					2026y / December / 25d, // Juldagen
					2026y / December / 26d, // Annandag jul
					2026y / December / 31d, // Nyårsafton
				};

				// "Bankfria helgdagar 2026 och 2027" (published on November 30, 2026), https://www.financesweden.se/for-bankkunder/oevriga-fragor/bankfria-helgdagar-2026-och-2027/
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // Nyårsdagen
					2027y / January / 6d, // Trettondedag jul
					2027y / March / 26d, // Långfredagen
					2027y / March / 27d, // Påskafton
					2027y / March / 28d, // Påskdagen
					2027y / March / 29d, // Annandag påsk
					2027y / May / 1d, // Första maj
					2027y / May / 6d, // Kristi himmelsfärds dag
					2027y / May / 15d, // Pingstafton
					2027y / May / 16d, // Pingstdagen
					2027y / June / 6d, // Nationaldagen
					2027y / June / 25d, // Midsommarafton
					2027y / June / 26d, // Midsommardagen
					2027y / November / 6d, // Alla helgons dag
					2027y / December / 24d, // Julafton
					2027y / December / 25d, // Juldagen
					2027y / December / 26d, // Annandag jul
					2027y / December / 31d, // Nyårsafton
				};


				// the known schedules, by announcement (see make_Riksbank_calendar_versions below) - from 2012, with the years with no currently known source (see above) from the rules

				static auto _make_known_schedule_1() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017,
					});
				}

				static auto _make_known_schedule_2() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022,
					});
				}

				static auto _make_known_schedule_3() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023,
					});
				}

				static auto _make_known_schedule_4() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023, _2024,
					});
				}

				static auto _make_known_schedule_5() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023, _2024, _2025,
					});
				}

				static auto _make_known_schedule_6() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023, _2024, _2025, _2026,
					});
				}

				static auto _make_known_schedule_7() -> schedule
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027,
					});
				}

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



			// the Riksbank's banking days (see Riksbank above), from 2012 - might move to fin-calendar
			// (built from the Stockholm rules, so a new Stockholm version would need a new version here too)
			auto make_Riksbank_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_1() +
					Riksbank::_make_generated_schedule(util::years_period{ 2018y, Epoch.get_until().year() })
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_2() +
					Riksbank::_make_generated_schedule(util::years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_3() +
					Riksbank::_make_generated_schedule(util::years_period{ 2024y, Epoch.get_until().year() })
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_4() +
					Riksbank::_make_generated_schedule(util::years_period{ 2025y, Epoch.get_until().year() })
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_5() +
					Riksbank::_make_generated_schedule(util::years_period{ 2026y, Epoch.get_until().year() })
				};

				auto cal6 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_6() +
					Riksbank::_make_generated_schedule(util::years_period{ 2027y, Epoch.get_until().year() })
				};

				auto cal7 = calendar{
					SaturdaySundayWeekend,
					Riksbank::_make_known_schedule_7() +
					Riksbank::_make_generated_schedule(util::years_period{ 2028y, Epoch.get_until().year() })
				};

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h) - the Bankföreningen / Finance Sweden lists:
				// 1 - 2017 (publication date not on the page: the first Wayback capture, January 30, 2017)
				// 2 - 2022, published on January 3, 2022
				// 3 - 2023, published on January 9, 2023
				// 4 - 2024, published on January 12, 2024
				// 5 - 2025, published on January 9, 2025
				// 6 - 2026, published on January 26, 2026
				// 7 - 2026 and 2027, published on November 30, 2026
				// (all of them give the same dates as the generated ones, so the registry keeps 0 only)
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2017y / January / 30d, std::move(cal1) },
					{ 2022y / January / 3d, std::move(cal2) },
					{ 2023y / January / 9d, std::move(cal3) },
					{ 2024y / January / 12d, std::move(cal4) },
					{ 2025y / January / 9d, std::move(cal5) },
					{ 2026y / January / 26d, std::move(cal6) },
					{ 2026y / November / 30d, std::move(cal7) },
				};
			}

		}

	}

}
