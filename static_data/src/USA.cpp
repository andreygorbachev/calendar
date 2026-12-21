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
#include "employment_situation_publication_day_holiday.h"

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

		namespace USA // or should it be Americal? or America/USA? (to be consistent with tzdata)
		{

			const auto _MartinLutherKing = weekday_indexed_holiday{ January / Monday[3] }; // Birthday Of Martin Luther King, Jr.
			const auto _Washington = weekday_indexed_holiday{ February / Monday[3] }; // Washington's Birthday
			const auto _MemorialDay = weekday_last_holiday{ May / Monday[last] };
			const auto _Juneteenth = named_holiday{ June / 19d }; // Emancipation Day
			const auto _IndependenceDay = named_holiday{ July / 4d };
			const auto _LaborDay = weekday_indexed_holiday{ September / Monday[1] };
			const auto _ColumbusDay = weekday_indexed_holiday{ October / Monday[2] };
			const auto _VeteransDay = named_holiday{ November / 11d };
			const auto _ThanksgivingDay = weekday_indexed_holiday{ November / Thursday[4] };

			const auto _InaugurationDay = _cyclical_holiday{
				named_holiday{ January / 20d },
				1965y,
				years{ 4 }
			};


			// part0 - before Juneteenth
			// part1 - after Juneteenth


			// is it better to generate holidays for all dates (including known),
			// but adjust them from time to time for "unexpected" non-business days, like hurricane?


			namespace Federal
			{

				const auto _2011 = schedule::dates
				{
					2010y / December / 31d, // New Year's Day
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
					2021y / December / 24d // Christmas Day
				};

				const auto _2022 = schedule::dates
				{
					2021y / December / 31d, // New Year's Day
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
					2027y / December / 24d // Christmas Day
				};

				const auto _2028 = schedule::dates
				{
					2027y / December / 31d, // New Year's Day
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
					
				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2011.cbegin(), _2011.cend()); // is there a faster way to do this?
					holidays.insert(_2012.cbegin(), _2012.cend());
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015.cbegin(), _2015.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018.cbegin(), _2018.cend());
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());

					return schedule{
						days_period{ 2010y / December / 31d, 2020y / LastDayOfDecember }, // we pay attention to 2011y / January / 1d adjusting to 2010y / December / 31d
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022.cbegin(), _2022.cend());
					holidays.insert(_2023.cbegin(), _2023.cend());
					holidays.insert(_2024.cbegin(), _2024.cend());
					holidays.insert(_2025.cbegin(), _2025.cend());
					holidays.insert(_2026.cbegin(), _2026.cend());
					holidays.insert(_2027.cbegin(), _2027.cend());
					holidays.insert(_2028.cbegin(), _2028.cend());
					holidays.insert(_2029.cbegin(), _2029.cend());
					holidays.insert(_2030.cbegin(), _2030.cend());

					return schedule{
						days_period{ 2021y / January / 1d, 2030y / LastDayOfDecember },
						std::move(holidays)
					};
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


				static auto _make_generated_schedule_part0() -> schedule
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

				static auto _make_generated_schedule_part1() -> schedule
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
					}; // we can make it from part0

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


			namespace Washington_DC_Federal
			{

				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{
						2013y / January / 21d,

						2017y / January / 20d
					};

					const auto s = schedule{
						days_period{ 2010y / December / 31d, 2020y / LastDayOfDecember }, // we pay attention to 2011y / January / 1d adjusting to 2010y / December / 31d
						std::move(holidays)
					};

					return Federal::_make_known_schedule_part0() | s;
				}

				static auto _make_known_schedule_part1() -> schedule
				{
					auto holidays = schedule::dates{
						2021y / January / 20d,

						2025y / January / 20d,

						2029y / January / 19d,
					};

					const auto s = schedule{
						days_period{ 2021y / January / 1d, 2030y / LastDayOfDecember },
						std::move(holidays)
					};

					return Federal::_make_known_schedule_part1() | s;
				}

				// from the same documentation:
				//
				// *This holiday is designated as "Inauguration Day" in section 6103(c) of title 5 of the United States Code,
				// which is the law that specifies holidays for Federal employees.
				// Federal employees in the Washington, DC, area are entitled to a holiday on the day a President is inaugurated
				// on January 20th for each fourth year after 1965.


				// I think we might need a Sunday-to-Monday rule for InaugurationDay
				static auto _make_generated_schedule_part0() -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing,
						&_InaugurationDay,
						&_Washington,
						&_MemorialDay,
						&_IndependenceDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay,
						&ChristmasDay
					}; // we can make it from USA_Federal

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

				static auto _make_generated_schedule_part1() -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing,
						&_InaugurationDay,
						&_Washington,
						&_MemorialDay,
						&_Juneteenth,
						&_IndependenceDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay,
						&ChristmasDay
					}; // we can make it from part0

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



			// Federal Reserve Bank of New York business days ("New York Fed Business Day" in the 2021 ISDA Definitions), used for EFFR and OBFR publication:
			// "publication of the Effective Federal Funds Rate (EFFR) and Overnight Bank Funding Rate (OBFR) follows the Federal Reserve Bank of New York's Holiday Schedule"
			// (https://www.newyorkfed.org/markets/opolicy/operating_policy_250328a, retrieved 19 December 2026)
			//
			// the holidays are the same as in America/USA (5 U.S.C. 6103), but the observance differs:
			// "For holidays falling on Saturday, Federal Reserve Banks and Branches will be open the preceding Friday; however, the Board of Governors will be closed.
			// For holidays falling on Sunday, all Federal Reserve offices will be closed the following Monday."
			// (https://www.federalreserve.gov/aboutthefed/k8.htm, retrieved 19 December 2026)
			// the same rule is in the New York Fed's own circulars, e.g. for 1999: "If a holiday falls on a Saturday, it will not be observed on any other day"
			// (Circular No. 11087: https://www.newyorkfed.org/banking/circulars/11087.html, retrieved 19 December 2026)
			//
			// the known part starts in 2000 to cover the EFFR history published by the New York Fed (from July 3, 2000);
			// where no holiday schedule has been located yet, the dates come from the rule and are marked to be confirmed against EFFR publication dates
			// (one off closures, if any, are not in the holiday schedules and would be found the same way)
			//
			// this is a financial calendar (it might move to fin-calendar), not the New York civil calendar (America/New_York, from General Construction Law section 24, below):
			// under New York law banks may close on Lincoln's Birthday and Election Day (https://www.dfs.ny.gov/industry-guidance/bank-holidays-2026),
			// but "Lincoln's Birthday and Election Day are not holidays on which the New York State Department of Financial Services or the Federal Reserve Bank of New York are closed"
			//
			// "New York City Business Day" in the 2021 ISDA Definitions ("New York City Banking Day" in the 2006 Definitions; commercial banks open for general business,
			// used for SOFR swap payments: https://www.isda.org/a/xjPgE/Market-Practice-Note-Effective-Date-for-SOFR-transactions-040822.pdf)
			// is defined differently, but so far it has been the same as this calendar, so there is no separate calendar for it yet; ISDA guidance on unscheduled days:
			// - October 29 and 30, 2012 (Hurricane Sandy) are New York Business Days and New York Banking Days, but October 30 is not a U.S. Government Securities Business Day
			//   (https://www.isda.org/a/uViDE/hurricane-sandy-guidance-oct-29-2012.pdf)
			// - December 5, 2018 (National Day of Mourning for President George H.W. Bush) is a New York Banking Day and a New York Fed Business Day
			//   (https://www.isda.org/a/rRFEE/George-H-W-Bush-national-day-of-mourning-on-December-5-2018-ISDA-guidance2.pdf)
			// - January 9, 2025 (National Day of Mourning for President Carter) is a New York City Business Day and a New York Fed Business Day, but not a NYSE Business Day
			//   (https://isda.org/a/iwHgE/ISDA-President-Carter-Day-of-Mourning-Rates-Guidance.pdf)
			// if they ever differ, a separate calendar (with this one as a base) can be added from that date
			//
			// it could be derived from America/New_York (without Lincoln's Birthday, Flag Day and Election Day, and without the holidays falling on a weekend,
			// which the Federal Reserve does not list as closures), but Juneteenth started on different dates (New York from October 14, 2020, federal from June 17, 2021),
			// so for now it is built on its own
			//
			// to be added later (probably in fin-calendar): NYSE Business Day (a separate calendar; NYSE closes on the Friday before a Saturday holiday, e.g. July 3, 2026, and on Good Friday)
			//
			// FpML business center codes (https://www.fpml.org/coding-scheme/business-center, retrieved 19 December 2026): NYFD - New York Fed Business Day (this calendar),
			// USNY - New York (New York City Business Day, e.g. SOFR swap payments), USGS - U.S. Government Securities Business Day (America/SIFMA, America/SOFR is its SOFR publication variant),
			// NYSE - New York Stock Exchange Business Day; FpML also has codes which are not cities, e.g. EUTA (TARGET, Europe/T2) and BRBD (Brazil Business Day, America/ANBIMA)
			// to be decided for fin-calendar: a naming convention for financial calendars (tz-like names such as America/SIFMA or America/FRBNY, FpML codes such as NYFD,
			// or both, e.g. an FpML alias for each calendar - see the naming conventions in static_data.h)
			namespace FRBNY
			{

				// Saturday holidays are not moved (the Banks are open the Friday before), Sunday holidays move to the following Monday (SundayFollowing)


				// no New York Fed circular for 2000 located yet (FRASER has the circulars for 1914-1997: https://fraser.stlouisfed.org/title/466,
				// newyorkfed.org has them from 1996: https://www.newyorkfed.org/banking/circulars/),
				// dates from the Federal Reserve holiday rule; secondary: https://www.bankersonline.com/articles/109118 (January 1 and November 11 fall on a Saturday, the Banks are open the Friday before);
				// to be confirmed against EFFR publication dates
				const auto _2000 = schedule::dates
				{
					2000y / January / 17d, // Birthday of Martin Luther King, Jr.
					2000y / February / 21d, // Washington's Birthday
					2000y / May / 29d, // Memorial Day
					2000y / July / 4d, // Independence Day
					2000y / September / 4d, // Labor Day
					2000y / October / 9d, // Columbus Day
					2000y / November / 23d, // Thanksgiving Day
					2000y / December / 25d // Christmas Day
				};

				// no New York Fed circular for 2001 located yet, dates from the Federal Reserve holiday rule;
				// to be confirmed against EFFR publication dates (including September 11-14, 2001 - the Federal Reserve is believed to have stayed open, but no source located yet)
				const auto _2001 = schedule::dates
				{
					2001y / January / 1d, // New Year's Day
					2001y / January / 15d, // Birthday of Martin Luther King, Jr.
					2001y / February / 19d, // Washington's Birthday
					2001y / May / 28d, // Memorial Day
					2001y / July / 4d, // Independence Day
					2001y / September / 3d, // Labor Day
					2001y / October / 8d, // Columbus Day
					2001y / November / 12d, // Veterans Day
					2001y / November / 22d, // Thanksgiving Day
					2001y / December / 25d // Christmas Day
				};

				// no New York Fed circular for 2002 located yet, dates from the Federal Reserve holiday rule;
				// to be confirmed against EFFR publication dates
				const auto _2002 = schedule::dates
				{
					2002y / January / 1d, // New Year's Day
					2002y / January / 21d, // Birthday of Martin Luther King, Jr.
					2002y / February / 18d, // Washington's Birthday
					2002y / May / 27d, // Memorial Day
					2002y / July / 4d, // Independence Day
					2002y / September / 2d, // Labor Day
					2002y / October / 14d, // Columbus Day
					2002y / November / 11d, // Veterans Day
					2002y / November / 28d, // Thanksgiving Day
					2002y / December / 25d // Christmas Day
				};

				// Circular No. 11465, 2003 Holiday Schedule (September 11, 2002): https://www.newyorkfed.org/banking/circulars/11465.html (retrieved 19 December 2026)
				const auto _2003 = schedule::dates
				{
					2003y / January / 1d, // New Year's Day
					2003y / January / 20d, // Birthday of Martin Luther King, Jr.
					2003y / February / 17d, // Washington's Birthday
					2003y / May / 26d, // Memorial Day
					2003y / July / 4d, // Independence Day
					2003y / September / 1d, // Labor Day
					2003y / October / 13d, // Columbus Day
					2003y / November / 11d, // Veterans Day
					2003y / November / 27d, // Thanksgiving Day
					2003y / December / 25d // Christmas Day
				};

				// Circular No. 11532, 2004 Holiday Schedule (July 28, 2003): https://www.newyorkfed.org/banking/circulars/11532.html (retrieved 19 December 2026)
				// (Christmas Day falls on a Saturday: the Bank is open on Friday, December 24, 2004)
				// June 11, 2004 (National Day of Mourning for President Reagan) is a business day: the Board was closed, but "The twelve regional Reserve Banks will be open
				// and operating during normal business hours" (https://www.federalreserve.gov/boarddocs/press/other/2004/20040607/default.htm, retrieved 19 December 2026)
				const auto _2004 = schedule::dates
				{
					2004y / January / 1d, // New Year's Day
					2004y / January / 19d, // Birthday of Martin Luther King, Jr.
					2004y / February / 16d, // Washington's Birthday
					2004y / May / 31d, // Memorial Day
					2004y / July / 5d, // Independence Day
					2004y / September / 6d, // Labor Day
					2004y / October / 11d, // Columbus Day
					2004y / November / 11d, // Veterans Day
					2004y / November / 25d // Thanksgiving Day
				};

				// Circular No. 11615, 2005 Holiday Schedule (June 24, 2004): https://www.newyorkfed.org/banking/circulars/11615.html (retrieved 19 December 2026)
				// (New Year's Day falls on a Saturday: the Bank is open on Friday, December 31, 2004;
				// Christmas Day falls on a Sunday: the Bank is closed on Monday, December 26, 2005)
				const auto _2005 = schedule::dates
				{
					2005y / January / 17d, // Birthday of Martin Luther King, Jr.
					2005y / February / 21d, // Washington's Birthday
					2005y / May / 30d, // Memorial Day
					2005y / July / 4d, // Independence Day
					2005y / September / 5d, // Labor Day
					2005y / October / 10d, // Columbus Day
					2005y / November / 11d, // Veterans Day
					2005y / November / 24d, // Thanksgiving Day
					2005y / December / 26d // Christmas Day
				};

				// Circular No. 11720, 2006 Holiday Schedule (July 13, 2005): https://www.newyorkfed.org/banking/circulars/11720.html (retrieved 19 December 2026)
				// (New Year's Day falls on a Sunday: closed on Monday, January 2; Veterans Day falls on a Saturday: open on Friday, November 10)
				const auto _2006 = schedule::dates
				{
					2006y / January / 2d, // New Year's Day
					2006y / January / 16d, // Birthday of Martin Luther King, Jr.
					2006y / February / 20d, // Washington's Birthday
					2006y / May / 29d, // Memorial Day
					2006y / July / 4d, // Independence Day
					2006y / September / 4d, // Labor Day
					2006y / October / 9d, // Columbus Day
					2006y / November / 23d, // Thanksgiving Day
					2006y / December / 25d // Christmas Day
				};

				// Circular No. 11797, 2007 Holiday Schedule (July 19, 2006): https://www.newyorkfed.org/banking/circulars/11797.html (retrieved 19 December 2026)
				// (Veterans Day falls on a Sunday: closed on Monday, November 12)
				// January 2, 2007 (National Day of Mourning for President Ford) is a business day: the Board was closed, but "The twelve regional Reserve Banks will be open
				// and operating during normal business hours" (https://www.federalreserve.gov/newsevents/pressreleases/other20061228a.htm, retrieved 19 December 2026)
				const auto _2007 = schedule::dates
				{
					2007y / January / 1d, // New Year's Day
					2007y / January / 15d, // Birthday of Martin Luther King, Jr.
					2007y / February / 19d, // Washington's Birthday
					2007y / May / 28d, // Memorial Day
					2007y / July / 4d, // Independence Day
					2007y / September / 3d, // Labor Day
					2007y / October / 8d, // Columbus Day
					2007y / November / 12d, // Veterans Day
					2007y / November / 22d, // Thanksgiving Day
					2007y / December / 25d // Christmas Day
				};

				// Circular No. 11879, 2008 Holiday Schedule (July 13, 2007): https://www.newyorkfed.org/banking/circulars/11879.html (retrieved 19 December 2026)
				const auto _2008 = schedule::dates
				{
					2008y / January / 1d, // New Year's Day
					2008y / January / 21d, // Birthday of Martin Luther King, Jr.
					2008y / February / 18d, // Washington's Birthday
					2008y / May / 26d, // Memorial Day
					2008y / July / 4d, // Independence Day
					2008y / September / 1d, // Labor Day
					2008y / October / 13d, // Columbus Day
					2008y / November / 11d, // Veterans Day
					2008y / November / 27d, // Thanksgiving Day
					2008y / December / 25d // Christmas Day
				};

				// Circular No. 11980, 2009 Holiday Schedule (August 13, 2008): https://www.newyorkfed.org/banking/circulars/11980.html (retrieved 19 December 2026)
				// (Independence Day falls on a Saturday: open on Friday, July 3)
				const auto _2009 = schedule::dates
				{
					2009y / January / 1d, // New Year's Day
					2009y / January / 19d, // Birthday of Martin Luther King, Jr.
					2009y / February / 16d, // Washington's Birthday
					2009y / May / 25d, // Memorial Day
					2009y / September / 7d, // Labor Day
					2009y / October / 12d, // Columbus Day
					2009y / November / 11d, // Veterans Day
					2009y / November / 26d, // Thanksgiving Day
					2009y / December / 25d // Christmas Day
				};

				// no New York Fed source for 2010 located yet, dates from the Federal Reserve holiday rule
				// (Christmas Day falls on a Saturday: the Banks are open on Friday, December 24, 2010);
				// to be confirmed against EFFR publication dates
				const auto _2010 = schedule::dates
				{
					2010y / January / 1d, // New Year's Day
					2010y / January / 18d, // Birthday of Martin Luther King, Jr.
					2010y / February / 15d, // Washington's Birthday
					2010y / May / 31d, // Memorial Day
					2010y / July / 5d, // Independence Day
					2010y / September / 6d, // Labor Day
					2010y / October / 11d, // Columbus Day
					2010y / November / 11d, // Veterans Day
					2010y / November / 25d // Thanksgiving Day
				};

				// New York Fed Holiday Schedule page, 2011-2014 table, archived: https://webarchive.library.unt.edu/web/20121019003852/http://www.newyorkfed.org/aboutthefed/holiday_schedule.html (retrieved 19 December 2026)
				// (footnote 1: New Year's Day falls on a Saturday, the Federal Reserve Bank of New York is open on Friday, December 31, 2010; however, the Board of Governors is closed)
				const auto _2011 = schedule::dates
				{
					2011y / January / 17d, // Birthday of Martin Luther King, Jr.
					2011y / February / 21d, // Washington's Birthday
					2011y / May / 30d, // Memorial Day
					2011y / July / 4d, // Independence Day
					2011y / September / 5d, // Labor Day
					2011y / October / 10d, // Columbus Day
					2011y / November / 11d, // Veterans Day
					2011y / November / 24d, // Thanksgiving Day
					2011y / December / 26d // Christmas Day
				};

				// New York Fed Holiday Schedule page, 2011-2014 table (archived link as for 2011)
				// October 29 and 30, 2012 (Hurricane Sandy) are business days: "The Federal Reserve Bank of New York is open" (October 29: https://www.newyorkfed.org/newsevents/statements/2012/1029_2012, retrieved 19 December 2026),
				// and it "managed to remain open throughout the hurricane and its aftermath" (https://www.cnbc.com/id/49611572, retrieved 19 December 2026); the bond market was closed on October 30 (see America/SIFMA)
				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year's Day
					2012y / January / 16d, // Birthday of Martin Luther King, Jr.
					2012y / February / 20d, // Washington's Birthday
					2012y / May / 28d, // Memorial Day
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					2012y / November / 12d, // Veterans Day
					2012y / November / 22d, // Thanksgiving Day
					2012y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page, 2011-2014 table (archived link as for 2011)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 21d, // Birthday of Martin Luther King, Jr.
					2013y / February / 18d, // Washington's Birthday
					2013y / May / 27d, // Memorial Day
					2013y / July / 4d, // Independence Day
					2013y / September / 2d, // Labor Day
					2013y / October / 14d, // Columbus Day
					2013y / November / 11d, // Veterans Day
					2013y / November / 28d, // Thanksgiving Day
					2013y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page, 2011-2014 table (archived link as for 2011)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 20d, // Birthday of Martin Luther King, Jr.
					2014y / February / 17d, // Washington's Birthday
					2014y / May / 26d, // Memorial Day
					2014y / July / 4d, // Independence Day
					2014y / September / 1d, // Labor Day
					2014y / October / 13d, // Columbus Day
					2014y / November / 11d, // Veterans Day
					2014y / November / 27d, // Thanksgiving Day
					2014y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 19d, // Birthday of Martin Luther King, Jr.
					2015y / February / 16d, // Washington's Birthday
					2015y / May / 25d, // Memorial Day
					2015y / September / 7d, // Labor Day
					2015y / October / 12d, // Columbus Day
					2015y / November / 11d, // Veterans Day
					2015y / November / 26d, // Thanksgiving Day
					2015y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 18d, // Birthday of Martin Luther King, Jr.
					2016y / February / 15d, // Washington's Birthday
					2016y / May / 30d, // Memorial Day
					2016y / July / 4d, // Independence Day
					2016y / September / 5d, // Labor Day
					2016y / October / 10d, // Columbus Day
					2016y / November / 11d, // Veterans Day
					2016y / November / 24d, // Thanksgiving Day
					2016y / December / 26d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day
					2017y / January / 16d, // Birthday of Martin Luther King, Jr.
					2017y / February / 20d, // Washington's Birthday
					2017y / May / 29d, // Memorial Day
					2017y / July / 4d, // Independence Day
					2017y / September / 4d, // Labor Day
					2017y / October / 9d, // Columbus Day
					2017y / November / 23d, // Thanksgiving Day
					2017y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				// December 5, 2018 (National Day of Mourning for President George H.W. Bush) is a business day: "As publication of the Effective Federal Funds Rate (EFFR) and Overnight Bank Funding Rate (OBFR)
				// follow the Federal Reserve Bank of New York's holiday schedule, there will be no change" (https://www.newyorkfed.org/markets/opolicy/operating_policy_181204, retrieved 19 December 2026);
				// (the first version of ISDA's guidance said that the New York Fed would be closed, https://www.isda.org/a/lRFEE/George-H-W-Bush-national-day-of-mourning-on-December-5-2018-ISDA-guidance.pdf, the updated one did not)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 15d, // Birthday of Martin Luther King, Jr.
					2018y / February / 19d, // Washington's Birthday
					2018y / May / 28d, // Memorial Day
					2018y / July / 4d, // Independence Day
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 12d, // Veterans Day
					2018y / November / 22d, // Thanksgiving Day
					2018y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 21d, // Birthday of Martin Luther King, Jr.
					2019y / February / 18d, // Washington's Birthday
					2019y / May / 27d, // Memorial Day
					2019y / July / 4d, // Independence Day
					2019y / September / 2d, // Labor Day
					2019y / October / 14d, // Columbus Day
					2019y / November / 11d, // Veterans Day
					2019y / November / 28d, // Thanksgiving Day
					2019y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 20d, // Birthday of Martin Luther King, Jr.
					2020y / February / 17d, // Washington's Birthday
					2020y / May / 25d, // Memorial Day
					2020y / September / 7d, // Labor Day
					2020y / October / 12d, // Columbus Day
					2020y / November / 11d, // Veterans Day
					2020y / November / 26d, // Thanksgiving Day
					2020y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 18d, // Birthday of Martin Luther King, Jr.
					2021y / February / 15d, // Washington's Birthday
					2021y / May / 31d, // Memorial Day
					2021y / July / 5d, // Independence Day
					2021y / September / 6d, // Labor Day
					2021y / October / 11d, // Columbus Day
					2021y / November / 11d, // Veterans Day
					2021y / November / 25d // Thanksgiving Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2022 = schedule::dates
				{
					2022y / January / 17d, // Birthday of Martin Luther King, Jr.
					2022y / February / 21d, // Washington's Birthday
					2022y / May / 30d, // Memorial Day
					2022y / June / 20d, // Juneteenth National Independence Day
					2022y / July / 4d, // Independence Day
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 11d, // Veterans Day
					2022y / November / 24d, // Thanksgiving Day
					2022y / December / 26d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day
					2023y / January / 16d, // Birthday of Martin Luther King, Jr.
					2023y / February / 20d, // Washington's Birthday
					2023y / May / 29d, // Memorial Day
					2023y / June / 19d, // Juneteenth National Independence Day
					2023y / July / 4d, // Independence Day
					2023y / September / 4d, // Labor Day
					2023y / October / 9d, // Columbus Day
					2023y / November / 23d, // Thanksgiving Day
					2023y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added),
				// dates from the Federal Reserve holiday rule, to be confirmed against EFFR publication dates
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 15d, // Birthday of Martin Luther King, Jr.
					2024y / February / 19d, // Washington's Birthday
					2024y / May / 27d, // Memorial Day
					2024y / June / 19d, // Juneteenth National Independence Day
					2024y / July / 4d, // Independence Day
					2024y / September / 2d, // Labor Day
					2024y / October / 14d, // Columbus Day
					2024y / November / 11d, // Veterans Day
					2024y / November / 28d, // Thanksgiving Day
					2024y / December / 25d // Christmas Day
				};

				// New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (archived copy for this year to be added)
				// January 9, 2025 (National Day of Mourning for President Carter) is a business day: the New York Fed said that its Holiday Schedule remains unchanged and the EFFR and OBFR are published
				// (https://www.newyorkfed.org/markets/opolicy/operating_policy_250102, retrieved 19 December 2026)
				// December 24 and 26, 2025 (Executive Order 14371) are business days: the Federal Reserve Banks stay open (see America/USA)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 20d, // Birthday of Martin Luther King, Jr.
					2025y / February / 17d, // Washington's Birthday
					2025y / May / 26d, // Memorial Day
					2025y / June / 19d, // Juneteenth National Independence Day
					2025y / July / 4d, // Independence Day
					2025y / September / 1d, // Labor Day
					2025y / October / 13d, // Columbus Day
					2025y / November / 11d, // Veterans Day
					2025y / November / 27d, // Thanksgiving Day
					2025y / December / 25d // Christmas Day
				};

				// K.8 Holidays Observed by the Federal Reserve System 2026-2030: https://www.federalreserve.gov/aboutthefed/k8.htm (retrieved 19 December 2026)
				// and New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (2026-2029, retrieved 19 December 2026)
				// (Independence Day falls on a Saturday: the Banks are open on Friday, July 3, 2026; December 24, 2026 is a business day, see America/USA)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 19d, // Birthday of Martin Luther King, Jr.
					2026y / February / 16d, // Washington's Birthday
					2026y / May / 25d, // Memorial Day
					2026y / June / 19d, // Juneteenth National Independence Day
					2026y / September / 7d, // Labor Day
					2026y / October / 12d, // Columbus Day
					2026y / November / 11d, // Veterans Day
					2026y / November / 26d, // Thanksgiving Day
					2026y / December / 25d // Christmas Day
				};

				// K.8 Holidays Observed by the Federal Reserve System 2026-2030: https://www.federalreserve.gov/aboutthefed/k8.htm (retrieved 19 December 2026)
				// and New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (2026-2029, retrieved 19 December 2026)
				// (Juneteenth and Christmas Day fall on a Saturday: the Banks are open on Friday, June 18 and Friday, December 24, 2027;
				// Independence Day falls on a Sunday: closed on Monday, July 5, 2027)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 18d, // Birthday of Martin Luther King, Jr.
					2027y / February / 15d, // Washington's Birthday
					2027y / May / 31d, // Memorial Day
					2027y / July / 5d, // Independence Day
					2027y / September / 6d, // Labor Day
					2027y / October / 11d, // Columbus Day
					2027y / November / 11d, // Veterans Day
					2027y / November / 25d // Thanksgiving Day
				};

				// K.8 Holidays Observed by the Federal Reserve System 2026-2030: https://www.federalreserve.gov/aboutthefed/k8.htm (retrieved 19 December 2026)
				// and New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (2026-2029, retrieved 19 December 2026)
				// (New Year's Day and Veterans Day fall on a Saturday: the Banks are open on Friday, December 31, 2027 and Friday, November 10, 2028)
				const auto _2028 = schedule::dates
				{
					2028y / January / 17d, // Birthday of Martin Luther King, Jr.
					2028y / February / 21d, // Washington's Birthday
					2028y / May / 29d, // Memorial Day
					2028y / June / 19d, // Juneteenth National Independence Day
					2028y / July / 4d, // Independence Day
					2028y / September / 4d, // Labor Day
					2028y / October / 9d, // Columbus Day
					2028y / November / 23d, // Thanksgiving Day
					2028y / December / 25d // Christmas Day
				};

				// K.8 Holidays Observed by the Federal Reserve System 2026-2030: https://www.federalreserve.gov/aboutthefed/k8.htm (retrieved 19 December 2026)
				// and New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (2026-2029, retrieved 19 December 2026)
				// (Veterans Day falls on a Sunday: closed on Monday, November 12, 2029)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 15d, // Birthday of Martin Luther King, Jr.
					2029y / February / 19d, // Washington's Birthday
					2029y / May / 28d, // Memorial Day
					2029y / June / 19d, // Juneteenth National Independence Day
					2029y / July / 4d, // Independence Day
					2029y / September / 3d, // Labor Day
					2029y / October / 8d, // Columbus Day
					2029y / November / 12d, // Veterans Day
					2029y / November / 22d, // Thanksgiving Day
					2029y / December / 25d // Christmas Day
				};

				// K.8 Holidays Observed by the Federal Reserve System 2026-2030: https://www.federalreserve.gov/aboutthefed/k8.htm (retrieved 19 December 2026)
				// and New York Fed Holiday Schedule page https://www.newyorkfed.org/aboutthefed/holiday_schedule (2026-2029, retrieved 19 December 2026)
				const auto _2030 = schedule::dates
				{
					2030y / January / 1d, // New Year's Day
					2030y / January / 21d, // Birthday of Martin Luther King, Jr.
					2030y / February / 18d, // Washington's Birthday
					2030y / May / 27d, // Memorial Day
					2030y / June / 19d, // Juneteenth National Independence Day
					2030y / July / 4d, // Independence Day
					2030y / September / 2d, // Labor Day
					2030y / October / 14d, // Columbus Day
					2030y / November / 11d, // Veterans Day
					2030y / November / 28d, // Thanksgiving Day
					2030y / December / 25d // Christmas Day
				};


				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2000.cbegin(), _2000.cend());
					holidays.insert(_2001.cbegin(), _2001.cend());
					holidays.insert(_2002.cbegin(), _2002.cend());
					holidays.insert(_2003.cbegin(), _2003.cend());
					holidays.insert(_2004.cbegin(), _2004.cend());
					holidays.insert(_2005.cbegin(), _2005.cend());
					holidays.insert(_2006.cbegin(), _2006.cend());
					holidays.insert(_2007.cbegin(), _2007.cend());
					holidays.insert(_2008.cbegin(), _2008.cend());
					holidays.insert(_2009.cbegin(), _2009.cend());
					holidays.insert(_2010.cbegin(), _2010.cend());
					holidays.insert(_2011.cbegin(), _2011.cend());
					holidays.insert(_2012.cbegin(), _2012.cend());
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015.cbegin(), _2015.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018.cbegin(), _2018.cend());
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());

					return schedule{
						days_period{ 2000y / FirstDayOfJanuary, 2020y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022.cbegin(), _2022.cend());
					holidays.insert(_2023.cbegin(), _2023.cend());
					holidays.insert(_2024.cbegin(), _2024.cend());
					holidays.insert(_2025.cbegin(), _2025.cend());
					holidays.insert(_2026.cbegin(), _2026.cend());
					holidays.insert(_2027.cbegin(), _2027.cend());
					holidays.insert(_2028.cbegin(), _2028.cend());
					holidays.insert(_2029.cbegin(), _2029.cend());
					holidays.insert(_2030.cbegin(), _2030.cend());

					return schedule{
						days_period{ 2021y / FirstDayOfJanuary, 2030y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_generated_schedule_part0() -> schedule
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
					cal.substitute(SundayFollowing);

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part1() -> schedule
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
					};

					const auto s = make_holiday_schedule(
						util::years_period{ 2031y, Epoch.get_until().year() },
						rules
					);

					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(SundayFollowing);

					return cal.get_schedule();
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
			//   "Lincoln's Birthday and Election Day are not holidays on which the New York State Department of Financial Services or the Federal Reserve Bank of New York are closed"
			//   (see America/FRBNY above), so a "banks authorized or required by law to close" definition of a New York business day follows this calendar,
			//   while a "banks open for general business" one (ISDA, SOFR swap payments) follows America/FRBNY
			// - New York City public schools and city offices close on Election Day as well, but the city has no public holidays of its own in law
			// - days appointed by the President: national days of mourning (June 11, 2004, January 2, 2007, December 5, 2018, January 9, 2025) are not included yet -
			//   whether they are "general religious observances" under section 24 (the proclamations call on people to assemble in their places of worship) is to be checked,
			//   e.g. against DFS letters for those days; for national banks the OCC allowed closing only "in any state in which the governor or other authorized official
			//   has declared a legal holiday" (e.g. https://www.occ.gov/news-issuances/news-releases/2018/nr-occ-2018-132.html, retrieved 19 December 2026)
			// - emergencies (e.g. Hurricane Sandy on October 29 and 30, 2012) are not public holidays under section 24: under section 24-a the Governor can declare
			//   a bank holiday for a "holiday area", and a bank can close an affected office (https://www.dfs.ny.gov/industry_guidance/industry_letters/il20030918_authority_banks_to_close_absent_governor_declaration),
			//   so such closings are not in this calendar (to be checked whether the Governor declared a bank holiday for Sandy)
			// - the known part starts in 2000, as America/FRBNY
			namespace New_York
			{

				const auto _LincolnsBirthday = named_holiday{ February / 12d };
				const auto _FlagDay = weekday_indexed_holiday{ June / Sunday[2] };
				const auto _FirstMondayOfNovember = weekday_indexed_holiday{ November / Monday[1] };
				const auto _ElectionDay = offset_holiday{ &_FirstMondayOfNovember, days{ 1 } }; // general election day, New York Election Law section 8-100: the Tuesday next succeeding the first Monday in November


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


				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2000.cbegin(), _2000.cend());
					holidays.insert(_2001.cbegin(), _2001.cend());
					holidays.insert(_2002.cbegin(), _2002.cend());
					holidays.insert(_2003.cbegin(), _2003.cend());
					holidays.insert(_2004.cbegin(), _2004.cend());
					holidays.insert(_2005.cbegin(), _2005.cend());
					holidays.insert(_2006.cbegin(), _2006.cend());
					holidays.insert(_2007.cbegin(), _2007.cend());
					holidays.insert(_2008.cbegin(), _2008.cend());
					holidays.insert(_2009.cbegin(), _2009.cend());
					holidays.insert(_2010.cbegin(), _2010.cend());
					holidays.insert(_2011.cbegin(), _2011.cend());
					holidays.insert(_2012.cbegin(), _2012.cend());
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015.cbegin(), _2015.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018.cbegin(), _2018.cend());
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());

					return schedule{
						days_period{ 2000y / FirstDayOfJanuary, 2020y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022.cbegin(), _2022.cend());
					holidays.insert(_2023.cbegin(), _2023.cend());
					holidays.insert(_2024.cbegin(), _2024.cend());
					holidays.insert(_2025.cbegin(), _2025.cend());
					holidays.insert(_2026.cbegin(), _2026.cend());
					holidays.insert(_2027.cbegin(), _2027.cend());
					holidays.insert(_2028.cbegin(), _2028.cend());
					holidays.insert(_2029.cbegin(), _2029.cend());
					holidays.insert(_2030.cbegin(), _2030.cend());

					return schedule{
						days_period{ 2021y / FirstDayOfJanuary, 2030y / LastDayOfDecember },
						std::move(holidays)
					};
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

					const auto s1 = make_holiday_schedule(period, rules_with_next_day);

					// substitute moves Sunday holidays to the next day (and leaves Saturday ones),
					// so s1 is included as well to keep the Sunday holidays
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						s1
					};
					cal1.substitute(SundayFollowing);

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

					return s1 | cal1.get_schedule() | s2;
				}

			}


			namespace SIFMA
			{

				const auto _2012a = schedule::dates
				{
					2012y / January / 2d, // New Year's Day 2012
					2012y / January / 16d, // Martin Luther King Day
					2012y / February / 20d, // President's Day
					// 2012 April 6 Recommended Early Close (12:00PM)
					// No Good Friday
					2012y / May / 28d, // Memorial Day
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					2012y / November / 12d, // Veterans Day
					// 2012 November 23 Recommended Early Close (2pm EST)
					2012y / November / 22d, // Thanksgiving Day
					// 2012 December 24 Recommended Early Close (2pm EST)
					2012y / December / 25d // Christmas Day
					// 2012 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2012b = schedule::dates
				{
					2012y / January / 2d, // New Year's Day 2012
					2012y / January / 16d, // Martin Luther King Day
					2012y / February / 20d, // President's Day
					// 2012 April 6 Recommended Early Close (12:00PM)
					// No Good Friday
					2012y / May / 28d, // Memorial Day
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					// 2012 October 29 Recommended Early Close (12:00PM)
					2012y / October / 30d, // N/A (Hurricane Sandy)
					2012y / November / 12d, // Veterans Day
					// 2012 November 23 Recommended Early Close (2pm EST)
					2012y / November / 22d, // Thanksgiving Day
					// 2012 December 24 Recommended Early Close (2pm EST)
					2012y / December / 25d // Christmas Day
					// 2012 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 21d, // Martin Luther King Day
					2013y / February / 18d, // President's Day
					// 2013 March 28 Recommended Early Close (2pm EST)
					2013y / March / 29d, // Good Friday
					// 2013 May 24 Recommended Early Close (2pm EST)
					2013y / May / 27d, // Memorial Day
					2013y / July / 4d, // Independence Day
					2013y / September / 2d, // Labor Day
					2013y / October / 14d, // Columbus Day
					2013y / November / 11d, // Veterans Day
					// 2013 November 29 Recommended Early Close (2pm EST)
					2013y / November / 28d, // Thanksgiving Day
					// 2013 December 24 Recommended Early Close (2pm EST)
					2013y / December / 25d // Christmas Day
					// 2013 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day 2014
					2014y / January / 20d, // Martin Luther King Day
					2014y / February / 17d, // President's Day
					// 2014 April 17 Recommended Early Close (2pm EST)
					2014y / April / 18d, // Good Friday
					// 2014 May 23 Recommended Early Close (2pm EST)
					2014y / May / 26d, // Memorial Day
					// 2014 July 3 Recommended Early Close (2pm EST)
					2014y / July / 4d, // Independence Day
					2014y / September / 1d, // Labor Day
					2014y / October / 13d, // Columbus Day
					2014y / November / 11d, // Veterans Day
					// 2014 NOvember 28 Recommended Early Close (2pm EST)
					2014y / November / 27d, // Thanksgiving Day
					// 2014 December 24 Recommended Early Close (2pm EST)
					2014y / December / 25d // Christmas Day
					// 2014 December 31 Recommended Early Close (2pm EST)
				};

				// 2015 as first recommended, from http://www.sifma.org/services/holiday-schedule/ (Wayback Machine captures of January 2, 2014 and November 5, 2014,
				// copied by the author on 21 December 2026): a full close on Good Friday
				// (also in SIFMA's "Holiday Recommendations 1996 - 2019", December 2018, which kept this first recommendation)
				const auto _2015a = schedule::dates
				{
					2015y / January / 1d, // New Year's Day 2015
					// 2014 December 31 Recommended Early Close (2pm EST)
					2015y / January / 19d, // Martin Luther King Day
					2015y / February / 16d, // President’s Day
					// 2015 April 2 Recommended Early Close (2pm EST)
					2015y / April / 3d, // Good Friday
					// 2015 May 22 Recommended Early Close (2pm EST)
					2015y / May / 25d, // Memorial Day
					// 2015 July 2 Recommended Early Close (2pm EST)
					2015y / July / 3d, // Independence Day
					2015y / September / 7d, // Labor Day
					2015y / October / 12d, // Columbus Day
					2015y / November / 11d, // Veterans Day
					// 2015 November 27 Recommended Early Close (2pm EST)
					2015y / November / 26d, // Thanksgiving Day
					// 2015 December 24 Recommended Early Close (2pm EST)
					2015y / December / 25d // Christmas Day
					// 2015 December 31 Recommended Early Close (2pm EST)
				};

				// 2015 as changed: the same page on the Wayback Machine capture of December 23, 2014 (copied by the author on 21 December 2026)
				// has "Friday, April 3, 2015 - NOON Close" for Good Friday, and no early close before Independence Day;
				// the change was published between the captures of November 5, 2014 (still a full close) and December 23, 2014
				// (probably with SIFMA's December 2014 recommendations for 2015 and 2016, a release which was not found),
				// so the version is from December 23, 2014, the first day it is known for certain
				// (also https://www.sifma.org/resources/guides-playbooks/us-holiday-archive: "Early Close (12:00 Noon Eastern Time) Friday, April 3, 2015")
				const auto _2015b = schedule::dates
				{
					2015y / January / 1d, // New Year's Day 2015
					// 2014 December 31 Recommended Early Close (2pm EST)
					2015y / January / 19d, // Martin Luther King Day
					2015y / February / 16d, // President’s Day
					// Good Friday: Early Close (12:00 p.m. ET): Friday, April 3, 2015, not a full close, as the Employment Situation (NFP) was released that morning:
					// "SIFMA has confirmed its early close recommendation of 12:00 p.m., ET, on Friday, April 3, ... Consistent with past practice, SIFMA is making
					// an early close, rather than a full close, recommendation due to the scheduled release of Bureau of Labor Statistics' March 2015 employment data"
					// (https://www.sifma.org/news/press-releases/sifma-recommends-early-market-close-on-april-3-for-trading-of-us-dollar-denominated-fixed-income-securities-in-the-us-in-observance-of-the-good-friday-holiday, 9 March 2015),
					// and the Treasury market traded that day (the 10-year Treasury yield, H.15 / FRED DGS10, has a value for April 3, 2015, as for April 6, 2012,
					// but not for the full closes on April 18, 2014 and March 25, 2016)
					// 2015 May 22 Recommended Early Close (2pm EST)
					2015y / May / 25d, // Memorial Day
					// no early close before Independence Day (July 2 was dropped by December 23, 2014)
					2015y / July / 3d, // Independence Day
					2015y / September / 7d, // Labor Day
					2015y / October / 12d, // Columbus Day
					2015y / November / 11d, // Veterans Day
					// 2015 November 27 Recommended Early Close (2pm EST)
					2015y / November / 26d, // Thanksgiving Day
					// 2015 December 24 Recommended Early Close (2pm EST)
					2015y / December / 25d // Christmas Day
					// 2015 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day 2016
					2016y / January / 18d, // Martin Luther King Day
					2016y / February / 15d, // President’s Day
					// 2016 March 24 Recommended Early Close (2pm EST)
					2016y / March / 25d, // Good Friday
					// 2016 May 27 Recommended Early Close (2pm EST)
					2016y / May / 30d, // Memorial Day
					// 2016 July 1 Recommended Early Close (2pm EST)
					2016y / July / 4d, // Independence Day
					2016y / September / 5d, // Labor Day
					2016y / October / 10d, // Columbus Day
					2016y / November / 11d, // Veterans Day
					// 2016 November 25 Recommended Early Close (2pm EST)
					2016y / November / 24d, // Thanksgiving Day
					// 2016 December 23 Recommended Early Close (2pm EST)
					2016y / December / 26d // Christmas Day
					// 2016 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day 2017
					2017y / January / 16d, // Martin Luther King Day
					2017y / February / 20d, // President's Day
					// 2017 Aprul 13 Recommended Early Close (2pm EST)
					2017y / April / 14d, // Good Friday
					// 2017 May 26 Recommended Early Close (2pm EST)
					2017y / May / 29d, // Memorial Day
					// 2017 July 3 Recommended Early Close (2pm EST)
					2017y / July / 4d, // Independence Day
					2017y / September / 4d, // Labor Day
					2017y / October / 9d, // Columbus Day
					// 2017 November 24 Recommended Early Close (2pm EST)
					2017y / November / 23d, // Thanksgiving Day
					// 2017 December 22 Recommended Early Close (2pm EST)
					2017y / December / 25d // Christmas Day
					// 2017 December 29 Recommended Early Close (2pm EST)
				};

				// above is from "SIFMA Holiday Recommendations 1996 - 2019"

				const auto _2018a = schedule::dates
				{
					2018y / January / 1d, // New Year's Day 2017/2018
					2018y / January / 15d, // Martin Luther King Day
					2018y / February / 19d, // Presidents Day
					2018y / March / 30d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, March 29, 2018
					2018y / May / 28d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 25, 2018
					2018y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, July 3, 2018
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 12d, // Veterans Day
					2018y / November / 22d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 23, 2018
					2018y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Monday, December 24, 2018
					// Early Close (2:00 p.m. Eastern Time): Monday, December 31, 2018
				};

				const auto _2018b = schedule::dates
				{
					2018y / January / 1d, // New Year's Day 2017/2018
					2018y / January / 15d, // Martin Luther King Day
					2018y / February / 19d, // Presidents Day
					2018y / March / 30d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, March 29, 2018
					2018y / May / 28d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 25, 2018
					2018y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, July 3, 2018
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 12d, // Veterans Day
					2018y / November / 22d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 23, 2018
					2018y / December / 5d, // In Honor of Former President George H.W.Bush
					2018y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Monday, December 24, 2018
					// Early Close (2:00 p.m. Eastern Time): Monday, December 31, 2018
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day 2018/2019
					2019y / January / 21d, // Martin Luther King Day
					2019y / February / 18d, // Presidents Day
					2019y / April / 19d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 18, 2019
					2019y / May / 27d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 24, 2019
					2019y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Wednesday, July 3, 2019
					2019y / September / 2d, // Labor Day
					2019y / October / 14d, // Columbus Day
					2019y / November / 11d, // Veterans Day
					2019y / November / 28d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 29, 2019
					2019y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 24, 2019
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 31, 2019
				};
				
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day 2019/2020
					2020y / January / 20d, // Martin Luther King Day
					2020y / February / 17d, // Presidents Day
					2020y / April / 10d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 9, 2020
					2020y / May / 25d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 22, 2020
					2020y / July / 3d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, July 2, 2020
					2020y / September / 7d, // Labor Day
					2020y / October / 12d, // Columbus Day
					2020y / November / 11d, // Veterans Day
					2020y / November / 26d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 27, 2020
					2020y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 24, 2020
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 31, 2020
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day 2020/2021
					2021y / January / 18d, // Martin Luther King Day
					2021y / February / 15d, // Presidents Day
					// Early Close Only (12:00 p.m.Eastern Time): Friday, April 2, 2021 – Confirmed based on the BLS Employment Situation Release Schedule
					2021y / May / 31d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 28, 2021
					2021y / July / 5d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Friday, July 2, 2021
					2021y / September / 6d, // Labor Day
					2021y / October / 11d, // Columbus Day
					2021y / November / 11d, // Veterans Day
					2021y / November / 25d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 26, 2021
					2021y / December / 24d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 23, 2021
					// Early Close Only (2:00 p.m. Eastern Time): Friday, December 31, 2021
				};

				const auto _2022a = schedule::dates
				{
					// No New Year's Day 2021/2022
					2022y / January / 17d, // Martin Luther King Day
					2022y / February / 21d, // Presidents Day
					2022y / April / 15d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 14, 2022
					2022y / May / 30d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 27, 2022
					2022y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Friday, July 1, 2022
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 11d, // Veterans Day
					2022y / November / 24d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 25, 2022
					2022y / December / 26d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Friday, December 23, 2022
					// Early Close (2:00 p.m. Eastern Time): Friday, December 30, 2022
				};

				const auto _2022b = schedule::dates
				{
					// No New Year's Day 2021/2022
					2022y / January / 17d, // Martin Luther King Day
					2022y / February / 21d, // Presidents Day
					2022y / April / 15d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 14, 2022
					2022y / May / 30d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 27, 2022
					2022y / June / 20d, // Juneteenth
					2022y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Friday, July 1, 2022
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 11d, // Veterans Day
					2022y / November / 24d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 25, 2022
					2022y / December / 26d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Friday, December 23, 2022
					// Early Close (2:00 p.m. Eastern Time): Friday, December 30, 2022
				};

				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day 2022/2023
					2023y / January / 16d, // Martin Luther King Day
					2023y / February / 20d, // Presidents Day
					// Good Friday Early Close Only (12:00 p.m.Eastern Time): Friday, April 7, 2023 - Early Close is recommended rather than a full close to accommodate the release of US employment data
					2023y / May / 29d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 26, 2023
					2023y / June / 19d, // Juneteenth
					2023y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Monday, July 3, 2023
					2023y / September / 4d, // Labor Day
					2023y / October / 9d, // Columbus Day
					// No Veterans Day
					2023y / November / 23d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 24, 2023
					2023y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Friday, December 22, 2023
					// Early Close (2:00 p.m. Eastern Time): Friday, December 29, 2023
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year’s Day 2023/2024
					2024y / January / 15d, // Martin Luther King Day
					2024y / February / 19d, // Presidents Day
					2024y / March / 29d, // Good Friday
					// Early Close (2:00 p.m.Eastern Time): Thursday, March 28, 2024
					2024y / May / 27d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 24, 2024
					2024y / June / 19d, // Juneteenth
					2024y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Wednesday, July 3, 2024
					2024y / September / 2d, // Labor Day
					2024y / October / 14d, // Columbus Day
					2024y / November / 11d, // Veterans Day
					2024y / November / 28d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 29, 2024
					2024y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 24, 2024
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 31, 2024
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year’s Day 2024/2025
					2025y / January / 20d, // Martin Luther King Day
					2025y / February / 17d, // Presidents Day
					2025y / April / 18d, // Good Friday
					// Early Close (2:00 p.m.Eastern Time): Thursday, April 17, 2025
					2025y / May / 26d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 23, 2025
					2025y / June / 19d, // Juneteenth
					2025y / July / 4d, // U.S. Independence Day (observed)
					// Early Close (2:00 p.m. Eastern Time): Thursday, July 3, 2025
					2025y / September / 1d, // Labor Day
					2025y / October / 13d, // Columbus Day
					2025y / November / 11d, // Veterans Day
					2025y / November / 27d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 28, 2025
					2025y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Wednesday, December 24, 2025
					// Early Close (2:00 p.m. Eastern Time): Wednesday, December 31, 2025
				};

				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year’s Day 2025/2026
					2026y / January / 19d, // Martin Luther King Day
					2026y / February / 16d, // Presidents Day
					// Good Friday Early Close (12:00 p.m. Eastern Time): Friday,
					2026y / May / 25d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 22, 2026
					2026y / June / 19d, // Juneteenth
					2026y / July / 3d, // U.S. Independence Day (observed)
					// Early Close (2:00 p.m.Eastern Time): Thursday, July 2, 2026
					2026y / September / 7d, // Labor Day
					2026y / October / 12d, // Columbus Day
					2026y / November / 11d, // Veterans Day
					2026y / November / 26d, // Thanksgiving Day
					// Early Close (2:00 p.m.Eastern Time): Friday, November 27, 2026
					2026y / December / 25d // Christmas Day
					// Early Close (2:00 p.m.Eastern Time): Thursday, December 24, 2026
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 31, 2026
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year’s Day 2026/2027
					2027y / January / 18d, // Martin Luther King Day
					2027y / February / 15d, // Presidents Day
					2027y / March / 26d, // Good Friday
					// Early Close (2:00 p.m.Eastern Time): Thursday, March 25, 2027
					2027y / May / 31d, // Memorial Day
					// Early Close (2:00 p.m.Eastern Time): Friday, May 28, 2027
					2027y / June / 18d, // Juneteenth
					2027y / July / 5d, // U.S. Independence Day (observed)
					// Early Close (2:00 p.m. Eastern Time): Friday, July 2, 2027
					2027y / September / 6d, // Labor Day
					2027y / October / 11d, // Columbus Day
					2027y / November / 11d, // Veterans Day
					2027y / November / 25d, // Thanksgiving Day
					// Early Close (2:00 p.m.Eastern Time): Friday, November 26, 2027
					2027y / December / 24d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 23, 2027
					// Early Close (2:00 p.m. Eastern Time): Friday, December 31, 2027
				};

				// https://www.sifma.org/resources/guides-playbooks/holiday-schedule (2028 tab, copied by the author on 21 December 2026),
				// from "SIFMA Issues 2027 and 2028 Fixed Income Recommendations for Full & Early Holiday Closes in the U.S., U.K., and Japan" (17 December 2026),
				// which also confirmed 2027 without a change
				// (2027 and 2028 are the same as the generated part gives, so no separate version is needed, see static_data.h)
				const auto _2028 = schedule::dates
				{
					// New Year’s Day 2027/2028: Early Close only (2:00 p.m. Eastern Time): Friday, December 31, 2027 (January 1, 2028 is a Saturday)
					2028y / January / 17d, // Martin Luther King Day
					2028y / February / 21d, // Presidents Day
					2028y / April / 14d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 13, 2028
					2028y / May / 29d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 26, 2028
					2028y / June / 19d, // Juneteenth
					2028y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Monday, July 3, 2028
					2028y / September / 4d, // Labor Day
					2028y / October / 9d, // Columbus Day
					// No Veterans Day (Saturday, November 11, 2028)
					2028y / November / 23d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 24, 2028
					2028y / December / 25d // Christmas Day
				};


				static auto _make_known_schedule_part0a() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2012a.cbegin(), _2012a.cend());

					return schedule{
						days_period{ 2012y / FirstDayOfJanuary, 2012y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part0b() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2012b.cbegin(), _2012b.cend());

					return schedule{
						days_period{ 2012y / FirstDayOfJanuary, 2012y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1a() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015b.cbegin(), _2015b.cend()); // before SIFMA published its 2015 recommendations: the same as the rules give (see _2015b)
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018a.cbegin(), _2018a.cend());

					return schedule{
						days_period{ 2013y / FirstDayOfJanuary, 2018y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1b() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015a.cbegin(), _2015a.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018a.cbegin(), _2018a.cend());

					return schedule{
						days_period{ 2013y / FirstDayOfJanuary, 2018y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1c() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015b.cbegin(), _2015b.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018b.cbegin(), _2018b.cend());

					return schedule{
						days_period{ 2013y / FirstDayOfJanuary, 2018y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part2a() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022a.cbegin(), _2022a.cend());

					return schedule{
						days_period{ 2019y / FirstDayOfJanuary, 2022y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part2b() -> schedule
				{

					auto holidays = schedule::dates{};
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022b.cbegin(), _2022b.cend());

					return schedule{
						days_period{ 2019y / FirstDayOfJanuary, 2022y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part3() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2023.cbegin(), _2023.cend());
					holidays.insert(_2024.cbegin(), _2024.cend());
					holidays.insert(_2025.cbegin(), _2025.cend());
					holidays.insert(_2026.cbegin(), _2026.cend());
					holidays.insert(_2027.cbegin(), _2027.cend());
					holidays.insert(_2028.cbegin(), _2028.cend());

					return schedule{
						days_period{ 2023y / January / 1d, 2028y / LastDayOfDecember },
						std::move(holidays)
					};
				}


				// is there a way to forecast when full days are demoted to half days?
				static auto _make_generated_schedule_part0() -> schedule
				{
					const auto p = util::years_period{ 2013y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					// Good Friday is a full close, apart from the years when the Employment Situation (NFP) is released on it,
					// when SIFMA recommends an early close at noon instead (so the day is a business day, see static_data.h):
					// "Good Friday, which is normally a full market close, is sometimes changed to a recommended open with an early close of noon
					// if the Bureau of Labor Statistics is scheduled to release monthly non-farm payroll numbers"
					// (https://www.sifma.org/news/blog/closing-time, 23 May 2013; also each Good Friday release, e.g. 9 March 2015, 17 March 2021, 23 March 2023,
					// "Consistent with past practice, SIFMA is making an early close, rather than a full close, recommendation due to the scheduled release ...")
					// (only the release for March can fall on Good Friday - it is the first or second Friday of April -, and neither day is a federal holiday,
					// so the federal adjustment of the release date does not matter here; the next such years are 2034 and 2037)
					// (America/SOFR has no such exception: the New York Fed does not publish SOFR on Good Friday, as the repo market observes the holiday)
					const auto good_friday = make_holiday_schedule(p, annual_holiday_storage{ &GoodFriday });
					const auto march_employment_situation = make_holiday_schedule(p, annual_holiday_storage{ &_EmploymentSituationAprilRelease });

					auto s0 = make_holiday_schedule(p, rules0) | (good_friday & ~march_employment_situation);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) }; // list of US holidays is as such as we can get away with this
					cal0.substitute(Following);

					// here we do not follow K.8 calendar (sometimes we'll have a K.8 business day, but not a business day in SIFMA)
					const auto rules1 = annual_holiday_storage{
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part1() -> schedule
				{
					const auto p = util::years_period{ 2019y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					// Good Friday is a full close, apart from the years when the Employment Situation (NFP) is released on it,
					// when SIFMA recommends an early close at noon instead (so the day is a business day, see static_data.h):
					// "Good Friday, which is normally a full market close, is sometimes changed to a recommended open with an early close of noon
					// if the Bureau of Labor Statistics is scheduled to release monthly non-farm payroll numbers"
					// (https://www.sifma.org/news/blog/closing-time, 23 May 2013; also each Good Friday release, e.g. 9 March 2015, 17 March 2021, 23 March 2023,
					// "Consistent with past practice, SIFMA is making an early close, rather than a full close, recommendation due to the scheduled release ...")
					// (only the release for March can fall on Good Friday - it is the first or second Friday of April -, and neither day is a federal holiday,
					// so the federal adjustment of the release date does not matter here; the next such years are 2034 and 2037)
					// (America/SOFR has no such exception: the New York Fed does not publish SOFR on Good Friday, as the repo market observes the holiday)
					const auto good_friday = make_holiday_schedule(p, annual_holiday_storage{ &GoodFriday });
					const auto march_employment_situation = make_holiday_schedule(p, annual_holiday_storage{ &_EmploymentSituationAprilRelease });

					auto s0 = make_holiday_schedule(p, rules0) | (good_friday & ~march_employment_situation);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) };
					cal0.substitute(Following);

					const auto rules1 = annual_holiday_storage{
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part2() -> schedule
				{
					const auto p = util::years_period{ 2023y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					// Good Friday is a full close, apart from the years when the Employment Situation (NFP) is released on it,
					// when SIFMA recommends an early close at noon instead (so the day is a business day, see static_data.h):
					// "Good Friday, which is normally a full market close, is sometimes changed to a recommended open with an early close of noon
					// if the Bureau of Labor Statistics is scheduled to release monthly non-farm payroll numbers"
					// (https://www.sifma.org/news/blog/closing-time, 23 May 2013; also each Good Friday release, e.g. 9 March 2015, 17 March 2021, 23 March 2023,
					// "Consistent with past practice, SIFMA is making an early close, rather than a full close, recommendation due to the scheduled release ...")
					// (only the release for March can fall on Good Friday - it is the first or second Friday of April -, and neither day is a federal holiday,
					// so the federal adjustment of the release date does not matter here; the next such years are 2034 and 2037)
					// (America/SOFR has no such exception: the New York Fed does not publish SOFR on Good Friday, as the repo market observes the holiday)
					const auto good_friday = make_holiday_schedule(p, annual_holiday_storage{ &GoodFriday });
					const auto march_employment_situation = make_holiday_schedule(p, annual_holiday_storage{ &_EmploymentSituationAprilRelease });

					auto s0 = make_holiday_schedule(p, rules0) | (good_friday & ~march_employment_situation);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) };
					cal0.substitute(Following);

					const auto rules1 = annual_holiday_storage{
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part3() -> schedule
				{
//					const auto p = util::years_period{ 2028y, Epoch.get_until().year() };
					const auto p = util::years_period{ 2029y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					// Good Friday is a full close, apart from the years when the Employment Situation (NFP) is released on it,
					// when SIFMA recommends an early close at noon instead (so the day is a business day, see static_data.h):
					// "Good Friday, which is normally a full market close, is sometimes changed to a recommended open with an early close of noon
					// if the Bureau of Labor Statistics is scheduled to release monthly non-farm payroll numbers"
					// (https://www.sifma.org/news/blog/closing-time, 23 May 2013; also each Good Friday release, e.g. 9 March 2015, 17 March 2021, 23 March 2023,
					// "Consistent with past practice, SIFMA is making an early close, rather than a full close, recommendation due to the scheduled release ...")
					// (only the release for March can fall on Good Friday - it is the first or second Friday of April -, and neither day is a federal holiday,
					// so the federal adjustment of the release date does not matter here; the next such years are 2034 and 2037)
					// (America/SOFR has no such exception: the New York Fed does not publish SOFR on Good Friday, as the repo market observes the holiday)
					const auto good_friday = make_holiday_schedule(p, annual_holiday_storage{ &GoodFriday });
					const auto march_employment_situation = make_holiday_schedule(p, annual_holiday_storage{ &_EmploymentSituationAprilRelease });

					auto s0 = make_holiday_schedule(p, rules0) | (good_friday & ~march_employment_situation);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) };
					cal0.substitute(Following);

					const auto rules1 = annual_holiday_storage{
						&_Juneteenth,
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

			}


			namespace NFP
			{

				// https://www.bls.gov/bls/news-release/empsit.htm (archived news releases)
				// https://www.bls.gov/bls/2025-lapse-revised-release-dates.htm

				const auto _2012 = schedule::dates
				{
					2012y / January / 6d,
					2012y / February / 3d,
					2012y / March / 9d,
					2012y / April / 6d,
					2012y / May / 4d,
					2012y / June / 1d,
					2012y / July / 6d,
					2012y / August / 3d,
					2012y / September / 7d,
					2012y / October / 5d,
					2012y / November / 2d,
					2012y / December / 7d
				};

				const auto _2013b = schedule::dates
				{
					2013y / January / 4d,
					2013y / February / 1d,
					2013y / March / 8d,
					2013y / April / 5d,
					2013y / May / 3d,
					2013y / June / 7d,
					2013y / July / 5d,
					2013y / August / 2d,
					2013y / September / 6d
					// government shutdown
				};

				const auto _2013c = schedule::dates
				{
					2013y / January / 4d,
					2013y / February / 1d,
					2013y / March / 8d,
					2013y / April / 5d,
					2013y / May / 3d,
					2013y / June / 7d,
					2013y / July / 5d,
					2013y / August / 2d,
					2013y / September / 6d,
					2013y / October / 22d, // September 2013 (rescheduled from October 4)
					2013y / November / 8d, // October 2013 (rescheduled from November 1)
					2013y / December / 6d
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 10d,
					2014y / February / 7d,
					2014y / March / 7d,
					2014y / April / 4d,
					2014y / May / 2d,
					2014y / June / 6d,
					2014y / July / 3d,
					2014y / August / 1d,
					2014y / September / 5d,
					2014y / October / 3d,
					2014y / November / 7d,
					2014y / December / 5d
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 9d,
					2015y / February / 6d,
					2015y / March / 6d,
					2015y / April / 3d,
					2015y / May / 8d,
					2015y / June / 5d,
					2015y / July / 2d,
					2015y / August / 7d,
					2015y / September / 4d,
					2015y / October / 2d,
					2015y / November / 6d,
					2015y / December / 4d
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 8d,
					2016y / February / 5d,
					2016y / March / 4d,
					2016y / April / 1d,
					2016y / May / 6d,
					2016y / June / 3d,
					2016y / July / 8d,
					2016y / August / 5d,
					2016y / September / 2d,
					2016y / October / 7d,
					2016y / November / 4d,
					2016y / December / 2d
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 6d,
					2017y / February / 3d,
					2017y / March / 10d,
					2017y / April / 7d,
					2017y / May / 5d,
					2017y / June / 2d,
					2017y / July / 7d,
					2017y / August / 4d,
					2017y / September / 1d,
					2017y / October / 6d,
					2017y / November / 3d,
					2017y / December / 8d
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 5d,
					2018y / February / 2d,
					2018y / March / 9d,
					2018y / April / 6d,
					2018y / May / 4d,
					2018y / June / 1d,
					2018y / July / 6d,
					2018y / August / 3d,
					2018y / September / 7d,
					2018y / October / 5d,
					2018y / November / 2d,
					2018y / December / 7d
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 4d,
					2019y / February / 1d,
					2019y / March / 8d,
					2019y / April / 5d,
					2019y / May / 3d,
					2019y / June / 7d,
					2019y / July / 5d,
					2019y / August / 2d,
					2019y / September / 6d,
					2019y / October / 4d,
					2019y / November / 1d,
					2019y / December / 6d
				};

				const auto _2020 = schedule::dates
				{
					2020y / January / 10d,
					2020y / February / 7d,
					2020y / March / 6d,
					2020y / April / 3d,
					2020y / May / 8d,
					2020y / June / 5d,
					2020y / July / 2d,
					2020y / August / 7d,
					2020y / September / 4d,
					2020y / October / 2d,
					2020y / November / 6d,
					2020y / December / 4d
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 8d,
					2021y / February / 5d,
					2021y / March / 5d,
					2021y / April / 2d,
					2021y / May / 7d,
					2021y / June / 4d,
					2021y / July / 2d,
					2021y / August / 6d,
					2021y / September / 3d,
					2021y / October / 8d,
					2021y / November / 5d,
					2021y / December / 3d
				};

				const auto _2022 = schedule::dates
				{
					2022y / January / 7d,
					2022y / February / 4d,
					2022y / March / 4d,
					2022y / April / 1d,
					2022y / May / 6d,
					2022y / June / 3d,
					2022y / July / 8d,
					2022y / August / 5d,
					2022y / September / 2d,
					2022y / October / 7d,
					2022y / November / 4d,
					2022y / December / 2d
				};

				const auto _2023 = schedule::dates
				{
					2023y / January / 6d,
					2023y / February / 3d,
					2023y / March / 10d,
					2023y / April / 7d,
					2023y / May / 5d,
					2023y / June / 2d,
					2023y / July / 7d,
					2023y / August / 4d,
					2023y / September / 1d,
					2023y / October / 6d,
					2023y / November / 3d,
					2023y / December / 8d
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 5d,
					2024y / February / 2d,
					2024y / March / 8d,
					2024y / April / 5d,
					2024y / May / 3d,
					2024y / June / 7d,
					2024y / July / 5d,
					2024y / August / 2d,
					2024y / September / 6d,
					2024y / October / 4d,
					2024y / November / 1d,
					2024y / December / 6d
				};

				const auto _2025b = schedule::dates
				{
					2025y / January / 10d,
					2025y / February / 7d,
					2025y / March / 7d,
					2025y / April / 4d,
					2025y / May / 2d,
					2025y / June / 6d,
					2025y / July / 3d,
					2025y / August / 1d,
					2025y / September / 5d
					// government shutdown
				};

				const auto _2025c = schedule::dates
				{
					2025y / January / 10d,
					2025y / February / 7d,
					2025y / March / 7d,
					2025y / April / 4d,
					2025y / May / 2d,
					2025y / June / 6d,
					2025y / July / 3d,
					2025y / August / 1d,
					2025y / September / 5d,
					2025y / November / 20d // September 2025 (rescheduled from October 3)
					// October and November 2025 not yet rescheduled: BLS said other revised dates would be announced "as they become available",
					// so we keep them suspended (no archived copy of the BLS release calendar between November 14 and November 19, 2025 to say otherwise)
				};

				const auto _2025d = schedule::dates
				{
					2025y / January / 10d,
					2025y / February / 7d,
					2025y / March / 7d,
					2025y / April / 4d,
					2025y / May / 2d,
					2025y / June / 6d,
					2025y / July / 3d,
					2025y / August / 1d,
					2025y / September / 5d,
					2025y / November / 20d, // September 2025 (rescheduled from October 3)
					// October 2025 canceled (was scheduled for November 7)
					2025y / December / 16d // November 2025 (rescheduled from December 5)
				};

				const auto _2026a = schedule::dates
				{
					2026y / January / 9d,
					2026y / February / 6d,
					2026y / March / 6d,
					2026y / April / 3d,
					2026y / May / 8d,
					2026y / June / 5d,
					2026y / July / 2d,
					2026y / August / 7d,
					2026y / September / 4d,
					2026y / October / 2d,
					2026y / November / 6d,
					2026y / December / 4d
				};

				const auto _2026b = schedule::dates
				{
					2026y / January / 9d,
					// govenment shutdow
				};

				const auto _2026c = schedule::dates
				{
					2026y / January / 9d,
					2026y / February / 11d,
					2026y / March / 6d,
					2026y / April / 3d,
					2026y / May / 8d,
					2026y / June / 5d,
					2026y / July / 2d,
					2026y / August / 7d,
					2026y / September / 4d,
					2026y / October / 2d,
					2026y / November / 6d,
					2026y / December / 4d
				};

				// https://www.bls.gov/schedule/news_release/empsit.htm
				const auto _2027 = schedule::dates
				{
					2027y / January / 8d,
					2027y / February / 5d,
					2027y / March / 5d,
					2027y / April / 2d,
					2027y / May / 7d,
					2027y / June / 4d,
					2027y / July / 2d,
					2027y / August / 6d,
					2027y / September / 3d,
					2027y / October / 8d,
					2027y / November / 5d,
					2027y / December / 3d
				};


				static auto _make_known_schedule(
					const year& from,
					const year& until,
					std::initializer_list<schedule::dates> years
				) -> schedule
				{
					auto holidays = schedule::dates{};
					for (const auto& y : years)
						holidays.insert(y.cbegin(), y.cend());

					return schedule{
						days_period{ from / FirstDayOfJanuary, until / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part0() -> schedule
				{
					return _make_known_schedule(2012y, 2012y, { _2012 });
				}

				static auto _make_known_schedule_part1a() -> schedule // government shutdown
				{
					return _make_known_schedule(2013y, 2013y, { _2013b });
				}

				static auto _make_known_schedule_part1b() -> schedule
				{
					return _make_known_schedule(2013y, 2013y, { _2013c });
				}

				static auto _make_known_schedule_part2() -> schedule
				{
					return _make_known_schedule(2014y, 2024y, { _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023, _2024 });
				}

				static auto _make_known_schedule_part3a() -> schedule // government shutdown
				{
					return _make_known_schedule(2025y, 2025y, { _2025b });
				}

				static auto _make_known_schedule_part3b() -> schedule
				{
					return _make_known_schedule(2025y, 2025y, { _2025c });
				}

				static auto _make_known_schedule_part3c() -> schedule
				{
					return _make_known_schedule(2025y, 2025y, { _2025d });
				}

				static auto _make_known_schedule_part4a() -> schedule
				{
					return _make_known_schedule(2026y, 2026y, { _2026a });
				}

				static auto _make_known_schedule_part4b() -> schedule // government shutdown
				{
					return _make_known_schedule(2026y, 2026y, { _2026b });
				}

				static auto _make_known_schedule_part4c() -> schedule
				{
					return _make_known_schedule(2026y, 2026y, { _2026c });
				}

				static auto _make_known_schedule_part5() -> schedule
				{
					return _make_known_schedule(2027y, 2027y, { _2027 });
				}

				static auto _make_generated_schedule(const years_period& period) -> schedule
				{
					const auto s = make_holiday_schedule(
						period,
						_EmploymentSituationRules
					);

					auto adjusted_s = adjust(
						s.get_dates(),
						Preceding,
						make_Federal_calendar_versions().at(2021y / June / 17d) // not a good idea as we keep rebulding this calendar
					);

					return schedule{
						days_period{ period.get_from() / FirstDayOfJanuary, period.get_until() / LastDayOfDecember },
						std::move(adjusted_s)
					};
				}

			}


			namespace SOFR
			{

				const auto _2012a = schedule::dates
				{
					2012y / January / 2d, // New Year's Day 2012
					2012y / January / 16d, // Martin Luther King Day
					2012y / February / 20d, // President's Day
					// 2012 April 6 Recommended Early Close (12:00PM)
					// No Good Friday
					2012y / May / 28d, // Memorial Day
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					2012y / November / 12d, // Veterans Day
					// 2012 November 23 Recommended Early Close (2pm EST)
					2012y / November / 22d, // Thanksgiving Day
					// 2012 December 24 Recommended Early Close (2pm EST)
					2012y / December / 25d // Christmas Day
					// 2012 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2012b = schedule::dates
				{
					2012y / January / 2d, // New Year's Day 2012
					2012y / January / 16d, // Martin Luther King Day
					2012y / February / 20d, // President's Day
					// 2012 April 6 Recommended Early Close (12:00PM)
					// No Good Friday
					2012y / May / 28d, // Memorial Day
					2012y / July / 4d, // Independence Day
					2012y / September / 3d, // Labor Day
					2012y / October / 8d, // Columbus Day
					// 2012 October 29 Recommended Early Close (12:00PM)
					2012y / October / 30d, // N/A (Hurricane Sandy)
					2012y / November / 12d, // Veterans Day
					// 2012 November 23 Recommended Early Close (2pm EST)
					2012y / November / 22d, // Thanksgiving Day
					// 2012 December 24 Recommended Early Close (2pm EST)
					2012y / December / 25d // Christmas Day
					// 2012 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 21d, // Martin Luther King Day
					2013y / February / 18d, // President's Day
					// 2013 March 28 Recommended Early Close (2pm EST)
					2013y / March / 29d, // Good Friday
					// 2013 May 24 Recommended Early Close (2pm EST)
					2013y / May / 27d, // Memorial Day
					2013y / July / 4d, // Independence Day
					2013y / September / 2d, // Labor Day
					2013y / October / 14d, // Columbus Day
					2013y / November / 11d, // Veterans Day
					// 2013 November 29 Recommended Early Close (2pm EST)
					2013y / November / 28d, // Thanksgiving Day
					// 2013 December 24 Recommended Early Close (2pm EST)
					2013y / December / 25d // Christmas Day
					// 2013 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day 2014
					2014y / January / 20d, // Martin Luther King Day
					2014y / February / 17d, // President's Day
					// 2014 April 17 Recommended Early Close (2pm EST)
					2014y / April / 18d, // Good Friday
					// 2014 May 23 Recommended Early Close (2pm EST)
					2014y / May / 26d, // Memorial Day
					// 2014 July 3 Recommended Early Close (2pm EST)
					2014y / July / 4d, // Independence Day
					2014y / September / 1d, // Labor Day
					2014y / October / 13d, // Columbus Day
					2014y / November / 11d, // Veterans Day
					// 2014 NOvember 28 Recommended Early Close (2pm EST)
					2014y / November / 27d, // Thanksgiving Day
					// 2014 December 24 Recommended Early Close (2pm EST)
					2014y / December / 25d // Christmas Day
					// 2014 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day 2015
					2015y / January / 19d, // Martin Luther King Day
					2015y / February / 16d, // President’s Day
					// 2015 April 2 Recommended Early Close (2pm EST)
					2015y / April / 3d, // Good Friday
					// 2015 May 22 Recommended Early Close (2pm EST)
					2015y / May / 25d, // Memorial Day
					// 2015 July 2 Recommended Early Close (2pm EST)
					2015y / July / 3d, // Independence Day
					2015y / September / 7d, // Labor Day
					2015y / October / 12d, // Columbus Day
					2015y / November / 11d, // Veterans Day
					// 2015 November 27 Recommended Early Close (2pm EST)
					2015y / November / 26d, // Thanksgiving Day
					// 2015 December 24 Recommended Early Close (2pm EST)
					2015y / December / 25d // Christmas Day
					// 2015 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day 2016
					2016y / January / 18d, // Martin Luther King Day
					2016y / February / 15d, // President’s Day
					// 2016 March 24 Recommended Early Close (2pm EST)
					2016y / March / 25d, // Good Friday
					// 2016 May 27 Recommended Early Close (2pm EST)
					2016y / May / 30d, // Memorial Day
					// 2016 July 1 Recommended Early Close (2pm EST)
					2016y / July / 4d, // Independence Day
					2016y / September / 5d, // Labor Day
					2016y / October / 10d, // Columbus Day
					2016y / November / 11d, // Veterans Day
					// 2016 November 25 Recommended Early Close (2pm EST)
					2016y / November / 24d, // Thanksgiving Day
					// 2016 December 23 Recommended Early Close (2pm EST)
					2016y / December / 26d // Christmas Day
					// 2016 December 31 Recommended Early Close (2pm EST)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day 2017
					2017y / January / 16d, // Martin Luther King Day
					2017y / February / 20d, // President's Day
					// 2017 Aprul 13 Recommended Early Close (2pm EST)
					2017y / April / 14d, // Good Friday
					// 2017 May 26 Recommended Early Close (2pm EST)
					2017y / May / 29d, // Memorial Day
					// 2017 July 3 Recommended Early Close (2pm EST)
					2017y / July / 4d, // Independence Day
					2017y / September / 4d, // Labor Day
					2017y / October / 9d, // Columbus Day
					// 2017 November 24 Recommended Early Close (2pm EST)
					2017y / November / 23d, // Thanksgiving Day
					// 2017 December 22 Recommended Early Close (2pm EST)
					2017y / December / 25d // Christmas Day
					// 2017 December 29 Recommended Early Close (2pm EST)
				};

				// above is from "SIFMA Holiday Recommendations 1996 - 2019"

				const auto _2018a = schedule::dates
				{
					2018y / January / 1d, // New Year's Day 2017/2018
					2018y / January / 15d, // Martin Luther King Day
					2018y / February / 19d, // Presidents Day
					2018y / March / 30d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, March 29, 2018
					2018y / May / 28d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 25, 2018
					2018y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, July 3, 2018
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 12d, // Veterans Day
					2018y / November / 22d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 23, 2018
					2018y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Monday, December 24, 2018
					// Early Close (2:00 p.m. Eastern Time): Monday, December 31, 2018
				};

				const auto _2018b = schedule::dates
				{
					2018y / January / 1d, // New Year's Day 2017/2018
					2018y / January / 15d, // Martin Luther King Day
					2018y / February / 19d, // Presidents Day
					2018y / March / 30d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, March 29, 2018
					2018y / May / 28d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 25, 2018
					2018y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, July 3, 2018
					2018y / September / 3d, // Labor Day
					2018y / October / 8d, // Columbus Day
					2018y / November / 12d, // Veterans Day
					2018y / November / 22d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 23, 2018
					2018y / December / 5d, // In Honor of Former President George H.W.Bush
					2018y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Monday, December 24, 2018
					// Early Close (2:00 p.m. Eastern Time): Monday, December 31, 2018
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day 2018/2019
					2019y / January / 21d, // Martin Luther King Day
					2019y / February / 18d, // Presidents Day
					2019y / April / 19d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 18, 2019
					2019y / May / 27d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 24, 2019
					2019y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Wednesday, July 3, 2019
					2019y / September / 2d, // Labor Day
					2019y / October / 14d, // Columbus Day
					2019y / November / 11d, // Veterans Day
					2019y / November / 28d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 29, 2019
					2019y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 24, 2019
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 31, 2019
				};

				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day 2019/2020
					2020y / January / 20d, // Martin Luther King Day
					2020y / February / 17d, // Presidents Day
					2020y / April / 10d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 9, 2020
					2020y / May / 25d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 22, 2020
					2020y / July / 3d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, July 2, 2020
					2020y / September / 7d, // Labor Day
					2020y / October / 12d, // Columbus Day
					2020y / November / 11d, // Veterans Day
					2020y / November / 26d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 27, 2020
					2020y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 24, 2020
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 31, 2020
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day 2020/2021
					2021y / January / 18d, // Martin Luther King Day
					2021y / February / 15d, // Presidents Day
					2021y / April / 2d, // Good Friday
					2021y / May / 31d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 28, 2021
					2021y / July / 5d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Friday, July 2, 2021
					2021y / September / 6d, // Labor Day
					2021y / October / 11d, // Columbus Day
					2021y / November / 11d, // Veterans Day
					2021y / November / 25d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 26, 2021
					2021y / December / 24d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 23, 2021
					// Early Close Only (2:00 p.m. Eastern Time): Friday, December 31, 2021
				};

				const auto _2022a = schedule::dates
				{
					// No New Year's Day 2021/2022
					2022y / January / 17d, // Martin Luther King Day
					2022y / February / 21d, // Presidents Day
					2022y / April / 15d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 14, 2022
					2022y / May / 30d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 27, 2022
					2022y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Friday, July 1, 2022
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 11d, // Veterans Day
					2022y / November / 24d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 25, 2022
					2022y / December / 26d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Friday, December 23, 2022
					// Early Close (2:00 p.m. Eastern Time): Friday, December 30, 2022
				};

				const auto _2022b = schedule::dates
				{
					// No New Year's Day 2021/2022
					2022y / January / 17d, // Martin Luther King Day
					2022y / February / 21d, // Presidents Day
					2022y / April / 15d, // Good Friday
					// Early Close (2:00 p.m. Eastern Time): Thursday, April 14, 2022
					2022y / May / 30d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 27, 2022
					2022y / June / 20d, // Juneteenth
					2022y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Friday, July 1, 2022
					2022y / September / 5d, // Labor Day
					2022y / October / 10d, // Columbus Day
					2022y / November / 11d, // Veterans Day
					2022y / November / 24d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 25, 2022
					2022y / December / 26d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Friday, December 23, 2022
					// Early Close (2:00 p.m. Eastern Time): Friday, December 30, 2022
				};

				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day 2022/2023
					2023y / January / 16d, // Martin Luther King Day
					2023y / February / 20d, // Presidents Day
					2023y / April / 7d, // Good Friday
					2023y / May / 29d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 26, 2023
					2023y / June / 19d, // Juneteenth
					2023y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Monday, July 3, 2023
					2023y / September / 4d, // Labor Day
					2023y / October / 9d, // Columbus Day
					// No Veterans Day
					2023y / November / 23d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 24, 2023
					2023y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Friday, December 22, 2023
					// Early Close (2:00 p.m. Eastern Time): Friday, December 29, 2023
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year’s Day 2023/2024
					2024y / January / 15d, // Martin Luther King Day
					2024y / February / 19d, // Presidents Day
					2024y / March / 29d, // Good Friday
					// Early Close (2:00 p.m.Eastern Time): Thursday, March 28, 2024
					2024y / May / 27d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 24, 2024
					2024y / June / 19d, // Juneteenth
					2024y / July / 4d, // U.S. Independence Day
					// Early Close (2:00 p.m. Eastern Time): Wednesday, July 3, 2024
					2024y / September / 2d, // Labor Day
					2024y / October / 14d, // Columbus Day
					2024y / November / 11d, // Veterans Day
					2024y / November / 28d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 29, 2024
					2024y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 24, 2024
					// Early Close (2:00 p.m. Eastern Time): Tuesday, December 31, 2024
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year’s Day 2024/2025
					2025y / January / 20d, // Martin Luther King Day
					2025y / February / 17d, // Presidents Day
					2025y / April / 18d, // Good Friday
					// Early Close (2:00 p.m.Eastern Time): Thursday, April 17, 2025
					2025y / May / 26d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 23, 2025
					2025y / June / 19d, // Juneteenth
					2025y / July / 4d, // U.S. Independence Day (observed)
					// Early Close (2:00 p.m. Eastern Time): Thursday, July 3, 2025
					2025y / September / 1d, // Labor Day
					2025y / October / 13d, // Columbus Day
					2025y / November / 11d, // Veterans Day
					2025y / November / 27d, // Thanksgiving Day
					// Early Close (2:00 p.m. Eastern Time): Friday, November 28, 2025
					2025y / December / 25d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Wednesday, December 24, 2025
					// Early Close (2:00 p.m. Eastern Time): Wednesday, December 31, 2025
				};

				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year’s Day 2025/2026
					2026y / January / 19d, // Martin Luther King Day
					2026y / February / 16d, // Presidents Day
					2026y / April / 3d, // Good Friday
					2026y / May / 25d, // Memorial Day
					// Early Close (2:00 p.m. Eastern Time): Friday, May 22, 2026
					2026y / June / 19d, // Juneteenth
					2026y / July / 3d, // U.S. Independence Day (observed)
					// Early Close (2:00 p.m.Eastern Time): Thursday, July 2, 2026
					2026y / September / 7d, // Labor Day
					2026y / October / 12d, // Columbus Day
					2026y / November / 11d, // Veterans Day
					2026y / November / 26d, // Thanksgiving Day
					// Early Close (2:00 p.m.Eastern Time): Friday, November 27, 2026
					2026y / December / 25d // Christmas Day
					// Early Close (2:00 p.m.Eastern Time): Thursday, December 24, 2026
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 31, 2026
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year’s Day 2026/2027
					2027y / January / 18d, // Martin Luther King Day
					2027y / February / 15d, // Presidents Day
					2027y / March / 26d, // Good Friday
					// Early Close (2:00 p.m.Eastern Time): Thursday, March 25, 2027
					2027y / May / 31d, // Memorial Day
					// Early Close (2:00 p.m.Eastern Time): Friday, May 28, 2027
					2027y / June / 18d, // Juneteenth
					2027y / July / 5d, // U.S. Independence Day (observed)
					// Early Close (2:00 p.m. Eastern Time): Friday, July 2, 2027
					2027y / September / 6d, // Labor Day
					2027y / October / 11d, // Columbus Day
					2027y / November / 11d, // Veterans Day
					2027y / November / 25d, // Thanksgiving Day
					// Early Close (2:00 p.m.Eastern Time): Friday, November 26, 2027
					2027y / December / 24d // Christmas Day
					// Early Close (2:00 p.m. Eastern Time): Thursday, December 23, 2027
					// Early Close (2:00 p.m. Eastern Time): Friday, December 31, 2028
				};

				const auto _2028 = schedule::dates
				{
					// temporary workaround for 2028y / January / 1d being a Sunday, and thus needing Nearest adjustment which currently would not work accross the start of the generated section
					// No New Year’s Day
					2028y / January / 17d, // Birthday of Martin Luther King, Jr.
					2028y / February / 21d, // Washington’s Birthday
					2028y / April / 14d, // Good Friday
					2028y / May / 29d, // Memorial Day
					2028y / June / 19d, // Juneteenth National Independence Day
					2028y / July / 4d, // Independence Day
					2028y / September / 4d, // Labor Day
					2028y / October / 9d, // Columbus Day
					// No Veterans Day
					2028y / November / 23d, // Thanksgiving Day
					2028y / December / 25d, // Christmas Day
				};


				// these at the moment are just a copy of SIFMA dates (with some Good Friday differences as SOFR history shows)
				// can we use a common source somehow to prevent copy/paste?
				static auto _make_known_schedule_part0a() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2012a.cbegin(), _2012a.cend());

					return schedule{
						days_period{ 2012y / FirstDayOfJanuary, 2012y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part0b() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2012b.cbegin(), _2012b.cend());

					return schedule{
						days_period{ 2012y / FirstDayOfJanuary, 2012y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1a() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015.cbegin(), _2015.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018a.cbegin(), _2018a.cend());

					return schedule{
						days_period{ 2013y / FirstDayOfJanuary, 2018y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part1b() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2013.cbegin(), _2013.cend());
					holidays.insert(_2014.cbegin(), _2014.cend());
					holidays.insert(_2015.cbegin(), _2015.cend());
					holidays.insert(_2016.cbegin(), _2016.cend());
					holidays.insert(_2017.cbegin(), _2017.cend());
					holidays.insert(_2018b.cbegin(), _2018b.cend());

					return schedule{
						days_period{ 2013y / FirstDayOfJanuary, 2018y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part2a() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022a.cbegin(), _2022a.cend());

					return schedule{
						days_period{ 2019y / FirstDayOfJanuary, 2022y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part2b() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2019.cbegin(), _2019.cend());
					holidays.insert(_2020.cbegin(), _2020.cend());
					holidays.insert(_2021.cbegin(), _2021.cend());
					holidays.insert(_2022b.cbegin(), _2022b.cend());

					return schedule{
						days_period{ 2019y / FirstDayOfJanuary, 2022y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_part3() -> schedule
				{
					auto holidays = schedule::dates{};
					holidays.insert(_2023.cbegin(), _2023.cend());
					holidays.insert(_2024.cbegin(), _2024.cend());
					holidays.insert(_2025.cbegin(), _2025.cend());
					holidays.insert(_2026.cbegin(), _2026.cend());
					holidays.insert(_2027.cbegin(), _2027.cend());
					holidays.insert(_2028.cbegin(), _2028.cend());

					return schedule{
						days_period{ 2023y / January / 1d, 2028y / LastDayOfDecember },
						std::move(holidays)
					};
				}


				// is there a way to forecast when full days are demoted to half days?
				static auto _make_generated_schedule_part0() -> schedule
				{
					const auto p = util::years_period{ 2013y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&GoodFriday,
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					auto s0 = make_holiday_schedule(p, rules0);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) }; // list of US holidays is as such as we can get away with this
					cal0.substitute(Following);

					// here we do not follow K.8 calendar (sometimes we'll have a K.8 business day, but not a business day in SIFMA)
					const auto rules1 = annual_holiday_storage{
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part1() -> schedule
				{
					const auto p = util::years_period{ 2019y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&GoodFriday,
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					auto s0 = make_holiday_schedule(p, rules0);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) };
					cal0.substitute(Following);

					const auto rules1 = annual_holiday_storage{
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part2() -> schedule
				{
					const auto p = util::years_period{ 2023y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&GoodFriday,
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					auto s0 = make_holiday_schedule(p, rules0);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) };
					cal0.substitute(Following);

					const auto rules1 = annual_holiday_storage{
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_part3() -> schedule
				{
//					const auto p = util::years_period{ 2028y, Epoch.get_until().year() };
					const auto p = util::years_period{ 2029y, Epoch.get_until().year() };

					const auto rules0 = annual_holiday_storage{
						&NewYearsDay,
						&_MartinLutherKing, // Martin Luther King Day
						&_Washington, // Presidents Day
						&GoodFriday,
						&_MemorialDay,
						&_LaborDay,
						&_ColumbusDay,
						&_VeteransDay,
						&_ThanksgivingDay
					};

					auto s0 = make_holiday_schedule(p, rules0);

					auto cal0 = calendar{ SundayWeekend, std::move(s0) };
					cal0.substitute(Following);

					const auto rules1 = annual_holiday_storage{
						&_Juneteenth,
						&_IndependenceDay, // U.S. Independence Day
						&ChristmasDay
					};

					auto s1 = make_holiday_schedule(p, rules1);

					auto cal1 = calendar{ SaturdaySundayWeekend, std::move(s1) };
					cal1.substitute(Nearest);

					const auto cal = cal0 | cal1;

					return cal.get_schedule();
				}

			}



			// only the holidays specified in law (5 U.S.C. 6103) are included, not the one off closures of executive departments and agencies by executive order
			// (e.g. December 24 and 26, 2025: https://www.federalregister.gov/d/2025-23847 (Executive Order 14371 of December 18, 2025),
			// or December 24, 2026: https://www.whitehouse.gov/presidential-actions/2026/12/providing-for-the-closing-of-executive-departments-and-agencies-of-the-federal-government-on-december-24-2026 (of December 11, 2026)),
			// as they are not federal holidays: the Federal Reserve Banks stay open on such days
			// (https://www.kansascityfed.org/newsroom/2025-news-releases/federal-reserve-banks-operating-as-scheduled-during-december-holidays/)
			// and the Employment Situation release dates are adjusted only for designated federal holidays (see NFP)
			// if needed, such closures could be a separate calendar (with this one as a base) - no need for it has been established yet
			auto make_Federal_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_known_schedule_part0() +
					Federal::_make_generated_schedule_part0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_known_schedule_part0() +
					Federal::_make_known_schedule_part1() +
					Federal::_make_generated_schedule_part1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 17d, std::move(cal1) }, // President Joe Biden signed the bill (Pub. L. 117–17) on June 17, 2021, making Juneteenth the eleventh American federal holiday
				};
			}


			auto make_Washington_DC_Federal_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Washington_DC_Federal::_make_known_schedule_part0() +
					Washington_DC_Federal::_make_generated_schedule_part0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Washington_DC_Federal::_make_known_schedule_part0() +
					Washington_DC_Federal::_make_known_schedule_part1() +
					Washington_DC_Federal::_make_generated_schedule_part1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 17d, std::move(cal1) }, // President Joe Biden signed the bill (Pub. L. 117–17) on June 17, 2021, making Juneteenth the eleventh American federal holiday
				};
			}


			auto make_FRBNY_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					FRBNY::_make_known_schedule_part0() +
					FRBNY::_make_generated_schedule_part0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					FRBNY::_make_known_schedule_part0() +
					FRBNY::_make_known_schedule_part1() +
					FRBNY::_make_generated_schedule_part1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 17d, std::move(cal1) }, // President Joe Biden signed the bill (Pub. L. 117–17) on June 17, 2021, making Juneteenth the eleventh American federal holiday
					// the Federal Reserve Banks were open on Friday, June 18, 2021 (Juneteenth fell on a Saturday), so the first Juneteenth closure is Monday, June 20, 2022
				};
			}


			auto make_New_York_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					New_York::_make_known_schedule_part0() +
					New_York::_make_generated_schedule(util::years_period{ 2021y, Epoch.get_until().year() }, false)
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					New_York::_make_known_schedule_part0() +
					New_York::_make_known_schedule_part1() +
					New_York::_make_generated_schedule(util::years_period{ 2031y, Epoch.get_until().year() }, true)
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2020y / October / 14d, std::move(cal1) }, // Juneteenth became a public holiday (chapter 249 of the laws of 2020, in effect immediately)
				};
			}


			// Do we capture the below:
			// For any holidays falling on a Saturday, Federal Reserve banks and branches will be open the preceding Friday. The Board of Governors, however, will be closed.
			// open questions about America/SIFMA (as of 21 December 2026), for future maintainers:
			// - the generated parts follow SIFMA's description of its recommendations ("around federal holidays", Good Friday a full close unless the
			//   Employment Situation is released on it - https://www.sifma.org/news/blog/closing-time, 23 May 2013), but the handling of holidays on a weekend
			//   (a Saturday holiday moved to Friday, apart from New Year's Day and Veterans Day, which are not moved; a Sunday holiday moved to Monday)
			//   is only SIFMA's practice, not documented (it matches every published year 2012-2028)
			// - SIFMA's policy documents linked from https://www.sifma.org/resources/guides-playbooks/holiday-schedule ("Overview of Market Close Recommendation Process",
			//   "Policy on Juneteenth National Holiday", "Policy on Unscheduled Changes in Trading Hours", "Unscheduled Close Market Matrix") were not read
			// - the known parts have years which were not yet published at the date of their version (e.g. 2028 in the version from July 14, 2021):
			//   this is fine while they are the same as the generated part gives (see static_data.h), but a first recommendation which differed from the rules
			//   would need its own versions, as for Good Friday 2015 (see _2015a and _2015b)
			// - the first recommendations for the other Good Fridays with an Employment Situation release (April 2, 2021, April 7, 2023, April 3, 2026)
			//   were not checked: only the final ones are known ("confirmed its previous recommendations"), so any of them might have been a full close at first, as in 2015
			// - SIFMA's December releases (e.g. December 2013 and December 2014) refer to the website for the dates, and the website (on the Wayback Machine)
			//   is used as their record, which might differ from what was announced (see static_data.h)
			auto make_SIFMA_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0a() +
					SIFMA::_make_generated_schedule_part0()
				};

				auto cal1a = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1a() +
					SIFMA::_make_generated_schedule_part1()
				};

				auto cal1b = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1b() +
					SIFMA::_make_generated_schedule_part1()
				};

				auto cal1c = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1a() +
					SIFMA::_make_generated_schedule_part1()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1c() +
					SIFMA::_make_known_schedule_part2a() +
					SIFMA::_make_generated_schedule_part2()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1c() +
					SIFMA::_make_known_schedule_part2b() +
					SIFMA::_make_known_schedule_part3() +
					SIFMA::_make_generated_schedule_part3()
				};

				// should we consider Hurricane Sandy, Honor of Former President George H.W.Bush, etc as a separate (unscheduled?) calendar?
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },

					{ 2012y / October / 29d, std::move(cal1a) },
					// https://www.isda.org/a/uViDE/hurricane-sandy-guidance-oct-29-2012.pdf

					{ 2014y / January / 2d, std::move(cal1b) },
					// SIFMA's first 2015 recommendations: a full close on Good Friday, April 3, 2015 (see _2015a), although the rules (and the final recommendation) give a business day
					// (from the Wayback Machine capture of January 2, 2014, the first one found with the 2015 recommendations;
					// to be checked: the date of SIFMA's December 2013 release with the 2014 and 2015 recommendations, which would be the date of this version;
					// this version and the next rest on the holiday page as the record of SIFMA's December 2013 and December 2014 releases (which refer to the website for the dates):
					// the full close was on the page for almost a year, changed with the next December recommendations and is in SIFMA's own 1996-2019 compilation,
					// so it looks like a recommendation corrected later, not an error on the page - if the releases show otherwise, this version should be removed, see static_data.h)

					{ 2014y / December / 23d, std::move(cal1c) },
					// Good Friday, April 3, 2015 changed from a full close to a noon early close (see _2015b), as the rules give

					{ 2018y / December / 1d, std::move(cal2) },
					// * Press Releases
					// SIFMA Recommends Full Market Close Wednesday December 5 In Honor of Former President George H.W.Bush
					// Published on : December 1, 2018

					{ 2021y / July / 14d, std::move(cal3) },
					// https://www.sifma.org/news/press-releases/sifma-revises-2022-fixed-income-market-close-recommendations-in-the-u-s-to-include-full-close-for-juneteenth-national-independence-day
					// * Press Releases
					// SIFMA Revises 2022 Fixed Income Market Close Recommendations in the U.S. to Include Full Close for Juneteenth National Independence Day
					// Published on : July 14, 2021
				};

				// https://www.sifma.org/news/press-releases/sifma-recommends-early-market-close-on-january-9-2025-for-the-national-day-of-mourning-in-honor-of-former-president-carter
				// * Press Releases
				// SIFMA Recommends Early Market Close on January 9, 2025, for the National Day of Mourning in Honor of Former President Carter
				// Published on : December 30, 2024
			}


			auto make_NFP_calendar_versions() -> _calendar_versions // use it for SIFMA forecasting?
			{
				// history starts at the beginning of Epoch (2012), it could be extended further back later on:
				// actual release dates are available from 1994 (https://www.bls.gov/bls/news-release/empsit.htm)
				// and earlier from 1957 (https://www.bls.gov/bls/histreleasedates.pdf), but the exceptions would need research first:
				// December 1995 (government shutdown, released January 19, 1996 instead of January 5, 1996)
				// and October 1998 (released early on Thursday, November 5, 1998 instead of Friday, November 6, 1998, as some estimates were published on the Internet prematurely)

				// each version has the known parts as they were known at its date (and the generated part after that),
				// a suspension has no future dates (and no generated part), a resumption brings back what was already published

				// we do not know when each annual schedule was first published (probably in the autumn of the year before),
				// but as long as it is the same as the generated one this does not need a separate version

				// known part: the 2012 schedule ("The Employment Situation for December is scheduled to be released on Friday, January 6, 2012",
				// https://www.bls.gov/news.release/archives/empsit_12022011.htm)
				// the 2013 schedule was known at the latest on December 7, 2012 ("... Friday, January 4, 2013", https://www.bls.gov/news.release/archives/empsit_12072012.htm),
				// but it is the same as the generated one, so it does not need a separate version
				const auto NFP_dates0 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_generated_schedule(years_period{ 2013y, Epoch.get_until().year() });

				auto cal0 = calendar{ NoWeekend, ~NFP_dates0 };

				// when publication is suspended we do not add the generated part (we do not know when, or if, the normal schedule will resume),
				// so such a version ends at the end of the year of the suspension and any request beyond that throws std::out_of_range
				// (to be decided later: should such a version extend to the end of Epoch with no release dates, i.e. "no releases until further notice",
				// rather than throwing; applies to all suspended versions)

				const auto NFP_dates1 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1a(); // we are saying that publication of NFP was stopped indefinitely

				auto cal1 = calendar{ NoWeekend, ~NFP_dates1 };

				// the government reopened on October 17, 2013: releases based on data collected after that are back to normal (December 6, 2013),
				// we have not found when the 2014 schedule was first published (it was not on the BLS calendar in February 2013, and it was known by December 6, 2013),
				// so 2014 onwards is generated here
				const auto NFP_dates2 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1b() +
					NFP::_make_generated_schedule(years_period{ 2014y, Epoch.get_until().year() });

				auto cal2 = calendar{ NoWeekend, ~NFP_dates2 };

				const auto NFP_dates3 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1b() +
					NFP::_make_known_schedule_part2() +
					NFP::_make_known_schedule_part3a(); // we are saying that publication of NFP was stopped indefinitely

				auto cal3 = calendar{ NoWeekend, ~NFP_dates3 };

				// the government reopened on November 12, 2025: releases based on data collected after that are back to normal,
				// while the October and November 2025 releases (data collection overlapped the lapse) were still to be decided by BLS
				// the 2026 schedule was already published: https://blsmon1.bls.gov/schedule/2026/home.htm (a BLS copy of the calendar, "Last Modified Date: September 29, 2025",
				// which has the Employment Situation on January 9, February 6, March 6, April 3, ..., December 4, 2026)
				// controversial: on January 22, 2026 California EDD said "The U.S. Department of Labor's Bureau of Labor Statistics (BLS) has not yet released its labor market data schedule for 2026."
				// (https://edd.ca.gov/en/about_edd/news_releases_and_announcements/californias-december-2025-labor-market-data-release-on-schedule-for-january-23/),
				// we think this is about the state data schedule, as the BLS calendar above already had the national 2026 dates
				const auto NFP_dates4 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1b() +
					NFP::_make_known_schedule_part2() +
					NFP::_make_known_schedule_part3b() +
					NFP::_make_known_schedule_part4a() +
					NFP::_make_generated_schedule(years_period{ 2027y, Epoch.get_until().year() });

				auto cal4 = calendar{ NoWeekend, ~NFP_dates4 };

				const auto NFP_dates5 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1b() +
					NFP::_make_known_schedule_part2() +
					NFP::_make_known_schedule_part3c() +
					NFP::_make_known_schedule_part4a() +
					NFP::_make_generated_schedule(years_period{ 2027y, Epoch.get_until().year() });

				auto cal5 = calendar{ NoWeekend, ~NFP_dates5 };

				const auto NFP_dates6 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1b() +
					NFP::_make_known_schedule_part2() +
					NFP::_make_known_schedule_part3c() +
					NFP::_make_known_schedule_part4b(); // we are saying that publication of NFP was stopped indefinitely

				auto cal6 = calendar{ NoWeekend, ~NFP_dates6 };

				// to be checked: was the 2027 schedule already published on February 4, 2026? (if not, 2027 should be generated in this version,
				// with a separate version when it was published, although the dates are the same)
				const auto NFP_dates7 =
					NFP::_make_known_schedule_part0() +
					NFP::_make_known_schedule_part1b() +
					NFP::_make_known_schedule_part2() +
					NFP::_make_known_schedule_part3c() +
					NFP::_make_known_schedule_part4c() +
					NFP::_make_known_schedule_part5() +
					NFP::_make_generated_schedule(years_period{ 2028y, Epoch.get_until().year() });

				auto cal7 = calendar{ NoWeekend, ~NFP_dates7 };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },

					{ 2013y / October / 3d, std::move(cal1) },
					// https://www.dol.gov/newsroom/releases/opa/opa20132030 (October 3, 2013)
					// "Due to the lapse in funding, the Employment Situation release ... will not be issued as scheduled on Friday, October 4, 2013.
					// An alternative release date has not been scheduled."
					// (the lapse in appropriations started on October 1, 2013, but on October 2, 2013 it was still reported that the report may be released
					// if authorized: https://www.pewresearch.org/short-reads/2013/10/02/federal-government-shutdown-the-data-casualties/)

					{ 2013y / October / 17d, std::move(cal2) },
					// https://www.dol.gov/newsroom/releases/opa/opa20132044 (October 17, 2013)
					// "The Employment Situation report for September 2013 will be released at 8:30 a.m. on Oct. 22. It had originally been scheduled for release on Oct. 4.
					// The Employment Situation report for the month of October will be issued on Nov. 8. It had been scheduled for Nov. 1."

					{ 2025y / October / 1d, std::move(cal3) },
					// https://www.npr.org/2025/10/01/nx-s1-5558020/government-shutdown-economic-data-jobs-inflation (October 1, 2025, 7:00 AM ET)
					// "A key report on the job market will not be published on Friday, as scheduled, as a result of the government shutdown.
					// The agency says that during the shutdown, it will not collect, process or share economic data."
					// (the lapse in appropriations started on October 1, 2025, and the DOL contingency plan of September 26, 2025 said
					// "Economic data that are scheduled to be released during the lapse will not be released.")

					{ 2025y / November / 14d, std::move(cal4) },
					// https://www.bls.gov/bls/2025-lapse-revised-release-dates.htm (the page is not dated, the change was reported on November 14, 2025,
					// e.g. https://news.bgov.com/capital-markets/bls-says-september-us-jobs-report-will-be-released-nov-20-1)
					// Employment Situation September 2025, previously scheduled Friday, October 3, 2025, revised Thursday, November 20, 2025

					{ 2025y / November / 19d, std::move(cal5) },
					// https://www.bls.gov/bls/2025-lapse-revised-release-dates.htm (the page is not dated, the change was reported on November 19, 2025,
					// e.g. https://www.cnbc.com/2025/11/19/bls-october-jobs-data.html)
					// "BLS will not publish an October 2025 Employment Situation news release." (previously scheduled Friday, November 7, 2025)
					// Employment Situation November 2025, previously scheduled Friday, December 5, 2025, revised Tuesday, December 16, 2025

					{ 2026y / February / 2d, std::move(cal6) },
					// "The Employment Situation release for January 2026 will not be released as scheduled on Friday, February 6, 2026.
					// The release will be rescheduled upon the resumption of government funding."

					{ 2026y / February / 4d, std::move(cal7) },
					// https://www.bls.gov/bls/2025-lapse-revised-release-dates.htm
				};
			};


			// The same as SIFMA calendar, but with some differences on Good Fridays

			// SOFR actually started in April 2018, so we might want consider removing holidays prior to that date, but we also have (so maybe the SOFR calendar should cover that also):
			// 1. Indicative "Pre-SOFR" Data(Modeled History)
			// Start Date : August 25, 2014
			// End Date : April 1, 2018 (right before the official live launch)
			// Details : Prior to launching SOFR live in April 2018, the New York Fed released this historical time series using the exact same underlying transaction data and methodology to show how SOFR would have behaved.
			// Due to data availability limits in transaction - level repo matching, they could only model it back to late August 2014.
			// 2. Historical Proxy Data(Extended History)
			// Start Date : February 1998
			// Details : Because a 3.5 - year history(2014–2018) wasn't enough for risk managers to stress-test their models or calculate backward-looking fallback spreads over long horizons, the Fed separately released a much longer historical proxy series.
			// This data goes back to February 1998 and is based on a morning survey of primary dealers' overnight Treasury general collateral repo borrowing activity conducted by the Fed's Open Market Trading Desk. 
			auto make_SOFR_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					SOFR::_make_known_schedule_part0a() +
					SOFR::_make_generated_schedule_part0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					SOFR::_make_known_schedule_part0b() +
					SOFR::_make_known_schedule_part1a() +
					SOFR::_make_generated_schedule_part1()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					SOFR::_make_known_schedule_part0b() +
					SOFR::_make_known_schedule_part1b() +
					SOFR::_make_known_schedule_part2a() +
					SOFR::_make_generated_schedule_part2()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					SOFR::_make_known_schedule_part0b() +
					SOFR::_make_known_schedule_part1b() +
					SOFR::_make_known_schedule_part2b() +
					SOFR::_make_known_schedule_part3() +
					SOFR::_make_generated_schedule_part3()
				};

				// should we consider Hurricane Sandy, Honor of Former President George H.W.Bush, etc as a separate (unscheduled?) calendar?
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },

					{ 2012y / October / 29d, std::move(cal1) },
					// https://www.isda.org/a/uViDE/hurricane-sandy-guidance-oct-29-2012.pdf

					{ 2018y / December / 1d, std::move(cal2) },
					// * Press Releases
					// SIFMA Recommends Full Market Close Wednesday December 5 In Honor of Former President George H.W.Bush
					// Published on : December 1, 2018

					// add Operating Policy
					// Statement Regarding the Publication of Reference Rates on Friday, April 2, 2021
					// Published on : March 3, 2021

					{ 2021y / July / 14d, std::move(cal3) },
					// https://www.sifma.org/news/press-releases/sifma-revises-2022-fixed-income-market-close-recommendations-in-the-u-s-to-include-full-close-for-juneteenth-national-independence-day
					// * Press Releases
					// SIFMA Revises 2022 Fixed Income Market Close Recommendations in the U.S. to Include Full Close for Juneteenth National Independence Day
					// Published on : July 14, 2021
				};

				// https://www.sifma.org/news/press-releases/sifma-recommends-early-market-close-on-january-9-2025-for-the-national-day-of-mourning-in-honor-of-former-president-carter
				// * Press Releases
				// SIFMA Recommends Early Market Close on January 9, 2025, for the National Day of Mourning in Honor of Former President Carter
				// Published on : December 30, 2024
			}

		}

	}

}
