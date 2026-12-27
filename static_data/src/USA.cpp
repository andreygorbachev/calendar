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
#include "cyclical_holiday.h"

#include <known_schedule.h>

#include <period.h>
#include <schedule.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <business_day_adjusters.h>
#include <calendar.h>

#include <utility>
#include <chrono>
#include <vector>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		using _registry::make_known_schedule;


		namespace USA // or should it be Americal? or America/USA? (to be consistent with tzdata)
		{

			constexpr auto _MartinLutherKing = weekday_indexed_holiday{ January / Monday[3] }; // Birthday Of Martin Luther King, Jr.
			constexpr auto _Washington = weekday_indexed_holiday{ February / Monday[3] }; // Washington's Birthday
			constexpr auto _MemorialDay = weekday_last_holiday{ May / Monday[last] };
			constexpr auto _Juneteenth = named_holiday{ June / 19d }; // Emancipation Day
			constexpr auto _IndependenceDay = named_holiday{ July / 4d };
			constexpr auto _LaborDay = weekday_indexed_holiday{ September / Monday[1] };
			constexpr auto _ColumbusDay = weekday_indexed_holiday{ October / Monday[2] };
			constexpr auto _VeteransDay = named_holiday{ November / 11d };
			constexpr auto _ThanksgivingDay = weekday_indexed_holiday{ November / Thursday[4] };

			constexpr auto _InaugurationDay = cyclical_holiday{
				named_holiday{ January / 20d },
				1965y,
				years{ 4 }
			};


			// is it better to generate holidays for all dates (including known),
			// but adjust them from time to time for "unexpected" non-business days, like hurricane?


			namespace Federal
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Juneteenth, a new rule from 2021 - signed into law on June 17, 2021 (Pub. L. 117-17)

				const auto _2010 = schedule{ // only the last day of 2010 is covered, as New Year's Day 2011 (a Saturday) is observed on it
					days_period{ 2010y / December / 31d, 2010y / December / 31d },
					schedule::dates{ 2010y / December / 31d } // New Year's Day
				};

				const auto _2011 = schedule::dates
				{
					2011y / January / 17d, // Birthday of Martin Luther King, Jr.
					2011y / February / 21d, // Washington’s Birthday
					2011y / May / 30d, // Memorial Day
					2011y / July / 4d, // Independence Day
					2011y / September / 5d, // Labor Day
					2011y / October / 10d, // Columbus Day
					2011y / November / 11d, // Veterans Day
					2011y / November / 24d, // Thanksgiving Day
					2011y / December / 26d // Christmas Day
				};

				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year's Day
					2012y / January / 16d, // Birthday of Martin Luther King, Jr.
					2012y / February / 20d, // Washington’s Birthday
					2012y / May / 28d, // Memorial Day
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					2012y / November / 12d, // Veterans Day
					2012y / November / 22d, // Thanksgiving Day
					2012y / December / 25d // Christmas Day
				};
				
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 21d, // Birthday of Martin Luther King, Jr.
					2013y / February / 18d, // Washington’s Birthday
					2013y / May / 27d, // Memorial Day
					2013y / July / 4d, // Independence Day
					2013y / September / 2d, // Labor Day
					2013y / October / 14d, // Columbus Day
					2013y / November / 11d, // Veterans Day
					2013y / November / 28d, // Thanksgiving Day
					2013y / December / 25d // Christmas Day
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 20d, // Birthday of Martin Luther King, Jr.
					2014y / February / 17d, // Washington’s Birthday
					2014y / May / 26d, // Memorial Day
					2014y / July / 4d, // Independence Day
					2014y / September / 1d, // Labor Day
					2014y / October / 13d, // Columbus Day
					2014y / November / 11d, // Veterans Day
					2014y / November / 27d, // Thanksgiving Day
					2014y / December / 25d // Christmas Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 19d, // Birthday of Martin Luther King, Jr.
					2015y / February / 16d, // Washington’s Birthday
					2015y / May / 25d, // Memorial Day
					2015y / July / 3d, // Independence Day
					2015y / September / 7d, // Labor Day
					2015y / October / 12d, // Columbus Day
					2015y / November / 11d, // Veterans Day
					2015y / November / 26d, // Thanksgiving Day
					2015y / December / 25d // Christmas Day
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 18d, // Birthday of Martin Luther King, Jr.
					2016y / February / 15d, // Washington’s Birthday
					2016y / May / 30d, // Memorial Day
					2016y / July / 4d, // Independence Day
					2016y / September / 5d, // Labor Day
					2016y / October / 10d, // Columbus Day
					2016y / November / 11d, // Veterans Day
					2016y / November / 24d, // Thanksgiving Day
					2016y / December / 26d // Christmas Day
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day
					2017y / January / 16d, // Birthday of Martin Luther King, Jr.
					2017y / February / 20d, // Washington’s Birthday
					2017y / May / 29d, // Memorial Day
					2017y / July / 4d, // Independence Day
					2017y / September / 4d, // Labor Day
					2017y / October / 9d, // Columbus Day
					2017y / November / 10d, // Veterans Day
					2017y / November / 23d, // Thanksgiving Day
					2017y / December / 25d // Christmas Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 15d, // Birthday of Martin Luther King, Jr.
					2018y / February / 19d, // Washington’s Birthday
					2018y / May / 28d, // Memorial Day
					2018y / July / 4d, // Independence Day
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 12d, // Veterans Day
					2018y / November / 22d, // Thanksgiving Day
					2018y / December / 25d // Christmas Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 21d, // Birthday of Martin Luther King, Jr.
					2019y / February / 18d, // Washington’s Birthday
					2019y / May / 27d, // Memorial Day
					2019y / July / 4d, // Independence Day
					2019y / September / 2d, // Labor Day
					2019y / October / 14d, // Columbus Day
					2019y / November / 11d, // Veterans Day
					2019y / November / 28d, // Thanksgiving Day
					2019y / December / 25d // Christmas Day
				};

				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 20d, // Birthday of Martin Luther King, Jr.
					2020y / February / 17d, // Washington’s Birthday
					2020y / May / 25d, // Memorial Day
					2020y / July / 3d, // Independence Day
					2020y / September / 7d, // Labor Day
					2020y / October / 12d, // Columbus Day
					2020y / November / 11d, // Veterans Day
					2020y / November / 26d, // Thanksgiving Day
					2020y / December / 25d // Christmas Day
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 18d, // Birthday of Martin Luther King, Jr.
					2021y / February / 15d, // Washington’s Birthday
					2021y / May / 31d, // Memorial Day
					2021y / June / 18d, // Juneteenth National Independence Day
					2021y / July / 5d, // Independence Day
					2021y / September / 6d, // Labor Day
					2021y / October / 11d, // Columbus Day
					2021y / November / 11d, // Veterans Day
					2021y / November / 25d, // Thanksgiving Day
					2021y / December / 24d, // Christmas Day
					2021y / December / 31d // New Year's Day (January 1, 2022 is a Saturday)
				};

				const auto _2022 = schedule::dates
				{
					2022y / January / 17d, // Birthday of Martin Luther King, Jr.
					2022y / February / 21d, // Washington’s Birthday
					2022y / May / 30d, // Memorial Day
					2022y / June / 20d, // Juneteenth National Independence Day
					2022y / July / 4d, // Independence Day
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 11d, // Veterans Day
					2022y / November / 24d, // Thanksgiving Day
					2022y / December / 26d // Christmas Day
				};

				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day
					2023y / January / 16d, // Birthday of Martin Luther King, Jr.
					2023y / February / 20d, // Washington’s Birthday
					2023y / May / 29d, // Memorial Day
					2023y / June / 19d, // Juneteenth National Independence Day
					2023y / July / 4d, // Independence Day
					2023y / September / 4d, // Labor Day
					2023y / October / 9d, // Columbus Day
					2023y / November / 10d, // Veterans Day
					2023y / November / 23d, // Thanksgiving Day
					2023y / December / 25d // Christmas Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 15d, // Birthday of Martin Luther King, Jr.
					2024y / February / 19d, // Washington’s Birthday
					2024y / May / 27d, // Memorial Day
					2024y / June / 19d, // Juneteenth National Independence Day
					2024y / July / 4d, // Independence Day
					2024y / September / 2d, // Labor Day
					2024y / October / 14d, // Columbus Day
					2024y / November / 11d, // Veterans Day
					2024y / November / 28d, // Thanksgiving Day
					2024y / December / 25d // Christmas Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 20d, // Birthday of Martin Luther King, Jr.
					2025y / February / 17d, // Washington’s Birthday
					2025y / May / 26d, // Memorial Day
					2025y / June / 19d, // Juneteenth National Independence Day
					2025y / July / 4d, // Independence Day
					2025y / September / 1d, // Labor Day
					2025y / October / 13d, // Columbus Day
					2025y / November / 11d, // Veterans Day
					2025y / November / 27d, // Thanksgiving Day
					2025y / December / 25d // Christmas Day
				};

				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 19d, // Birthday of Martin Luther King, Jr.
					2026y / February / 16d, // Washington’s Birthday
					2026y / May / 25d, // Memorial Day
					2026y / June / 19d, // Juneteenth National Independence Day
					2026y / July / 3d, // Independence Day
					2026y / September / 7d, // Labor Day
					2026y / October / 12d, // Columbus Day
					2026y / November / 11d, // Veterans Day
					2026y / November / 26d, // Thanksgiving Day
					2026y / December / 25d // Christmas Day
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 18d, // Birthday of Martin Luther King, Jr.
					2027y / February / 15d, // Washington’s Birthday
					2027y / May / 31d, // Memorial Day
					2027y / June / 18d, // Juneteenth National Independence Day
					2027y / July / 5d, // Independence Day
					2027y / September / 6d, // Labor Day
					2027y / October / 11d, // Columbus Day
					2027y / November / 11d, // Veterans Day
					2027y / November / 25d, // Thanksgiving Day
					2027y / December / 24d, // Christmas Day
					2027y / December / 31d // New Year's Day (January 1, 2028 is a Saturday)
				};

				const auto _2028 = schedule::dates
				{
					2028y / January / 17d, // Birthday of Martin Luther King, Jr.
					2028y / February / 21d, // Washington’s Birthday
					2028y / May / 29d, // Memorial Day
					2028y / June / 19d, // Juneteenth National Independence Day
					2028y / July / 4d, // Independence Day
					2028y / September / 4d, // Labor Day
					2028y / October / 9d, // Columbus Day
					2028y / November / 10d, // Veterans Day
					2028y / November / 23d, // Thanksgiving Day
					2028y / December / 25d // Christmas Day
				};

				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 15d, // Birthday of Martin Luther King, Jr.
					2029y / February / 19d, // Washington’s Birthday
					2029y / May / 28d, // Memorial Day
					2029y / June / 19d, // Juneteenth National Independence Day
					2029y / July / 4d, // Independence Day
					2029y / September / 3d, // Labor Day
					2029y / October / 8d, // Columbus Day
					2029y / November / 12d, // Veterans Day
					2029y / November / 22d, // Thanksgiving Day
					2029y / December / 25d // Christmas Day
				};

				const auto _2030 = schedule::dates
				{
					2030y / January / 1d, // New Year's Day
					2030y / January / 21d, // Birthday of Martin Luther King, Jr.
					2030y / February / 18d, // Washington’s Birthday
					2030y / May / 27d, // Memorial Day
					2030y / June / 19d, // Juneteenth National Independence Day
					2030y / July / 4d, // Independence Day
					2030y / September / 2d, // Labor Day
					2030y / October / 14d, // Columbus Day
					2030y / November / 11d, // Veterans Day
					2030y / November / 28d, // Thanksgiving Day
					2030y / December / 25d // Christmas Day
				};
					
				static auto _make_known_schedule_0() -> schedule // before Juneteenth
				{
					return _2010 + make_known_schedule({
						_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020,
					}); // the later years are not here, as their lists are by the new rule (with Juneteenth)
				}

				static auto _make_known_schedule_1() -> schedule // after Juneteenth
				{
					return _2010 + make_known_schedule({
						_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
						_2030,
					});
				}

				// from the same documentation:
				// 
				// *This holiday is designated as "Washington’s Birthday" in section 6103(a)of title 5 of the United States Code,
				// which is the law that specifies holidays for Federal employees.Though other institutions such as state and
				// local governments and private businesses may use other names, it is our policy to always refer to holidays
				// by the names designated in the law.
				//
				// ** If a holiday falls on a Saturday, for most Federal employees, the preceding Friday will be treated as a holiday
				// for pay and leave purposes. (See 5 U.S.C. 6103(b).) If a holiday falls on a Sunday, for most Federal employees,
				// the following Monday will be treated as a holiday for pay and leave purposes.
				// (See Section 3(a)of Executive Order 11582, February 11, 1971.)
				// See also our Federal Holidays – "In Lieu Of" Determination Fact Sheet at
				// https ://www.opm.gov/policy-data-oversight/pay-leave/work-schedules/fact-sheets/Federal-Holidays-In-Lieu-Of-Determination.


				static auto _make_generated_schedule_0() -> schedule // before Juneteenth
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing,
						&_Washington,
						&_MemorialDay,
						&_IndependenceDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay,
						&ChristmasDay
					};

					const auto s = make_holiday_schedule(
						util::years_period{ 2021y, Epoch.get_until().year() },
						rules
					);

					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Nearest);

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_1() -> schedule // after Juneteenth
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing,
						&_Washington,
						&_MemorialDay,
						&_Juneteenth,
						&_IndependenceDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay,
						&ChristmasDay
					}; // we can make it from 0

					const auto s = make_holiday_schedule(
						util::years_period{ 2031y, Epoch.get_until().year() },
						rules
					);

					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Nearest);

					return cal.get_schedule();
				}

			}


			namespace Washington
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Juneteenth (as for Federal above)

				// the sources of the dates of Inauguration Day (OPM, retrieved 27 December 2026):
				// 2013 - CPM 2013-01 of January 3, 2013 (January 20 is a Sunday, so the holiday is on January 21, as is the Birthday of Martin Luther King, Jr.):
				//        https://www.opm.gov/chcoc/transmittals/2013/monday-january-21-2013-%E2%80%93-birthday-martin-luther-king-jr-and-inauguration-day-holidays_508_0.pdf
				// 2017 - CPM 2016-18 of December 2, 2016:
				//        https://www.opm.gov/chcoc/transmittals/2016/federal-holidays-HR-flexibilities-employees-located-dc-area-during-week-inauguration_508_0.pdf
				// 2021 - CPM 2020-17 of December 17, 2020:
				//        https://www.opm.gov/chcoc/transmittals/2020/federal-holidays-and-human-resources-flexibilities-employees-located-washington-dc-area-508.pdf
				// 2025 - CPM 2025-03 of January 10, 2025 (also the Birthday of Martin Luther King, Jr.):
				//        https://www.opm.gov/chcoc/transmittals/2025/CPM%202025-03%20HR%20Flexibilities%20During%20Inauguration%20Week.pdf
				// 2029 - the note for 2029 (January 20 is a Saturday, and no other day is a holiday in its place):
				//        https://www.opm.gov/policy-data-oversight/pay-leave/federal-holidays/#url=2029

				static auto _make_known_schedule_0() -> schedule // before Juneteenth
				{
					const auto inauguration_days = schedule::dates{ // observed
						2013y / January / 21d,
						2017y / January / 20d,
					};

					return Federal::_make_known_schedule_0() | schedule{ inauguration_days };
				}

				static auto _make_known_schedule_1() -> schedule // after Juneteenth
				{
					const auto inauguration_days = schedule::dates{ // observed
						2013y / January / 21d,
						2017y / January / 20d,
						2021y / January / 20d,
						2025y / January / 20d,
						2029y / January / 20d, // a Saturday
					};

					return Federal::_make_known_schedule_1() | schedule{ inauguration_days };
				}

				// from the same documentation:
				//
				// *This holiday is designated as "Inauguration Day" in section 6103(c) of title 5 of the United States Code,
				// which is the law that specifies holidays for Federal employees.
				// Federal employees in the Washington, DC, area are entitled to a holiday on the day a President is inaugurated
				// on January 20th for each fourth year after 1965.
				//
				// when January 20 is a Sunday, the holiday is on the next day, but when it is a Saturday, no other day is a holiday in its place:
				// the rule which moves the other holidays to a Friday does not apply to it
				// (OPM on 2029, see the sources above, and on 2001, CPM 2000-16 of November 27, 2000, which refers to 51 Comp. Gen. 586 (1972):
				// https://www.opm.gov/chcoc/transmittals/2000/christmas-day-2000-new-year%E2%80%99s-day-2001-and-inauguration-day_508.pdf, retrieved 27 December 2026)

				static auto _add_inauguration_days(const schedule& s) -> schedule
				{
					const auto rules = annual_holiday_storage{ &_InaugurationDay };

					const auto& p = s.get_period();
					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(util::years_period{ p.get_from().year(), p.get_until().year() }, rules)
					};
					cal.substitute(SundayFollowing);

					return s | cal.get_schedule();
				}

				static auto _make_generated_schedule_0() -> schedule // before Juneteenth
				{
					return _add_inauguration_days(Federal::_make_generated_schedule_0());
				}

				static auto _make_generated_schedule_1() -> schedule // after Juneteenth
				{
					return _add_inauguration_days(Federal::_make_generated_schedule_1());
				}

			}


			// New York (State) public holidays - a state named by its city, as for the Australian states, consistent with tzdata (see the naming conventions in static_data.h)
			// from General Construction Law section 24 (https://www.nysenate.gov/legislation/laws/GCN/24, retrieved 19 December 2026), which lists
			// New Year's Day (January 1), Dr. Martin Luther King, Jr. Day (third Monday of January), Lincoln's Birthday (February 12),
			// Washington's Birthday (third Monday of February), Memorial Day (last Monday of May), Flag Day (second Sunday of June), Juneteenth (June 19),
			// Independence Day (July 4), Labor Day (first Monday of September), Columbus Day (second Monday of October), Veterans' Day (November 11),
			// Thanksgiving Day (fourth Thursday of November), Christmas Day (December 25), "and if any of such days except Flag day is Sunday, the next day thereafter",
			// each general election day (the Tuesday after the first Monday of November, every year), and the days appointed by the President or the Governor
			// "as a day of general thanksgiving, general fasting and prayer, or other general religious observances"
			// - a holiday falling on a Sunday remains a public holiday and the next day is a public holiday as well, so both are included
			//   (as for the additional days in Australia/Sydney); a holiday falling on a Saturday is not moved (and only a half-holiday from noon applies to other Saturdays)
			// - Juneteenth was added by chapter 249 of the laws of 2020 (https://www.nysenate.gov/legislation/bills/2019/S8598), signed and in effect on October 14, 2020
			// - New York's Department of Financial Services publishes the list every year as "Public Holidays on Which Banks May Be Closed"
			//   (e.g. https://www.dfs.ny.gov/industry-guidance/bank-holidays-2026), with a note that
			//   "Lincoln's Birthday and Election Day are not holidays on which the New York State Department of Financial Services or the Federal Reserve Bank of New York are closed",
			//   so a "banks authorized or required by law to close" definition of a New York business day follows this calendar,
			//   while a "banks open for general business" one (ISDA, SOFR swap payments) follows the holidays of the Federal Reserve Bank of New York
			// - New York City public schools and city offices close on Election Day as well, but the city has no public holidays of its own in law
			// - days appointed by the President: national days of mourning (June 11, 2004, January 2, 2007, December 5, 2018, January 9, 2025) are not included yet -
			//   whether they are "general religious observances" under section 24 (the proclamations call on people to assemble in their places of worship) is to be checked,
			//   e.g. against DFS letters for those days; for national banks the OCC allowed closing only "in any state in which the governor or other authorized official
			//   has declared a legal holiday" (e.g. https://www.occ.gov/news-issuances/news-releases/2018/nr-occ-2018-132.html, retrieved 19 December 2026)
			// - emergencies (e.g. Hurricane Sandy on October 29 and 30, 2012) are not public holidays under section 24: under section 24-a the Governor can declare
			//   a bank holiday for a "holiday area", and a bank can close an affected office (https://www.dfs.ny.gov/industry_guidance/industry_letters/il20030918_authority_banks_to_close_absent_governor_declaration),
			//   so such closings are not in this calendar (to be checked whether the Governor declared a bank holiday for Sandy)
			// - the known part starts in 2000
			namespace New_York
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Juneteenth, a new rule from 2021 - signed into law on October 14, 2020 (chapter 249 of the laws of 2020, see above)

				constexpr auto _LincolnsBirthday = named_holiday{ February / 12d };
				constexpr auto _FlagDay = weekday_indexed_holiday{ June / Sunday[2] };
				constexpr auto _FirstMondayOfNovember = weekday_indexed_holiday{ November / Monday[1] };
				constexpr auto _ElectionDay = offset_holiday{ &_FirstMondayOfNovember, days{ 1 } }; // general election day, New York Election Law section 8-100: the Tuesday next succeeding the first Monday in November


				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2000 = schedule::dates
				{
					2000y / January / 1d, // New Year's Day (Saturday)
					2000y / January / 17d, // Dr. Martin Luther King, Jr. Day
					2000y / February / 12d, // Lincoln's Birthday (Saturday)
					2000y / February / 21d, // Washington's Birthday
					2000y / May / 29d, // Memorial Day
					2000y / June / 11d, // Flag Day (always a Sunday)
					2000y / July / 4d, // Independence Day
					2000y / September / 4d, // Labor Day
					2000y / October / 9d, // Columbus Day
					2000y / November / 7d, // Election Day
					2000y / November / 11d, // Veterans' Day (Saturday)
					2000y / November / 23d, // Thanksgiving Day
					2000y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				// to be checked: September 14, 2001 (National Day of Prayer and Remembrance, proclaimed by the President) - a public holiday under section 24?
				const auto _2001 = schedule::dates
				{
					2001y / January / 1d, // New Year's Day
					2001y / January / 15d, // Dr. Martin Luther King, Jr. Day
					2001y / February / 12d, // Lincoln's Birthday
					2001y / February / 19d, // Washington's Birthday
					2001y / May / 28d, // Memorial Day
					2001y / June / 10d, // Flag Day (always a Sunday)
					2001y / July / 4d, // Independence Day
					2001y / September / 3d, // Labor Day
					2001y / October / 8d, // Columbus Day
					2001y / November / 6d, // Election Day
					2001y / November / 11d, // Veterans' Day (Sunday)
					2001y / November / 12d, // Veterans' Day (the next day, as November 11 is a Sunday)
					2001y / November / 22d, // Thanksgiving Day
					2001y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2002 = schedule::dates
				{
					2002y / January / 1d, // New Year's Day
					2002y / January / 21d, // Dr. Martin Luther King, Jr. Day
					2002y / February / 12d, // Lincoln's Birthday
					2002y / February / 18d, // Washington's Birthday
					2002y / May / 27d, // Memorial Day
					2002y / June / 9d, // Flag Day (always a Sunday)
					2002y / July / 4d, // Independence Day
					2002y / September / 2d, // Labor Day
					2002y / October / 14d, // Columbus Day
					2002y / November / 5d, // Election Day
					2002y / November / 11d, // Veterans' Day
					2002y / November / 28d, // Thanksgiving Day
					2002y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2003 = schedule::dates
				{
					2003y / January / 1d, // New Year's Day
					2003y / January / 20d, // Dr. Martin Luther King, Jr. Day
					2003y / February / 12d, // Lincoln's Birthday
					2003y / February / 17d, // Washington's Birthday
					2003y / May / 26d, // Memorial Day
					2003y / June / 8d, // Flag Day (always a Sunday)
					2003y / July / 4d, // Independence Day
					2003y / September / 1d, // Labor Day
					2003y / October / 13d, // Columbus Day
					2003y / November / 4d, // Election Day
					2003y / November / 11d, // Veterans' Day
					2003y / November / 27d, // Thanksgiving Day
					2003y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				// to be checked: June 11, 2004 (National Day of Mourning for President Reagan) - proclaimed by the President, a public holiday under section 24?
				const auto _2004 = schedule::dates
				{
					2004y / January / 1d, // New Year's Day
					2004y / January / 19d, // Dr. Martin Luther King, Jr. Day
					2004y / February / 12d, // Lincoln's Birthday
					2004y / February / 16d, // Washington's Birthday
					2004y / May / 31d, // Memorial Day
					2004y / June / 13d, // Flag Day (always a Sunday)
					2004y / July / 4d, // Independence Day (Sunday)
					2004y / July / 5d, // Independence Day (the next day, as July 4 is a Sunday)
					2004y / September / 6d, // Labor Day
					2004y / October / 11d, // Columbus Day
					2004y / November / 2d, // Election Day
					2004y / November / 11d, // Veterans' Day
					2004y / November / 25d, // Thanksgiving Day
					2004y / December / 25d // Christmas Day (Saturday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2005 = schedule::dates
				{
					2005y / January / 1d, // New Year's Day (Saturday)
					2005y / January / 17d, // Dr. Martin Luther King, Jr. Day
					2005y / February / 12d, // Lincoln's Birthday (Saturday)
					2005y / February / 21d, // Washington's Birthday
					2005y / May / 30d, // Memorial Day
					2005y / June / 12d, // Flag Day (always a Sunday)
					2005y / July / 4d, // Independence Day
					2005y / September / 5d, // Labor Day
					2005y / October / 10d, // Columbus Day
					2005y / November / 8d, // Election Day
					2005y / November / 11d, // Veterans' Day
					2005y / November / 24d, // Thanksgiving Day
					2005y / December / 25d, // Christmas Day (Sunday)
					2005y / December / 26d // Christmas Day (the next day, as December 25 is a Sunday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2006 = schedule::dates
				{
					2006y / January / 1d, // New Year's Day (Sunday)
					2006y / January / 2d, // New Year's Day (the next day, as January 1 is a Sunday)
					2006y / January / 16d, // Dr. Martin Luther King, Jr. Day
					2006y / February / 12d, // Lincoln's Birthday (Sunday)
					2006y / February / 13d, // Lincoln's Birthday (the next day, as February 12 is a Sunday)
					2006y / February / 20d, // Washington's Birthday
					2006y / May / 29d, // Memorial Day
					2006y / June / 11d, // Flag Day (always a Sunday)
					2006y / July / 4d, // Independence Day
					2006y / September / 4d, // Labor Day
					2006y / October / 9d, // Columbus Day
					2006y / November / 7d, // Election Day
					2006y / November / 11d, // Veterans' Day (Saturday)
					2006y / November / 23d, // Thanksgiving Day
					2006y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				// to be checked: January 2, 2007 (National Day of Mourning for President Ford) - proclaimed by the President, a public holiday under section 24?
				const auto _2007 = schedule::dates
				{
					2007y / January / 1d, // New Year's Day
					2007y / January / 15d, // Dr. Martin Luther King, Jr. Day
					2007y / February / 12d, // Lincoln's Birthday
					2007y / February / 19d, // Washington's Birthday
					2007y / May / 28d, // Memorial Day
					2007y / June / 10d, // Flag Day (always a Sunday)
					2007y / July / 4d, // Independence Day
					2007y / September / 3d, // Labor Day
					2007y / October / 8d, // Columbus Day
					2007y / November / 6d, // Election Day
					2007y / November / 11d, // Veterans' Day (Sunday)
					2007y / November / 12d, // Veterans' Day (the next day, as November 11 is a Sunday)
					2007y / November / 22d, // Thanksgiving Day
					2007y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2008 = schedule::dates
				{
					2008y / January / 1d, // New Year's Day
					2008y / January / 21d, // Dr. Martin Luther King, Jr. Day
					2008y / February / 12d, // Lincoln's Birthday
					2008y / February / 18d, // Washington's Birthday
					2008y / May / 26d, // Memorial Day
					2008y / June / 8d, // Flag Day (always a Sunday)
					2008y / July / 4d, // Independence Day
					2008y / September / 1d, // Labor Day
					2008y / October / 13d, // Columbus Day
					2008y / November / 4d, // Election Day
					2008y / November / 11d, // Veterans' Day
					2008y / November / 27d, // Thanksgiving Day
					2008y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2009 = schedule::dates
				{
					2009y / January / 1d, // New Year's Day
					2009y / January / 19d, // Dr. Martin Luther King, Jr. Day
					2009y / February / 12d, // Lincoln's Birthday
					2009y / February / 16d, // Washington's Birthday
					2009y / May / 25d, // Memorial Day
					2009y / June / 14d, // Flag Day (always a Sunday)
					2009y / July / 4d, // Independence Day (Saturday)
					2009y / September / 7d, // Labor Day
					2009y / October / 12d, // Columbus Day
					2009y / November / 3d, // Election Day
					2009y / November / 11d, // Veterans' Day
					2009y / November / 26d, // Thanksgiving Day
					2009y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2010 = schedule::dates
				{
					2010y / January / 1d, // New Year's Day
					2010y / January / 18d, // Dr. Martin Luther King, Jr. Day
					2010y / February / 12d, // Lincoln's Birthday
					2010y / February / 15d, // Washington's Birthday
					2010y / May / 31d, // Memorial Day
					2010y / June / 13d, // Flag Day (always a Sunday)
					2010y / July / 4d, // Independence Day (Sunday)
					2010y / July / 5d, // Independence Day (the next day, as July 4 is a Sunday)
					2010y / September / 6d, // Labor Day
					2010y / October / 11d, // Columbus Day
					2010y / November / 2d, // Election Day
					2010y / November / 11d, // Veterans' Day
					2010y / November / 25d, // Thanksgiving Day
					2010y / December / 25d // Christmas Day (Saturday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2011 = schedule::dates
				{
					2011y / January / 1d, // New Year's Day (Saturday)
					2011y / January / 17d, // Dr. Martin Luther King, Jr. Day
					2011y / February / 12d, // Lincoln's Birthday (Saturday)
					2011y / February / 21d, // Washington's Birthday
					2011y / May / 30d, // Memorial Day
					2011y / June / 12d, // Flag Day (always a Sunday)
					2011y / July / 4d, // Independence Day
					2011y / September / 5d, // Labor Day
					2011y / October / 10d, // Columbus Day
					2011y / November / 8d, // Election Day
					2011y / November / 11d, // Veterans' Day
					2011y / November / 24d, // Thanksgiving Day
					2011y / December / 25d, // Christmas Day (Sunday)
					2011y / December / 26d // Christmas Day (the next day, as December 25 is a Sunday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day (Sunday)
					2012y / January / 2d, // New Year's Day (the next day, as January 1 is a Sunday)
					2012y / January / 16d, // Dr. Martin Luther King, Jr. Day
					2012y / February / 12d, // Lincoln's Birthday (Sunday)
					2012y / February / 13d, // Lincoln's Birthday (the next day, as February 12 is a Sunday)
					2012y / February / 20d, // Washington's Birthday
					2012y / May / 28d, // Memorial Day
					2012y / June / 10d, // Flag Day (always a Sunday)
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					2012y / November / 6d, // Election Day
					2012y / November / 11d, // Veterans' Day (Sunday)
					2012y / November / 12d, // Veterans' Day (the next day, as November 11 is a Sunday)
					2012y / November / 22d, // Thanksgiving Day
					2012y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 21d, // Dr. Martin Luther King, Jr. Day
					2013y / February / 12d, // Lincoln's Birthday
					2013y / February / 18d, // Washington's Birthday
					2013y / May / 27d, // Memorial Day
					2013y / June / 9d, // Flag Day (always a Sunday)
					2013y / July / 4d, // Independence Day
					2013y / September / 2d, // Labor Day
					2013y / October / 14d, // Columbus Day
					2013y / November / 5d, // Election Day
					2013y / November / 11d, // Veterans' Day
					2013y / November / 28d, // Thanksgiving Day
					2013y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 20d, // Dr. Martin Luther King, Jr. Day
					2014y / February / 12d, // Lincoln's Birthday
					2014y / February / 17d, // Washington's Birthday
					2014y / May / 26d, // Memorial Day
					2014y / June / 8d, // Flag Day (always a Sunday)
					2014y / July / 4d, // Independence Day
					2014y / September / 1d, // Labor Day
					2014y / October / 13d, // Columbus Day
					2014y / November / 4d, // Election Day
					2014y / November / 11d, // Veterans' Day
					2014y / November / 27d, // Thanksgiving Day
					2014y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 19d, // Dr. Martin Luther King, Jr. Day
					2015y / February / 12d, // Lincoln's Birthday
					2015y / February / 16d, // Washington's Birthday
					2015y / May / 25d, // Memorial Day
					2015y / June / 14d, // Flag Day (always a Sunday)
					2015y / July / 4d, // Independence Day (Saturday)
					2015y / September / 7d, // Labor Day
					2015y / October / 12d, // Columbus Day
					2015y / November / 3d, // Election Day
					2015y / November / 11d, // Veterans' Day
					2015y / November / 26d, // Thanksgiving Day
					2015y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 18d, // Dr. Martin Luther King, Jr. Day
					2016y / February / 12d, // Lincoln's Birthday
					2016y / February / 15d, // Washington's Birthday
					2016y / May / 30d, // Memorial Day
					2016y / June / 12d, // Flag Day (always a Sunday)
					2016y / July / 4d, // Independence Day
					2016y / September / 5d, // Labor Day
					2016y / October / 10d, // Columbus Day
					2016y / November / 8d, // Election Day
					2016y / November / 11d, // Veterans' Day
					2016y / November / 24d, // Thanksgiving Day
					2016y / December / 25d, // Christmas Day (Sunday)
					2016y / December / 26d // Christmas Day (the next day, as December 25 is a Sunday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day (Sunday)
					2017y / January / 2d, // New Year's Day (the next day, as January 1 is a Sunday)
					2017y / January / 16d, // Dr. Martin Luther King, Jr. Day
					2017y / February / 12d, // Lincoln's Birthday (Sunday)
					2017y / February / 13d, // Lincoln's Birthday (the next day, as February 12 is a Sunday)
					2017y / February / 20d, // Washington's Birthday
					2017y / May / 29d, // Memorial Day
					2017y / June / 11d, // Flag Day (always a Sunday)
					2017y / July / 4d, // Independence Day
					2017y / September / 4d, // Labor Day
					2017y / October / 9d, // Columbus Day
					2017y / November / 7d, // Election Day
					2017y / November / 11d, // Veterans' Day (Saturday)
					2017y / November / 23d, // Thanksgiving Day
					2017y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				// to be checked: December 5, 2018 (National Day of Mourning for President George H.W. Bush) - proclaimed by the President, a public holiday under section 24?
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 15d, // Dr. Martin Luther King, Jr. Day
					2018y / February / 12d, // Lincoln's Birthday
					2018y / February / 19d, // Washington's Birthday
					2018y / May / 28d, // Memorial Day
					2018y / June / 10d, // Flag Day (always a Sunday)
					2018y / July / 4d, // Independence Day
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 6d, // Election Day
					2018y / November / 11d, // Veterans' Day (Sunday)
					2018y / November / 12d, // Veterans' Day (the next day, as November 11 is a Sunday)
					2018y / November / 22d, // Thanksgiving Day
					2018y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 21d, // Dr. Martin Luther King, Jr. Day
					2019y / February / 12d, // Lincoln's Birthday
					2019y / February / 18d, // Washington's Birthday
					2019y / May / 27d, // Memorial Day
					2019y / June / 9d, // Flag Day (always a Sunday)
					2019y / July / 4d, // Independence Day
					2019y / September / 2d, // Labor Day
					2019y / October / 14d, // Columbus Day
					2019y / November / 5d, // Election Day
					2019y / November / 11d, // Veterans' Day
					2019y / November / 28d, // Thanksgiving Day
					2019y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				// (no Juneteenth: it became a public holiday on October 14, 2020, after June 19, 2020; that year it was a holiday for state employees only, by executive order)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 20d, // Dr. Martin Luther King, Jr. Day
					2020y / February / 12d, // Lincoln's Birthday
					2020y / February / 17d, // Washington's Birthday
					2020y / May / 25d, // Memorial Day
					2020y / June / 14d, // Flag Day (always a Sunday)
					2020y / July / 4d, // Independence Day (Saturday)
					2020y / September / 7d, // Labor Day
					2020y / October / 12d, // Columbus Day
					2020y / November / 3d, // Election Day
					2020y / November / 11d, // Veterans' Day
					2020y / November / 26d, // Thanksgiving Day
					2020y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 18d, // Dr. Martin Luther King, Jr. Day
					2021y / February / 12d, // Lincoln's Birthday
					2021y / February / 15d, // Washington's Birthday
					2021y / May / 31d, // Memorial Day
					2021y / June / 13d, // Flag Day (always a Sunday)
					2021y / June / 19d, // Juneteenth (Saturday)
					2021y / July / 4d, // Independence Day (Sunday)
					2021y / July / 5d, // Independence Day (the next day, as July 4 is a Sunday)
					2021y / September / 6d, // Labor Day
					2021y / October / 11d, // Columbus Day
					2021y / November / 2d, // Election Day
					2021y / November / 11d, // Veterans' Day
					2021y / November / 25d, // Thanksgiving Day
					2021y / December / 25d // Christmas Day (Saturday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day (Saturday)
					2022y / January / 17d, // Dr. Martin Luther King, Jr. Day
					2022y / February / 12d, // Lincoln's Birthday (Saturday)
					2022y / February / 21d, // Washington's Birthday
					2022y / May / 30d, // Memorial Day
					2022y / June / 12d, // Flag Day (always a Sunday)
					2022y / June / 19d, // Juneteenth (Sunday)
					2022y / June / 20d, // Juneteenth (the next day, as June 19 is a Sunday)
					2022y / July / 4d, // Independence Day
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 8d, // Election Day
					2022y / November / 11d, // Veterans' Day
					2022y / November / 24d, // Thanksgiving Day
					2022y / December / 25d, // Christmas Day (Sunday)
					2022y / December / 26d // Christmas Day (the next day, as December 25 is a Sunday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day (Sunday)
					2023y / January / 2d, // New Year's Day (the next day, as January 1 is a Sunday)
					2023y / January / 16d, // Dr. Martin Luther King, Jr. Day
					2023y / February / 12d, // Lincoln's Birthday (Sunday)
					2023y / February / 13d, // Lincoln's Birthday (the next day, as February 12 is a Sunday)
					2023y / February / 20d, // Washington's Birthday
					2023y / May / 29d, // Memorial Day
					2023y / June / 11d, // Flag Day (always a Sunday)
					2023y / June / 19d, // Juneteenth
					2023y / July / 4d, // Independence Day
					2023y / September / 4d, // Labor Day
					2023y / October / 9d, // Columbus Day
					2023y / November / 7d, // Election Day
					2023y / November / 11d, // Veterans' Day (Saturday)
					2023y / November / 23d, // Thanksgiving Day
					2023y / December / 25d // Christmas Day
				};

				// DFS 2024 Public Holidays on Which Banks May Be Closed: https://www.dfs.ny.gov/industry_guidance/bank_holidays_2024 (retrieved 19 December 2026), the same dates
				// (the list leaves out Flag Day, which is always a Sunday)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 15d, // Dr. Martin Luther King, Jr. Day
					2024y / February / 12d, // Lincoln's Birthday
					2024y / February / 19d, // Washington's Birthday
					2024y / May / 27d, // Memorial Day
					2024y / June / 9d, // Flag Day (always a Sunday)
					2024y / June / 19d, // Juneteenth
					2024y / July / 4d, // Independence Day
					2024y / September / 2d, // Labor Day
					2024y / October / 14d, // Columbus Day
					2024y / November / 5d, // Election Day
					2024y / November / 11d, // Veterans' Day
					2024y / November / 28d, // Thanksgiving Day
					2024y / December / 25d // Christmas Day
				};

				// DFS 2025 Public Holidays on Which Banks May Be Closed: https://www.dfs.ny.gov/industry-guidance/bank-holidays-2025 (retrieved 19 December 2026), the same dates
				// (the list leaves out Flag Day, which is always a Sunday)
				// to be checked: January 9, 2025 (National Day of Mourning for President Carter) - proclaimed by the President, a public holiday under section 24?
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 20d, // Dr. Martin Luther King, Jr. Day
					2025y / February / 12d, // Lincoln's Birthday
					2025y / February / 17d, // Washington's Birthday
					2025y / May / 26d, // Memorial Day
					2025y / June / 8d, // Flag Day (always a Sunday)
					2025y / June / 19d, // Juneteenth
					2025y / July / 4d, // Independence Day
					2025y / September / 1d, // Labor Day
					2025y / October / 13d, // Columbus Day
					2025y / November / 4d, // Election Day
					2025y / November / 11d, // Veterans' Day
					2025y / November / 27d, // Thanksgiving Day
					2025y / December / 25d // Christmas Day
				};

				// DFS 2026 Public Holidays on Which Banks May Be Closed: https://www.dfs.ny.gov/industry-guidance/bank-holidays-2026 (retrieved 19 December 2026), the same dates
				// (the list leaves out Flag Day, which is always a Sunday)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 19d, // Dr. Martin Luther King, Jr. Day
					2026y / February / 12d, // Lincoln's Birthday
					2026y / February / 16d, // Washington's Birthday
					2026y / May / 25d, // Memorial Day
					2026y / June / 14d, // Flag Day (always a Sunday)
					2026y / June / 19d, // Juneteenth
					2026y / July / 4d, // Independence Day (Saturday)
					2026y / September / 7d, // Labor Day
					2026y / October / 12d, // Columbus Day
					2026y / November / 3d, // Election Day
					2026y / November / 11d, // Veterans' Day
					2026y / November / 26d, // Thanksgiving Day
					2026y / December / 25d // Christmas Day
				};

				// DFS 2027 Public Holidays on Which Banks May Be Closed: https://www.dfs.ny.gov/industry-guidance/bank_holidays_2027 (retrieved 19 December 2026), the same dates
				// (the list leaves out Flag Day, which is always a Sunday, and July 4, 2027, a Sunday, listing only Monday July 5)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 18d, // Dr. Martin Luther King, Jr. Day
					2027y / February / 12d, // Lincoln's Birthday
					2027y / February / 15d, // Washington's Birthday
					2027y / May / 31d, // Memorial Day
					2027y / June / 13d, // Flag Day (always a Sunday)
					2027y / June / 19d, // Juneteenth (Saturday)
					2027y / July / 4d, // Independence Day (Sunday)
					2027y / July / 5d, // Independence Day (the next day, as July 4 is a Sunday)
					2027y / September / 6d, // Labor Day
					2027y / October / 11d, // Columbus Day
					2027y / November / 2d, // Election Day
					2027y / November / 11d, // Veterans' Day
					2027y / November / 25d, // Thanksgiving Day
					2027y / December / 25d // Christmas Day (Saturday)
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day (Saturday)
					2028y / January / 17d, // Dr. Martin Luther King, Jr. Day
					2028y / February / 12d, // Lincoln's Birthday (Saturday)
					2028y / February / 21d, // Washington's Birthday
					2028y / May / 29d, // Memorial Day
					2028y / June / 11d, // Flag Day (always a Sunday)
					2028y / June / 19d, // Juneteenth
					2028y / July / 4d, // Independence Day
					2028y / September / 4d, // Labor Day
					2028y / October / 9d, // Columbus Day
					2028y / November / 7d, // Election Day
					2028y / November / 11d, // Veterans' Day (Saturday)
					2028y / November / 23d, // Thanksgiving Day
					2028y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 15d, // Dr. Martin Luther King, Jr. Day
					2029y / February / 12d, // Lincoln's Birthday
					2029y / February / 19d, // Washington's Birthday
					2029y / May / 28d, // Memorial Day
					2029y / June / 10d, // Flag Day (always a Sunday)
					2029y / June / 19d, // Juneteenth
					2029y / July / 4d, // Independence Day
					2029y / September / 3d, // Labor Day
					2029y / October / 8d, // Columbus Day
					2029y / November / 6d, // Election Day
					2029y / November / 11d, // Veterans' Day (Sunday)
					2029y / November / 12d, // Veterans' Day (the next day, as November 11 is a Sunday)
					2029y / November / 22d, // Thanksgiving Day
					2029y / December / 25d // Christmas Day
				};

				// dates from General Construction Law section 24 (the rule above);
				// DFS list for this year to be linked (Banking Department before October 2011)
				const auto _2030 = schedule::dates
				{
					2030y / January / 1d, // New Year's Day
					2030y / January / 21d, // Dr. Martin Luther King, Jr. Day
					2030y / February / 12d, // Lincoln's Birthday
					2030y / February / 18d, // Washington's Birthday
					2030y / May / 27d, // Memorial Day
					2030y / June / 9d, // Flag Day (always a Sunday)
					2030y / June / 19d, // Juneteenth
					2030y / July / 4d, // Independence Day
					2030y / September / 2d, // Labor Day
					2030y / October / 14d, // Columbus Day
					2030y / November / 5d, // Election Day
					2030y / November / 11d, // Veterans' Day
					2030y / November / 28d, // Thanksgiving Day
					2030y / December / 25d // Christmas Day
				};


				static auto _make_known_schedule_0() -> schedule // before Juneteenth
				{
					return make_known_schedule({
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020,
					}); // the later years are not here, as their lists are by the new rule (with Juneteenth)
				}

				static auto _make_known_schedule_1() -> schedule // after Juneteenth
				{
					return make_known_schedule({
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
						_2030,
					});
				}

				static auto _make_generated_schedule(util::years_period period, bool with_Juneteenth) -> schedule
				{
					// holidays which, if they fall on a Sunday, remain public holidays and the next day is a public holiday as well
					auto rules_with_next_day = annual_holiday_storage{
						&NewYearsDay,
						&_LincolnsBirthday,
						&_IndependenceDay,
						&_VeteransDay,
						&ChristmasDay
					};
					if (with_Juneteenth)
						rules_with_next_day.push_back(&_Juneteenth);

					// a Sunday holiday remains a holiday and the next day is added (Saturday ones are left), so add_substitutes (not substitute)
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_next_day)
					};
					cal1.add_substitutes(SundayFollowing);

					// holidays which are always on a weekday, or (Flag Day) always on a Sunday and not followed by another day
					const auto rules_not_moved = annual_holiday_storage{
						&_MartinLutherKing,
						&_Washington,
						&_MemorialDay,
						&_FlagDay,
						&_LaborDay,
						&_ColumbusDay,
						&_ElectionDay,
						&_ThanksgivingDay
					};

					const auto s2 = make_holiday_schedule(period, rules_not_moved);

					return cal1.get_schedule() | s2;
				}

				static auto _make_generated_schedule_0() -> schedule // before Juneteenth
				{
					return _make_generated_schedule(util::years_period{ 2021y, Epoch.get_until().year() }, false);
				}

				static auto _make_generated_schedule_1() -> schedule // after Juneteenth
				{
					return _make_generated_schedule(util::years_period{ 2031y, Epoch.get_until().year() }, true);
				}

			}



			// only the holidays specified in law (5 U.S.C. 6103) are included, not the one off closures of executive departments and agencies by executive order
			// (e.g. December 24 and 26, 2025: https://www.federalregister.gov/d/2025-23847 (Executive Order 14371 of December 18, 2025),
			// or December 24, 2026: https://www.whitehouse.gov/presidential-actions/2026/12/providing-for-the-closing-of-executive-departments-and-agencies-of-the-federal-government-on-december-24-2026 (of December 11, 2026)),
			// as they are not federal holidays: the Federal Reserve Banks stay open on such days
			// (https://www.kansascityfed.org/newsroom/2025-news-releases/federal-reserve-banks-operating-as-scheduled-during-december-holidays/)
			// and the Employment Situation release dates are adjusted only for designated federal holidays
			// if needed, such closures could be a separate calendar (with this one as a base) - no need for it has been established yet
			//
			// from https://www.opm.gov/policy-data-oversight/pay-leave/federal-holidays/
			auto make_USA_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_known_schedule_0() +
					Federal::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_known_schedule_1() +
					Federal::_make_generated_schedule_1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 17d, std::move(cal1) }, // President Joe Biden signed the bill (Pub. L. 117–17) on June 17, 2021, making Juneteenth the eleventh American federal holiday
				};
			}


			auto make_Washington_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Washington::_make_known_schedule_0() +
					Washington::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Washington::_make_known_schedule_1() +
					Washington::_make_generated_schedule_1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 17d, std::move(cal1) }, // President Joe Biden signed the bill (Pub. L. 117–17) on June 17, 2021, making Juneteenth the eleventh American federal holiday
				};
			}


			auto make_New_York_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					New_York::_make_known_schedule_0() +
					New_York::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					New_York::_make_known_schedule_1() +
					New_York::_make_generated_schedule_1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2020y / October / 14d, std::move(cal1) }, // Governor Cuomo signed the bill (chapter 249 of the laws of 2020) on October 14, 2020, and announced it on the same day (https://orleanshub.com/?p=132608 has the press release)
				};
			}

		}

	}

}
