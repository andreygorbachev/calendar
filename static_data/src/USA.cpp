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


			// to be added in fin-calendar: Federal Reserve Bank of New York business days ("New York Fed Business Day" in the 2021 ISDA Definitions)
			// it is needed because:
			// - EFFR and OBFR are published on these days: "publication of the Effective Federal Funds Rate (EFFR) and Overnight Bank Funding Rate (OBFR)
			//   follows the Federal Reserve Bank of New York's Holiday Schedule" (https://www.newyorkfed.org/markets/opolicy/operating_policy_250328a, retrieved 19 December 2026)
			// - it is not this calendar: the holidays are the same, but "For holidays falling on Saturday, Federal Reserve Banks and Branches will be open the preceding Friday;
			//   however, the Board of Governors will be closed. For holidays falling on Sunday, all Federal Reserve offices will be closed the following Monday."
			//   (https://www.federalreserve.gov/aboutthefed/k8.htm, retrieved 19 December 2026), so it differs from this calendar on the Friday before a Saturday holiday
			//   (e.g. 2010y / December / 31d, 2015y / July / 3d, 2020y / July / 3d, 2021y / December / 24d, 2026y / July / 3d)
			// - it is not the New York (State) civil calendar either (America/New_York, to be added from General Construction Law section 24):
			//   banks may close on Lincoln's Birthday and Election Day (https://www.dfs.ny.gov/industry-guidance/bank-holidays-2026, retrieved 19 December 2026),
			//   but "Lincoln's Birthday and Election Day are not holidays on which the New York State Department of Financial Services or the Federal Reserve Bank of New York are closed"
			// - "New York City Business Day" in the 2021 ISDA Definitions ("New York City Banking Day" in the 2006 Definitions; commercial banks open for general business),
			//   used for SOFR swap payments (https://www.isda.org/a/xjPgE/Market-Practice-Note-Effective-Date-for-SOFR-transactions-040822.pdf),
			//   is defined differently, but so far has been the same as the New York Fed calendar, so it could be implemented from it (possibly under a different name);
			//   ISDA guidance on unscheduled days kept them together: October 29 and 30, 2012 (Hurricane Sandy, https://www.isda.org/a/uViDE/hurricane-sandy-guidance-oct-29-2012.pdf),
			//   December 5, 2018 (https://www.isda.org/a/rRFEE/George-H-W-Bush-national-day-of-mourning-on-December-5-2018-ISDA-guidance2.pdf),
			//   January 9, 2025 (https://isda.org/a/iwHgE/ISDA-President-Carter-Day-of-Mourning-Rates-Guidance.pdf)
			// sources for its history: the New York Fed's yearly holiday circulars (e.g. https://www.newyorkfed.org/banking/circulars/11465.html for 2003),
			// its holiday schedule page (https://www.newyorkfed.org/aboutthefed/holiday_schedule) and K.8; gaps can be filled from EFFR publication dates (EFFR is published from July 3, 2000)
			// to be added later as well: NYSE Business Day (NYSE closes on the Friday before a Saturday holiday, e.g. 2026y / July / 3d, and on Good Friday)
			// FpML business center codes (https://www.fpml.org/coding-scheme/business-center, retrieved 19 December 2026): NYFD - New York Fed Business Day (this future calendar),
			// USNY - New York (New York City Business Day, e.g. SOFR swap payments), USGS - U.S. Government Securities Business Day (America/SIFMA, America/SOFR is its SOFR publication variant),
			// NYSE - New York Stock Exchange Business Day; FpML also has codes which are not cities, e.g. EUTA (TARGET, Europe/T2) and BRBD (Brazil Business Day, America/ANBIMA)
			// to be decided for fin-calendar: a naming convention for financial calendars (tz-like names such as America/SIFMA, FpML codes such as NYFD, or both, e.g. an FpML alias for each calendar)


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


			// Do we capture the below:
			// For any holidays falling on a Saturday, Federal Reserve banks and branches will be open the preceding Friday. The Board of Governors, however, will be closed.
			auto make_SIFMA_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0a() +
					SIFMA::_make_generated_schedule_part0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1a() +
					SIFMA::_make_generated_schedule_part1()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1b() +
					SIFMA::_make_known_schedule_part2a() +
					SIFMA::_make_generated_schedule_part2()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					SIFMA::_make_known_schedule_part0b() +
					SIFMA::_make_known_schedule_part1b() +
					SIFMA::_make_known_schedule_part2b() +
					SIFMA::_make_known_schedule_part3() +
					SIFMA::_make_generated_schedule_part3()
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
