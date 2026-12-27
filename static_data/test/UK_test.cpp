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

#include <static_data.h>

#include <annual_holidays.h>

#include <gtest/gtest.h>

#include <array>
#include <chrono>
#include <vector>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		// Easter is not defined in the Banking and Financial Dealings Act 1971 ("Easter Monday"), its date comes from section 3 of the Calendar (New Style) Act 1750 and the tables and rules annexed to it
		// https://www.legislation.gov.uk/apgb/Geo2/24/23 - so these two tests check that _Easter is the Easter of the UK (they test the code, not the data)
		// (the Easter Act 1928 would make it the first Sunday after the second Saturday in April, but it has never been brought into force - https://www.legislation.gov.uk/ukpga/Geo5/18-19/35)

		TEST(_Easter, Calendar_New_Style_Act_1750)
		{
			// "Table to find Easter-Day from the year 1900 to the year 2199 inclusive" - https://www.legislation.gov.uk/apgb/Geo2/24/23/images/apgb_17500023_en_sld_016
			// (the table to 1899 was repealed in 1948): the day of the Paschal full moon for each golden number, from 1 to 19
			const auto paschal_full_moons = std::array<month_day, 19>{
				April / 14d, // 1
				April / 3d, // 2
				March / 23d, // 3
				April / 11d, // 4
				March / 31d, // 5
				April / 18d, // 6
				April / 8d, // 7
				March / 28d, // 8
				April / 16d, // 9
				April / 5d, // 10
				March / 25d, // 11
				April / 13d, // 12
				April / 2d, // 13
				March / 22d, // 14
				April / 10d, // 15
				March / 30d, // 16
				April / 17d, // 17
				April / 7d, // 18
				March / 27d, // 19
			};

			for (auto y = 1900y; y <= 2199y; ++y)
			{
				const auto golden_number = static_cast<int>(y) % 19 + 1;
				const auto full_moon = sys_days{ y / paschal_full_moons[golden_number - 1] };

				// "Rules to know when the Moveable Feasts and Holy-days begin" - https://www.legislation.gov.uk/apgb/Geo2/24/23/images/apgb_17500023_en_sld_013:
				// the first Sunday after the full moon, and if the full moon is on a Sunday, then the Sunday after
				const auto easter = sys_days{ full_moon + days{ 7 } - (weekday{ full_moon } - Sunday) };

				EXPECT_EQ(year_month_day{ easter }, _Easter.make_holiday(y));
			}
		}

		struct _moveable_feasts_row final
		{
			year y;
			month_day easter;
			month_day ascension;
			month_day whitsunday;
		};

		TEST(_Easter, Table_of_the_Moveable_Feasts)
		{
			// Church of England, The Book of Common Prayer, "A Table of the Moveable Feasts for one hundred and seven years" (1999 to 2105): Easter Day, Ascension Day and Whitsunday
			// - https://www.churchofengland.org/sites/default/files/2026-10/9-table-moveable-feasts.pdf (from https://www.churchofengland.org/liturgy/book-of-common-prayer/tables)
			// the days which depend on Easter are also given for each possible date of Easter, in "A Table of the Moveable Feasts according to the several Days that Easter can possibly fall upon"
			// - https://www.legislation.gov.uk/apgb/Geo2/24/23/images/apgb_17500023_en_sld_015
			//
			// ToDo: one date below is not as published - Ascension Day in 2067 is May 1 in the table, which looks like a misprint of May 12
			// (with Easter Day on April 3 the second table has May 12, and Whitsunday, 10 days later, is May 22 in both)
			// reported to the Church of England on 27 December 2026, not confirmed by them yet - to update this comment when they reply
			const auto feasts = std::vector<_moveable_feasts_row>{
				{ 1999y, April / 4d, May / 13d, May / 23d },
				{ 2000y, April / 23d, June / 1d, June / 11d },
				{ 2001y, April / 15d, May / 24d, June / 3d },
				{ 2002y, March / 31d, May / 9d, May / 19d },
				{ 2003y, April / 20d, May / 29d, June / 8d },
				{ 2004y, April / 11d, May / 20d, May / 30d },
				{ 2005y, March / 27d, May / 5d, May / 15d },
				{ 2006y, April / 16d, May / 25d, June / 4d },
				{ 2007y, April / 8d, May / 17d, May / 27d },
				{ 2008y, March / 23d, May / 1d, May / 11d },
				{ 2009y, April / 12d, May / 21d, May / 31d },
				{ 2010y, April / 4d, May / 13d, May / 23d },
				{ 2011y, April / 24d, June / 2d, June / 12d },
				{ 2012y, April / 8d, May / 17d, May / 27d },
				{ 2013y, March / 31d, May / 9d, May / 19d },
				{ 2014y, April / 20d, May / 29d, June / 8d },
				{ 2015y, April / 5d, May / 14d, May / 24d },
				{ 2016y, March / 27d, May / 5d, May / 15d },
				{ 2017y, April / 16d, May / 25d, June / 4d },
				{ 2018y, April / 1d, May / 10d, May / 20d },
				{ 2019y, April / 21d, May / 30d, June / 9d },
				{ 2020y, April / 12d, May / 21d, May / 31d },
				{ 2021y, April / 4d, May / 13d, May / 23d },
				{ 2022y, April / 17d, May / 26d, June / 5d },
				{ 2023y, April / 9d, May / 18d, May / 28d },
				{ 2024y, March / 31d, May / 9d, May / 19d },
				{ 2025y, April / 20d, May / 29d, June / 8d },
				{ 2026y, April / 5d, May / 14d, May / 24d },
				{ 2027y, March / 28d, May / 6d, May / 16d },
				{ 2028y, April / 16d, May / 25d, June / 4d },
				{ 2029y, April / 1d, May / 10d, May / 20d },
				{ 2030y, April / 21d, May / 30d, June / 9d },
				{ 2031y, April / 13d, May / 22d, June / 1d },
				{ 2032y, March / 28d, May / 6d, May / 16d },
				{ 2033y, April / 17d, May / 26d, June / 5d },
				{ 2034y, April / 9d, May / 18d, May / 28d },
				{ 2035y, March / 25d, May / 3d, May / 13d },
				{ 2036y, April / 13d, May / 22d, June / 1d },
				{ 2037y, April / 5d, May / 14d, May / 24d },
				{ 2038y, April / 25d, June / 3d, June / 13d },
				{ 2039y, April / 10d, May / 19d, May / 29d },
				{ 2040y, April / 1d, May / 10d, May / 20d },
				{ 2041y, April / 21d, May / 30d, June / 9d },
				{ 2042y, April / 6d, May / 15d, May / 25d },
				{ 2043y, March / 29d, May / 7d, May / 17d },
				{ 2044y, April / 17d, May / 26d, June / 5d },
				{ 2045y, April / 9d, May / 18d, May / 28d },
				{ 2046y, March / 25d, May / 3d, May / 13d },
				{ 2047y, April / 14d, May / 23d, June / 2d },
				{ 2048y, April / 5d, May / 14d, May / 24d },
				{ 2049y, April / 18d, May / 27d, June / 6d },
				{ 2050y, April / 10d, May / 19d, May / 29d },
				{ 2051y, April / 2d, May / 11d, May / 21d },
				{ 2052y, April / 21d, May / 30d, June / 9d },
				{ 2053y, April / 6d, May / 15d, May / 25d },
				{ 2054y, March / 29d, May / 7d, May / 17d },
				{ 2055y, April / 18d, May / 27d, June / 6d },
				{ 2056y, April / 2d, May / 11d, May / 21d },
				{ 2057y, April / 22d, May / 31d, June / 10d },
				{ 2058y, April / 14d, May / 23d, June / 2d },
				{ 2059y, March / 30d, May / 8d, May / 18d },
				{ 2060y, April / 18d, May / 27d, June / 6d },
				{ 2061y, April / 10d, May / 19d, May / 29d },
				{ 2062y, March / 26d, May / 4d, May / 14d },
				{ 2063y, April / 15d, May / 24d, June / 3d },
				{ 2064y, April / 6d, May / 15d, May / 25d },
				{ 2065y, March / 29d, May / 7d, May / 17d },
				{ 2066y, April / 11d, May / 20d, May / 30d },
				{ 2067y, April / 3d, May / 12d, May / 22d }, // Ascension Day is corrected here, the table has May 1 (see the ToDo above)
				{ 2068y, April / 22d, May / 31d, June / 10d },
				{ 2069y, April / 14d, May / 23d, June / 2d },
				{ 2070y, March / 30d, May / 8d, May / 18d },
				{ 2071y, April / 19d, May / 28d, June / 7d },
				{ 2072y, April / 10d, May / 19d, May / 29d },
				{ 2073y, March / 26d, May / 4d, May / 14d },
				{ 2074y, April / 15d, May / 24d, June / 3d },
				{ 2075y, April / 7d, May / 16d, May / 26d },
				{ 2076y, April / 19d, May / 28d, June / 7d },
				{ 2077y, April / 11d, May / 20d, May / 30d },
				{ 2078y, April / 3d, May / 12d, May / 22d },
				{ 2079y, April / 23d, June / 1d, June / 11d },
				{ 2080y, April / 7d, May / 16d, May / 26d },
				{ 2081y, March / 30d, May / 8d, May / 18d },
				{ 2082y, April / 19d, May / 28d, June / 7d },
				{ 2083y, April / 4d, May / 13d, May / 23d },
				{ 2084y, March / 26d, May / 4d, May / 14d },
				{ 2085y, April / 15d, May / 24d, June / 3d },
				{ 2086y, March / 31d, May / 9d, May / 19d },
				{ 2087y, April / 20d, May / 29d, June / 8d },
				{ 2088y, April / 11d, May / 20d, May / 30d },
				{ 2089y, April / 3d, May / 12d, May / 22d },
				{ 2090y, April / 16d, May / 25d, June / 4d },
				{ 2091y, April / 8d, May / 17d, May / 27d },
				{ 2092y, March / 30d, May / 8d, May / 18d },
				{ 2093y, April / 12d, May / 21d, May / 31d },
				{ 2094y, April / 4d, May / 13d, May / 23d },
				{ 2095y, April / 24d, June / 2d, June / 12d },
				{ 2096y, April / 15d, May / 24d, June / 3d },
				{ 2097y, March / 31d, May / 9d, May / 19d },
				{ 2098y, April / 20d, May / 29d, June / 8d },
				{ 2099y, April / 12d, May / 21d, May / 31d },
				{ 2100y, March / 28d, May / 6d, May / 16d },
				{ 2101y, April / 17d, May / 26d, June / 5d },
				{ 2102y, April / 9d, May / 18d, May / 28d },
				{ 2103y, March / 25d, May / 3d, May / 13d },
				{ 2104y, April / 13d, May / 22d, June / 1d },
				{ 2105y, April / 5d, May / 14d, May / 24d },
			};

			EXPECT_EQ(107u, feasts.size());

			for (const auto& f : feasts)
			{
				EXPECT_EQ(f.y / f.easter, _Easter.make_holiday(f.y));
				EXPECT_EQ(f.y / f.ascension, AscensionDay.make_holiday(f.y));
				EXPECT_EQ(f.y / f.whitsunday, WhitSunday.make_holiday(f.y));
			}
		}


		// the one exception to testing only the code and not the data (see environment.cpp):
		// this test checks the bank holidays in England at each announcement date (Millennium Eve, the jubilees, VE Day, the State Funeral, the coronation),
		// as a worked example of how the history of a calendar propagates - a holiday is only seen from the version announcing it onwards
		//
		// ToDo: a future idea, to supersede this test and to generalise it to all the calendars - compare the realised dates with the applicable rules automatically:
		// - each version differs from the previous one only by what was announced (so a holiday is not there in any version before its announcement, as checked by hand below)
		// - the known dates of each year are what the rules applicable in that year give, apart from the announced one-offs
		// for this each calendar should be made only from known dates and rules, with the rules available to the tests for any period of years,
		// and the helpers should not be a part of the tests here, so that other libraries of calendars can use them as well
		// (it would only be a test of consistency: it can not find a mistake which is in both the known dates and the rules)
		TEST(static, London)
		{
			const auto& cal0 = locate_calendar("Europe/London", 1997y / January / 1d);
			EXPECT_FALSE(cal0.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_TRUE(cal0.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_FALSE(cal0.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal0.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal0.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_FALSE(cal0.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal0.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal0.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal0.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal0.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal0.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal0.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal1a = locate_calendar("Europe/London", 1998y / June / 2d);
			EXPECT_FALSE(cal1a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_TRUE(cal1a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_FALSE(cal1a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal1a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal1a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_FALSE(cal1a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal1a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal1a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal1a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal1a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal1a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal1a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal1b = locate_calendar("Europe/London", 1998y / June / 3d);
			EXPECT_TRUE(cal1b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_TRUE(cal1b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_FALSE(cal1b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal1b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal1b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_FALSE(cal1b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal1b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal1b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal1b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal1b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal1b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal1b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal2a = locate_calendar("Europe/London", 2000y / November / 22d);
			EXPECT_TRUE(cal2a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_TRUE(cal2a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_FALSE(cal2a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal2a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal2a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_FALSE(cal2a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal2a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal2a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal2a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal2a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal2a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal2a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal2b = locate_calendar("Europe/London", 2000y / November / 23d);
			EXPECT_TRUE(cal2b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal2b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal2b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal2b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal2b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_FALSE(cal2b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal2b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal2b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal2b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal2b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal2b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal2b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal3a = locate_calendar("Europe/London", 2010y / January / 4d);
			EXPECT_TRUE(cal3a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal3a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal3a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal3a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal3a.is_non_business_day(2011y / April / 29d)); // Royal wedding
			EXPECT_TRUE(cal3a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_FALSE(cal3a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal3a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal3a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal3a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal3a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal3a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal3a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal3b = locate_calendar("Europe/London", 2010y / January / 5d);
			EXPECT_TRUE(cal3b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal3b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal3b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal3b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal3b.is_non_business_day(2011y / April / 29d)); // Royal wedding
			EXPECT_FALSE(cal3b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal3b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal3b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal3b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal3b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal3b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal3b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal3b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal4a = locate_calendar("Europe/London", 2010y / November / 22d);
			EXPECT_TRUE(cal4a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal4a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal4a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal4a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal4a.is_non_business_day(2011y / April / 29d)); // Royal wedding
			EXPECT_FALSE(cal4a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal4a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal4a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal4a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal4a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal4a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal4a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal4a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal4b = locate_calendar("Europe/London", 2010y / November / 23d);
			EXPECT_TRUE(cal4b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal4b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal4b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal4b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal4b.is_non_business_day(2011y / April / 29d)); // Royal wedding
			EXPECT_FALSE(cal4b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal4b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal4b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal4b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal4b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal4b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal4b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal4b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal5a = locate_calendar("Europe/London", 2019y / June / 6d);
			EXPECT_TRUE(cal5a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal5a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal5a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal5a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal5a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal5a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_TRUE(cal5a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_FALSE(cal5a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal5a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal5a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal5a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal5a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal5b = locate_calendar("Europe/London", 2019y / June / 7d); // so the new calendar is available from the day of announcement, which might or might not be what we want
			EXPECT_TRUE(cal5b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal5b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal5b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal5b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal5b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal5b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal5b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal5b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal5b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal5b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal5b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal5b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal6a = locate_calendar("Europe/London", 2020y / November / 11d);
			EXPECT_TRUE(cal6a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal6a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal6a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal6a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal6a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal6a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal6a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal6a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_TRUE(cal6a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_FALSE(cal6a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal6a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal6a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal6b = locate_calendar("Europe/London", 2020y / November / 12d);
			EXPECT_TRUE(cal6b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal6b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal6b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal6b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal6b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal6b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal6b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal6b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_FALSE(cal6b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_TRUE(cal6b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal6b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal6b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal7a = locate_calendar("Europe/London", 2022y / September / 9d);
			EXPECT_TRUE(cal7a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal7a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal7a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal7a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal7a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal7a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal7a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal7a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_FALSE(cal7a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_TRUE(cal7a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_FALSE(cal7a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal7a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal7b = locate_calendar("Europe/London", 2022y / September / 10d);
			EXPECT_TRUE(cal7b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal7b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal7b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal7b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal7b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal7b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal7b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal7b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_FALSE(cal7b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_TRUE(cal7b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_TRUE(cal7b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal7b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal8a = locate_calendar("Europe/London", 2022y / November / 5d);
			EXPECT_TRUE(cal8a.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal8a.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal8a.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal8a.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal8a.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal8a.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal8a.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal8a.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_FALSE(cal8a.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_TRUE(cal8a.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_TRUE(cal8a.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_FALSE(cal8a.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III

			const auto& cal8b = locate_calendar("Europe/London", 2022y / November / 6d);
			EXPECT_TRUE(cal8b.is_non_business_day(1999y / December / 31d)); // Millennium Eve
			EXPECT_FALSE(cal8b.is_non_business_day(2002y / May / 27d)); // Spring bank holiday
			EXPECT_TRUE(cal8b.is_non_business_day(2002y / June / 3d)); // Queen's Golden Jubilee
			EXPECT_TRUE(cal8b.is_non_business_day(2002y / June / 4d)); // Queen's Golden Jubilee
			EXPECT_FALSE(cal8b.is_non_business_day(2012y / May / 28d)); // Spring bank holiday
			EXPECT_TRUE(cal8b.is_non_business_day(2012y / June / 5d)); // Queen's Diamond Jubilee
			EXPECT_FALSE(cal8b.is_non_business_day(2020y / May / 4d)); // Early May bank holiday
			EXPECT_TRUE(cal8b.is_non_business_day(2020y / May / 8d)); // 75th anniversary of VE Day
			EXPECT_FALSE(cal8b.is_non_business_day(2022y / May / 30d)); // Spring bank holiday
			EXPECT_TRUE(cal8b.is_non_business_day(2022y / June / 3d)); // Queen’s Platinum Jubilee
			EXPECT_TRUE(cal8b.is_non_business_day(2022y / September / 19d)); // State Funeral of Queen Elizabeth II
			EXPECT_TRUE(cal8b.is_non_business_day(2023y / May / 8d)); // coronation of King Charles III
		}

	}

}
