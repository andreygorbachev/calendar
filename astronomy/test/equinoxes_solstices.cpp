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

#include <equinoxes_solstices.h>

#include <gtest/gtest.h>

#include <chrono>
#include <ranges>
#include <vector>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	namespace astronomy
	{

		TEST(calculate_date, calculate_date)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 7 "Julian Day", Example 7.c (p. 64)
			const auto [d, m, y] = _equinoxes_solstices::calculate_date(2'436'116.31);
			EXPECT_EQ(1957, y);
			EXPECT_EQ(10, m); // October
			EXPECT_NEAR(4.81, d, 0.01);
		}

		// Fred Espenak, "Solstices and Equinoxes: 2001 to 2100" - https://astropixels.com/ephemeris/soleq2001.html
		// ("Solstice and Equinox Table Courtesy of Fred Espenak, www.Astropixels.com")
		// times are in Greenwich Mean Time (GMT) to the minute (in the comments), while these functions give the date of the instant in Dynamical Time (TD),
		// which is 0 to 5 minutes later here (delta T and the accuracy of the method) - the dates are the same either way for all of these instants (e.g. June 21, 2008, 00:00 GMT)
		// (the page notes that its algorithms are based on Meeus, Astronomical Algorithms, 1998)
		struct _equinoxes_solstices_row final
		{
			year y;
			month_day march;
			month_day june;
			month_day september;
			month_day december;
		};

		const auto _equinoxes_solstices_2001_2100 = std::vector<_equinoxes_solstices_row>{
			{ 2001y, March / 20d, June / 21d, September / 22d, December / 21d }, // 13:31 07:38 23:05 19:22
			{ 2002y, March / 20d, June / 21d, September / 23d, December / 22d }, // 19:16 13:25 04:56 01:15
			{ 2003y, March / 21d, June / 21d, September / 23d, December / 22d }, // 01:00 19:11 10:47 07:04
			{ 2004y, March / 20d, June / 21d, September / 22d, December / 21d }, // 06:49 00:57 16:30 12:42
			{ 2005y, March / 20d, June / 21d, September / 22d, December / 21d }, // 12:34 06:46 22:23 18:35
			{ 2006y, March / 20d, June / 21d, September / 23d, December / 22d }, // 18:25 12:26 04:04 00:22
			{ 2007y, March / 21d, June / 21d, September / 23d, December / 22d }, // 00:07 18:06 09:51 06:08
			{ 2008y, March / 20d, June / 21d, September / 22d, December / 21d }, // 05:49 00:00 15:45 12:04
			{ 2009y, March / 20d, June / 21d, September / 22d, December / 21d }, // 11:44 05:45 21:18 17:47
			{ 2010y, March / 20d, June / 21d, September / 23d, December / 21d }, // 17:32 11:28 03:09 23:38
			{ 2011y, March / 20d, June / 21d, September / 23d, December / 22d }, // 23:21 17:16 09:05 05:30
			{ 2012y, March / 20d, June / 20d, September / 22d, December / 21d }, // 05:15 23:08 14:49 11:12
			{ 2013y, March / 20d, June / 21d, September / 22d, December / 21d }, // 11:02 05:04 20:44 17:11
			{ 2014y, March / 20d, June / 21d, September / 23d, December / 21d }, // 16:57 10:52 02:30 23:03
			{ 2015y, March / 20d, June / 21d, September / 23d, December / 22d }, // 22:45 16:38 08:20 04:48
			{ 2016y, March / 20d, June / 20d, September / 22d, December / 21d }, // 04:31 22:35 14:21 10:45
			{ 2017y, March / 20d, June / 21d, September / 22d, December / 21d }, // 10:29 04:25 20:02 16:29
			{ 2018y, March / 20d, June / 21d, September / 23d, December / 21d }, // 16:15 10:07 01:54 22:22
			{ 2019y, March / 20d, June / 21d, September / 23d, December / 22d }, // 21:58 15:54 07:50 04:19
			{ 2020y, March / 20d, June / 20d, September / 22d, December / 21d }, // 03:50 21:43 13:31 10:03
			{ 2021y, March / 20d, June / 21d, September / 22d, December / 21d }, // 09:37 03:32 19:21 15:59
			{ 2022y, March / 20d, June / 21d, September / 23d, December / 21d }, // 15:33 09:14 01:04 21:48
			{ 2023y, March / 20d, June / 21d, September / 23d, December / 22d }, // 21:25 14:58 06:50 03:28
			{ 2024y, March / 20d, June / 20d, September / 22d, December / 21d }, // 03:07 20:51 12:44 09:20
			{ 2025y, March / 20d, June / 21d, September / 22d, December / 21d }, // 09:02 02:42 18:20 15:03
			{ 2026y, March / 20d, June / 21d, September / 23d, December / 21d }, // 14:46 08:25 00:06 20:50
			{ 2027y, March / 20d, June / 21d, September / 23d, December / 22d }, // 20:25 14:11 06:02 02:43
			{ 2028y, March / 20d, June / 20d, September / 22d, December / 21d }, // 02:17 20:02 11:45 08:20
			{ 2029y, March / 20d, June / 21d, September / 22d, December / 21d }, // 08:01 01:48 17:37 14:14
			{ 2030y, March / 20d, June / 21d, September / 22d, December / 21d }, // 13:51 07:31 23:27 20:09
			{ 2031y, March / 20d, June / 21d, September / 23d, December / 22d }, // 19:41 13:17 05:15 01:56
			{ 2032y, March / 20d, June / 20d, September / 22d, December / 21d }, // 01:23 19:09 11:11 07:57
			{ 2033y, March / 20d, June / 21d, September / 22d, December / 21d }, // 07:23 01:01 16:52 13:45
			{ 2034y, March / 20d, June / 21d, September / 22d, December / 21d }, // 13:18 06:45 22:41 19:35
			{ 2035y, March / 20d, June / 21d, September / 23d, December / 22d }, // 19:03 12:33 04:39 01:31
			{ 2036y, March / 20d, June / 20d, September / 22d, December / 21d }, // 01:02 18:31 10:23 07:12
			{ 2037y, March / 20d, June / 21d, September / 22d, December / 21d }, // 06:50 00:22 16:13 13:08
			{ 2038y, March / 20d, June / 21d, September / 22d, December / 21d }, // 12:40 06:09 22:02 19:01
			{ 2039y, March / 20d, June / 21d, September / 23d, December / 22d }, // 18:32 11:58 03:50 00:41
			{ 2040y, March / 20d, June / 20d, September / 22d, December / 21d }, // 00:11 17:46 09:44 06:33
			{ 2041y, March / 20d, June / 20d, September / 22d, December / 21d }, // 06:07 23:37 15:27 12:19
			{ 2042y, March / 20d, June / 21d, September / 22d, December / 21d }, // 11:53 05:16 21:11 18:04
			{ 2043y, March / 20d, June / 21d, September / 23d, December / 22d }, // 17:29 10:59 03:07 00:02
			{ 2044y, March / 19d, June / 20d, September / 22d, December / 21d }, // 23:20 16:50 08:47 05:43
			{ 2045y, March / 20d, June / 20d, September / 22d, December / 21d }, // 05:08 22:34 14:33 11:36
			{ 2046y, March / 20d, June / 21d, September / 22d, December / 21d }, // 10:58 04:15 20:22 17:28
			{ 2047y, March / 20d, June / 21d, September / 23d, December / 21d }, // 16:52 10:02 02:07 23:07
			{ 2048y, March / 19d, June / 20d, September / 22d, December / 21d }, // 22:34 15:54 08:01 05:02
			{ 2049y, March / 20d, June / 20d, September / 22d, December / 21d }, // 04:28 21:47 13:42 10:51
			{ 2050y, March / 20d, June / 21d, September / 22d, December / 21d }, // 10:20 03:33 19:29 16:39
			{ 2051y, March / 20d, June / 21d, September / 23d, December / 21d }, // 15:58 09:17 01:26 22:33
			{ 2052y, March / 19d, June / 20d, September / 22d, December / 21d }, // 21:56 15:16 07:16 04:18
			{ 2053y, March / 20d, June / 20d, September / 22d, December / 21d }, // 03:46 21:03 13:05 10:09
			{ 2054y, March / 20d, June / 21d, September / 22d, December / 21d }, // 09:35 02:47 19:00 16:10
			{ 2055y, March / 20d, June / 21d, September / 23d, December / 21d }, // 15:28 08:39 00:48 21:56
			{ 2056y, March / 19d, June / 20d, September / 22d, December / 21d }, // 21:11 14:29 06:40 03:52
			{ 2057y, March / 20d, June / 20d, September / 22d, December / 21d }, // 03:08 20:19 12:23 09:42
			{ 2058y, March / 20d, June / 21d, September / 22d, December / 21d }, // 09:04 02:03 18:07 15:24
			{ 2059y, March / 20d, June / 21d, September / 23d, December / 21d }, // 14:44 07:47 00:03 21:18
			{ 2060y, March / 19d, June / 20d, September / 22d, December / 21d }, // 20:37 13:44 05:47 03:00
			{ 2061y, March / 20d, June / 20d, September / 22d, December / 21d }, // 02:26 19:33 11:31 08:49
			{ 2062y, March / 20d, June / 21d, September / 22d, December / 21d }, // 08:07 01:10 17:19 14:42
			{ 2063y, March / 20d, June / 21d, September / 22d, December / 21d }, // 13:59 07:02 23:08 20:22
			{ 2064y, March / 19d, June / 20d, September / 22d, December / 21d }, // 19:40 12:47 04:58 02:10
			{ 2065y, March / 20d, June / 20d, September / 22d, December / 21d }, // 01:27 18:31 10:41 07:59
			{ 2066y, March / 20d, June / 21d, September / 22d, December / 21d }, // 07:19 00:16 16:27 13:45
			{ 2067y, March / 20d, June / 21d, September / 22d, December / 21d }, // 12:55 05:56 22:20 19:44
			{ 2068y, March / 19d, June / 20d, September / 22d, December / 21d }, // 18:51 11:55 04:09 01:34
			{ 2069y, March / 20d, June / 20d, September / 22d, December / 21d }, // 00:44 17:40 09:51 07:21
			{ 2070y, March / 20d, June / 20d, September / 22d, December / 21d }, // 06:35 23:22 15:45 13:19
			{ 2071y, March / 20d, June / 21d, September / 22d, December / 21d }, // 12:36 05:21 21:39 19:05
			{ 2072y, March / 19d, June / 20d, September / 22d, December / 21d }, // 18:19 11:12 03:26 00:54
			{ 2073y, March / 20d, June / 20d, September / 22d, December / 21d }, // 00:12 17:06 09:14 06:50
			{ 2074y, March / 20d, June / 20d, September / 22d, December / 21d }, // 06:09 22:59 15:04 12:36
			{ 2075y, March / 20d, June / 21d, September / 22d, December / 21d }, // 11:48 04:41 21:00 18:28
			{ 2076y, March / 19d, June / 20d, September / 22d, December / 21d }, // 17:37 10:35 02:48 00:12
			{ 2077y, March / 19d, June / 20d, September / 22d, December / 21d }, // 23:30 16:23 08:35 06:00
			{ 2078y, March / 20d, June / 20d, September / 22d, December / 21d }, // 05:11 21:58 14:25 11:59
			{ 2079y, March / 20d, June / 21d, September / 22d, December / 21d }, // 11:03 03:51 20:15 17:46
			{ 2080y, March / 19d, June / 20d, September / 22d, December / 20d }, // 16:43 09:33 01:55 23:31
			{ 2081y, March / 19d, June / 20d, September / 22d, December / 21d }, // 22:34 15:16 07:38 05:22
			{ 2082y, March / 20d, June / 20d, September / 22d, December / 21d }, // 04:32 21:04 13:24 11:06
			{ 2083y, March / 20d, June / 21d, September / 22d, December / 21d }, // 10:08 02:41 19:10 16:51
			{ 2084y, March / 19d, June / 20d, September / 22d, December / 20d }, // 15:58 08:39 00:58 22:40
			{ 2085y, March / 19d, June / 20d, September / 22d, December / 21d }, // 21:53 14:33 06:43 04:29
			{ 2086y, March / 20d, June / 20d, September / 22d, December / 21d }, // 03:36 20:11 12:33 10:24
			{ 2087y, March / 20d, June / 21d, September / 22d, December / 21d }, // 09:27 02:05 18:27 16:07
			{ 2088y, March / 19d, June / 20d, September / 22d, December / 20d }, // 15:16 07:57 00:18 21:56
			{ 2089y, March / 19d, June / 20d, September / 22d, December / 21d }, // 21:07 13:43 06:07 03:53
			{ 2090y, March / 20d, June / 20d, September / 22d, December / 21d }, // 03:03 19:37 12:01 09:45
			{ 2091y, March / 20d, June / 21d, September / 22d, December / 21d }, // 08:40 01:17 17:49 15:37
			{ 2092y, March / 19d, June / 20d, September / 21d, December / 20d }, // 14:33 07:14 23:41 21:31
			{ 2093y, March / 19d, June / 20d, September / 22d, December / 21d }, // 20:35 13:08 05:30 03:21
			{ 2094y, March / 20d, June / 20d, September / 22d, December / 21d }, // 02:20 18:40 11:15 09:11
			{ 2095y, March / 20d, June / 21d, September / 22d, December / 21d }, // 08:14 00:38 17:10 15:00
			{ 2096y, March / 19d, June / 20d, September / 21d, December / 20d }, // 14:03 06:31 22:55 20:46
			{ 2097y, March / 19d, June / 20d, September / 22d, December / 21d }, // 19:49 12:14 04:37 02:38
			{ 2098y, March / 20d, June / 20d, September / 22d, December / 21d }, // 01:38 18:01 10:22 08:19
			{ 2099y, March / 20d, June / 20d, September / 22d, December / 21d }, // 07:17 23:41 16:10 14:04
			{ 2100y, March / 20d, June / 21d, September / 22d, December / 21d }, // 13:04 05:32 22:00 19:51
		};


		TEST(march_equinox, date1)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 27 "Equinoxes and Solstices"
			// (the instants for 1996 to 2005 calculated with VSOP87 - table number to be confirmed)
			const auto year = {
				1996y,
				1997y,
				1998y,
				1999y,
				2000y,

				2001y,
				2002y,
				2003y,	
				2004y,
				2005y
			};

			const auto day = {
				20d,
				20d,
				20d,
				21d,
				20d,

				20d,
				20d,
				21d,
				20d,
				20d
			};

			for (const auto& [y, d] : std::views::zip(year, day))
				EXPECT_EQ( y / March / d, march_equinox(y));
		}

		TEST(march_equinox, date2)
		{
			for (const auto& r : _equinoxes_solstices_2001_2100)
				EXPECT_EQ(r.y / r.march, march_equinox(r.y));
		}

		TEST(june_solstice, date1)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 27 "Equinoxes and Solstices"
			// (the instants for 1996 to 2005 calculated with VSOP87 - table number to be confirmed)
			const auto year = {
				1996y,
				1997y,
				1998y,
				1999y,
				2000y,

				2001y,
				2002y,
				2003y,
				2004y,
				2005y
			};

			const auto day = {
				21d,
				21d,
				21d,
				21d,
				21d,

				21d,
				21d,
				21d,
				21d,
				21d
			};

			for (const auto& [y, d] : std::views::zip(year, day))
				EXPECT_EQ(y / June / d, june_solstice(y));
		}

		TEST(june_solstice, date2)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 27 "Equinoxes and Solstices", Example 27.a (p. 180)
			EXPECT_EQ(1962y / June / 21d, june_solstice(1962y));
		}

		TEST(june_solstice, date3)
		{
			for (const auto& r : _equinoxes_solstices_2001_2100)
				EXPECT_EQ(r.y / r.june, june_solstice(r.y));
		}

		TEST(september_equinox, date1)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 27 "Equinoxes and Solstices"
			// (the instants for 1996 to 2005 calculated with VSOP87 - table number to be confirmed)
			const auto year = {
				1996y,
				1997y,
				1998y,
				1999y,
				2000y,

				2001y,
				2002y,
				2003y,
				2004y,
				2005y
			};

			const auto day = {
				22d,
				22d,
				23d,
				23d,
				22d,

				22d,
				23d,
				23d,
				22d,
				22d
			};

			for (const auto& [y, d] : std::views::zip(year, day))
				EXPECT_EQ(y / September / d, september_equinox(y));
		}

		TEST(september_equinox, date2)
		{
			for (const auto& r : _equinoxes_solstices_2001_2100)
				EXPECT_EQ(r.y / r.september, september_equinox(r.y));
		}

		TEST(december_solstice, date1)
		{
			// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 27 "Equinoxes and Solstices"
			// (the instants for 1996 to 2005 calculated with VSOP87 - table number to be confirmed)
			const auto year = {
				1996y,
				1997y,
				1998y,
				1999y,
				2000y,

				2001y,
				2002y,
				2003y,
				2004y,
				2005y
			};

			const auto day = {
				21d,
				21d,
				22d,
				22d,
				21d,

				21d,
				22d,
				22d,
				21d,
				21d
			};

			for (const auto& [y, d] : std::views::zip(year, day))
				EXPECT_EQ(y / December / d, december_solstice(y));
		}

		TEST(december_solstice, date2)
		{
			for (const auto& r : _equinoxes_solstices_2001_2100)
				EXPECT_EQ(r.y / r.december, december_solstice(r.y));
		}

	}

}
