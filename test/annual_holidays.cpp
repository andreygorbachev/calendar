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

#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <schedule.h>
#include <period.h>
#include <schedule.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;

using namespace gregorian::util;


namespace gregorian
{

	TEST(named_holiday, make_holiday_1)
	{
		static_assert(2023y / FirstDayOfJanuary == NewYearsDay.make_holiday(2023y));
	}

	TEST(named_holiday, make_holiday_2)
	{
		static_assert(2023y / LastDayOfDecember == NewYearsEve.make_holiday(2023y));
	}


	TEST(_easter_holiday, make_holiday)
	{
		static_assert(1961y / April / 2d == _Easter.make_holiday(1961y));
		static_assert(2023y / April / 9d == _Easter.make_holiday(2023y));

		// Earliest Easter
		static_assert(2285y / March / 22d == _Easter.make_holiday(2285y));

		// Latest Easter
		static_assert(2038y / April / 25d == _Easter.make_holiday(2038y));
	}


	TEST(offset_holiday, make_holiday_1)
	{
		static_assert(2023y / April / 7d == GoodFriday.make_holiday(2023y));
	}

	TEST(offset_holiday, make_holiday_2)
	{
		static_assert(2023y / April / 10d == EasterMonday.make_holiday(2023y));
	}

	TEST(offset_holiday, make_holiday_3)
	{
		static_assert(2022y / May / 26d == AscensionDay.make_holiday(2022y));
		static_assert(2023y / May / 18d == AscensionDay.make_holiday(2023y));
		static_assert(2024y / May / 9d == AscensionDay.make_holiday(2024y));
		static_assert(2025y / May / 29d == AscensionDay.make_holiday(2025y));
	}

	TEST(offset_holiday, make_holiday_4)
	{
		static_assert(2022y / June / 6d == WhitMonday.make_holiday(2022y));
		static_assert(2023y / May / 29d == WhitMonday.make_holiday(2023y));
		static_assert(2024y / May / 20d == WhitMonday.make_holiday(2024y));
		static_assert(2025y / June / 9d == WhitMonday.make_holiday(2025y));
	}

	TEST(offset_holiday, make_holiday_5)
	{
		// Easter Sunday is April 5 in 2026
		static_assert(2026y / April / 2d == MaundyThursday.make_holiday(2026y));
		static_assert(2026y / April / 4d == HolySaturday.make_holiday(2026y));
		static_assert(2026y / April / 5d == EasterSunday.make_holiday(2026y));
		static_assert(2026y / May / 24d == WhitSunday.make_holiday(2026y));
		static_assert(2026y / June / 4d == CorpusChristi.make_holiday(2026y));
	}


	TEST(weekday_indexed_holiday, make_holiday)
	{
		constexpr auto h = weekday_indexed_holiday{ May / Monday[1] }; // Early May Bank Holiday

		static_assert(2023y / May / 1d == h.make_holiday(2023y));
	}


	TEST(weekday_last_holiday, make_holiday)
	{
		constexpr auto h = weekday_last_holiday{ May / Monday[last] }; // Spring Bank Holiday

		static_assert(2023y / May / 29d == h.make_holiday(2023y));
	}


	TEST(weekday_on_or_after_holiday, make_holiday_1)
	{
		static constexpr auto June20 = named_holiday{ June / 20d };
		constexpr auto h = weekday_on_or_after_holiday{ &June20, Saturday }; // Midsummer Day in Sweden

		static_assert(2026y / June / 20d == h.make_holiday(2026y)); // June 20 itself is a Saturday
		static_assert(2025y / June / 21d == h.make_holiday(2025y));
		static_assert(2027y / June / 26d == h.make_holiday(2027y)); // June 20 is a Sunday, so the latest day
	}

	TEST(weekday_on_or_after_holiday, make_holiday_2)
	{
		static constexpr auto October31 = named_holiday{ October / 31d };
		constexpr auto h = weekday_on_or_after_holiday{ &October31, Saturday }; // All Saints' Day in Sweden

		static_assert(2026y / October / 31d == h.make_holiday(2026y));
		static_assert(2025y / November / 1d == h.make_holiday(2025y)); // into the next month
		static_assert(2027y / November / 6d == h.make_holiday(2027y));
	}

	TEST(weekday_on_or_after_holiday, make_holiday_3)
	{
		static constexpr auto December29 = named_holiday{ December / 29d };
		constexpr auto h = weekday_on_or_after_holiday{ &December29, Saturday };

		static_assert(2023y / December / 30d == h.make_holiday(2023y));
		static_assert(2025y / January / 4d == h.make_holiday(2024y)); // into the next year
	}

	TEST(weekday_on_or_after_holiday, nearest_monday)
	{
		// the Monday nearest to a day is the first Monday on or after 3 days before it (never more than 3 days away, never a tie),
		// as for a New Zealand anniversary day
		static constexpr auto January22 = named_holiday{ January / 22d }; // Wellington
		static constexpr auto from = offset_holiday{ &January22, days{ -3 } };
		constexpr auto h = weekday_on_or_after_holiday{ &from, Monday };

		// 22 January on each day of the week
		static_assert(2018y / January / 22d == h.make_holiday(2018y)); // Monday - the same day
		static_assert(2013y / January / 21d == h.make_holiday(2013y)); // Tuesday - the Monday before
		static_assert(2014y / January / 20d == h.make_holiday(2014y)); // Wednesday - the Monday before
		static_assert(2015y / January / 19d == h.make_holiday(2015y)); // Thursday - the Monday before
		static_assert(2010y / January / 25d == h.make_holiday(2010y)); // Friday - the Monday after
		static_assert(2011y / January / 24d == h.make_holiday(2011y)); // Saturday - the Monday after
		static_assert(2012y / January / 23d == h.make_holiday(2012y)); // Sunday - the Monday after
	}

	TEST(weekday_on_or_after_holiday, nearest_monday_next_month)
	{
		static constexpr auto February1 = named_holiday{ February / 1d }; // Nelson
		static constexpr auto from = offset_holiday{ &February1, days{ -3 } }; // into the previous month
		constexpr auto h = weekday_on_or_after_holiday{ &from, Monday };

		static_assert(2027y / February / 1d == h.make_holiday(2027y)); // Monday - the same day
		static_assert(2025y / February / 3d == h.make_holiday(2025y)); // Saturday - the Monday after
		static_assert(2024y / January / 29d == h.make_holiday(2024y)); // Thursday - the Monday before, in January
	}


	TEST(weekday_on_or_before_holiday, make_holiday_1)
	{
		// Victoria Day in Canada (the Holidays Act, section 4: "The first Monday immediately preceding May 25")
		static constexpr auto May24 = named_holiday{ May / 24d };
		constexpr auto h = weekday_on_or_before_holiday{ &May24, Monday };

		static_assert(2026y / May / 18d == h.make_holiday(2026y)); // May 25 is a Monday, so the Monday immediately preceding it is May 18
		static_assert(2020y / May / 18d == h.make_holiday(2020y)); // the same (no CORRA was published on May 18, 2020)
		static_assert(2023y / May / 22d == h.make_holiday(2023y)); // May 25 is a Thursday
		static_assert(2024y / May / 20d == h.make_holiday(2024y)); // May 25 is a Saturday
		static_assert(2025y / May / 19d == h.make_holiday(2025y)); // May 25 is a Sunday
		static_assert(2027y / May / 24d == h.make_holiday(2027y)); // May 25 is a Tuesday, so May 24 itself (Bank of Canada holiday schedule)
	}

	TEST(weekday_on_or_before_holiday, make_holiday_2)
	{
		static constexpr auto June2 = named_holiday{ June / 2d };
		constexpr auto h = weekday_on_or_before_holiday{ &June2, Friday };

		static_assert(2026y / May / 29d == h.make_holiday(2026y)); // into the previous month
	}

	TEST(weekday_on_or_before_holiday, make_holiday_3)
	{
		static constexpr auto January2 = named_holiday{ January / 2d };
		constexpr auto h = weekday_on_or_before_holiday{ &January2, Saturday };

		static_assert(2027y / January / 2d == h.make_holiday(2027y)); // the day itself
		static_assert(2025y / December / 27d == h.make_holiday(2026y)); // into the previous year
	}


	TEST(vernal_equinox, make_holiday)
	{
		EXPECT_EQ(2024y / March / 20d, MarchEquinox.make_holiday(2024y)); // the dates themselves are tested in astronomy (equinoxes_solstices.cpp)
	}

	TEST(summer_solstice, make_holiday)
	{
		EXPECT_EQ(2024y / June / 20d, JuneSolstice.make_holiday(2024y));
	}

	TEST(autumnal_equinox, make_holiday)
	{
		EXPECT_EQ(2024y / September / 22d, SeptemberEquinox.make_holiday(2024y));
	}

	TEST(winter_solstice, make_holiday)
	{
		EXPECT_EQ(2024y / December / 21d, DecemberSolstice.make_holiday(2024y));
	}

	TEST(vernal_equinox, utc_offset)
	{
		// the March equinox of 2014 was on 20 March in UTC but on 21 March in Japan (UTC+9), where Vernal Equinox Day was 21 March
		// (the Cabinet Office list, https://www8.cao.go.jp/chosei/shukujitsu/syukujitsu.csv)
		EXPECT_EQ(2014y / March / 20d, vernal_equinox{}.make_holiday(2014y));
		EXPECT_EQ(2014y / March / 21d, vernal_equinox{ 9h }.make_holiday(2014y));
	}

	TEST(autumnal_equinox, utc_offset)
	{
		// the September equinox of 2013: 22 September in UTC, 23 September in Japan (Autumnal Equinox Day was 23 September)
		EXPECT_EQ(2013y / September / 22d, autumnal_equinox{}.make_holiday(2013y));
		EXPECT_EQ(2013y / September / 23d, autumnal_equinox{ 9h }.make_holiday(2013y));
	}

	TEST(annual_holiday, make_holiday_schedule_1)
	{
		const auto p = years_period{ 2023y, 2023y };

		const auto no_rules = annual_holiday_storage{};

		const auto s = make_holiday_schedule(p, no_rules);

		const auto no_holidays = schedule{
			days_period{ p.get_from() / FirstDayOfJanuary, p.get_until() / LastDayOfDecember },
			{}
		};

		EXPECT_EQ(no_holidays, s);
	}

	TEST(annual_holiday, make_holiday_schedule_2)
	{
		const auto p = years_period{ 2023y, 2023y };

		const auto r = annual_holiday_storage{ &NewYearsDay };

		const auto s = make_holiday_schedule(p, r);

		const auto expected = schedule{
			days_period{ p.get_from() / FirstDayOfJanuary, p.get_until() / LastDayOfDecember },
			{ 2023y / January / 1d }
		};

		EXPECT_EQ(expected, s);
	}

	TEST(annual_holiday, make_holiday_schedule_3)
	{
		const auto p = years_period{ 2023y, 2023y };

		const auto r = annual_holiday_storage{ &NewYearsDay, &NewYearsDay }; // duplicated holiday will be ignored

		const auto s = make_holiday_schedule(p, r);

		const auto expected = schedule{
			days_period{ p.get_from() / FirstDayOfJanuary, p.get_until() / LastDayOfDecember },
			{ 2023y / January / 1d }
		};

		EXPECT_EQ(expected, s);
	}

}
