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

#include <weekend.h>
#include <schedule.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <business_day_adjusters.h>
#include <calendar.h>
#include <period.h>

#include <chrono>
#include <iostream>
#include <ios>
#include <utility>

using namespace gregorian;
using namespace gregorian::util;

using namespace std;
using namespace std::chrono;



// the federal holidays of the USA are set by law (5 U.S.C. 6103), so they can be made from rules

const auto _MartinLutherKing = weekday_indexed_holiday{ January / Monday[3] }; // Birthday of Martin Luther King, Jr.
const auto _Washington = weekday_indexed_holiday{ February / Monday[3] }; // Washington's Birthday
const auto _MemorialDay = weekday_last_holiday{ May / Monday[last] };
const auto _Juneteenth = named_holiday{ June / 19d }; // Juneteenth National Independence Day (from 2021)
const auto _IndependenceDay = named_holiday{ July / 4d };
const auto _LaborDay = weekday_indexed_holiday{ September / Monday[1] };
const auto _ColumbusDay = weekday_indexed_holiday{ October / Monday[2] };
const auto _VeteransDay = named_holiday{ November / 11d };
const auto _ThanksgivingDay = weekday_indexed_holiday{ November / Thursday[4] };

static auto make_federal_calendar(const years_period& period) -> calendar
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

	auto result = calendar{
		SaturdaySundayWeekend,
		make_holiday_schedule(period, rules)
	};

	// a holiday on a Saturday moves to the Friday before, and a holiday on a Sunday moves to the Monday after
	// (so the New Year's Day of 2022, a Saturday, is on December 31, 2021)
	result.substitute(Nearest);

	return result;
}


static auto make_published_schedule() -> schedule
{
	// from https://www.opm.gov/policy-data-oversight/pay-leave/federal-holidays/ (Download iCalendar (.ICS) file, retrieved on December 26, 2026)
	// by the U.S. Office of Personnel Management (OPM): the days on which the holidays from 2021 to 2030 are observed
	//
	// Inauguration Day (January 20, 2021 and January 20, 2025) is left out, as it is a holiday only for the federal employees in the Washington, DC, area
	// (the one in 2025 is also the Birthday of Martin Luther King, Jr.)
	auto holidays = schedule::dates{
		2021y / January / 1d, // New Year's Day
		2021y / January / 18d, // Birthday of Martin Luther King, Jr.
		2021y / February / 15d, // Washington's Birthday
		2021y / May / 31d, // Memorial Day
		2021y / June / 18d, // Juneteenth National Independence Day
		2021y / July / 5d, // Independence Day
		2021y / September / 6d, // Labor Day
		2021y / October / 11d, // Columbus Day
		2021y / November / 11d, // Veterans Day
		2021y / November / 25d, // Thanksgiving Day
		2021y / December / 24d, // Christmas Day
		2021y / December / 31d, // New Year's Day

		2022y / January / 17d, // Birthday of Martin Luther King, Jr.
		2022y / February / 21d, // Washington's Birthday
		2022y / May / 30d, // Memorial Day
		2022y / June / 20d, // Juneteenth National Independence Day
		2022y / July / 4d, // Independence Day
		2022y / September / 5d, // Labor Day
		2022y / October / 10d, // Columbus Day
		2022y / November / 11d, // Veterans Day
		2022y / November / 24d, // Thanksgiving Day
		2022y / December / 26d, // Christmas Day

		2023y / January / 2d, // New Year's Day
		2023y / January / 16d, // Birthday of Martin Luther King, Jr.
		2023y / February / 20d, // Washington's Birthday
		2023y / May / 29d, // Memorial Day
		2023y / June / 19d, // Juneteenth National Independence Day
		2023y / July / 4d, // Independence Day
		2023y / September / 4d, // Labor Day
		2023y / October / 9d, // Columbus Day
		2023y / November / 10d, // Veterans Day
		2023y / November / 23d, // Thanksgiving Day
		2023y / December / 25d, // Christmas Day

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
		2024y / December / 25d, // Christmas Day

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
		2025y / December / 25d, // Christmas Day

		2026y / January / 1d, // New Year's Day
		2026y / January / 19d, // Birthday of Martin Luther King, Jr.
		2026y / February / 16d, // Washington's Birthday
		2026y / May / 25d, // Memorial Day
		2026y / June / 19d, // Juneteenth National Independence Day
		2026y / July / 3d, // Independence Day
		2026y / September / 7d, // Labor Day
		2026y / October / 12d, // Columbus Day
		2026y / November / 11d, // Veterans Day
		2026y / November / 26d, // Thanksgiving Day
		2026y / December / 25d, // Christmas Day

		2027y / January / 1d, // New Year's Day
		2027y / January / 18d, // Birthday of Martin Luther King, Jr.
		2027y / February / 15d, // Washington's Birthday
		2027y / May / 31d, // Memorial Day
		2027y / June / 18d, // Juneteenth National Independence Day
		2027y / July / 5d, // Independence Day
		2027y / September / 6d, // Labor Day
		2027y / October / 11d, // Columbus Day
		2027y / November / 11d, // Veterans Day
		2027y / November / 25d, // Thanksgiving Day
		2027y / December / 24d, // Christmas Day
		2027y / December / 31d, // New Year's Day

		2028y / January / 17d, // Birthday of Martin Luther King, Jr.
		2028y / February / 21d, // Washington's Birthday
		2028y / May / 29d, // Memorial Day
		2028y / June / 19d, // Juneteenth National Independence Day
		2028y / July / 4d, // Independence Day
		2028y / September / 4d, // Labor Day
		2028y / October / 9d, // Columbus Day
		2028y / November / 10d, // Veterans Day
		2028y / November / 23d, // Thanksgiving Day
		2028y / December / 25d, // Christmas Day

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
		2029y / December / 25d, // Christmas Day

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

	return schedule{ days_period{ 2021y / January / 1d, 2030y / December / 31d }, std::move(holidays) };
}



int main()
{
	const auto generated = make_federal_calendar(years_period{ 2021y, 2030y });
	const auto published = make_published_schedule();

	cout
		<< boolalpha
		<< "Are the federal holidays generated from the rules the same as published by OPM? "
		<< (generated.get_schedule() == published)
		<< endl;

	return 0;
}
