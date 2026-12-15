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

#include <matariki_holiday.h>

#include <gtest/gtest.h>

#include <chrono>
#include <cmath>
#include <vector>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		struct _last_quarter_moon_row final
		{
			year_month_day date; // in UT
			minutes time; // in UT
			minutes delta_t; // TD - UT
		};

		struct _matariki_row final
		{
			year_month_day tangaroa_start; // from the Committee's report
			year_month_day holiday; // from Schedule 1 of the Act
		};

		// Tangaroa lunar periods from the Matariki Advisory Committee, "Matariki Dates 2022 - 2052", Final Report V2, 21 May 2021, and
		// holidays from Schedule 1 of Te Kahui o Matariki Public Holiday Act 2022 (the same as in the report)
		static const auto _matariki_rows = std::vector<_matariki_row>{
				{ 2022y / June / 21d, 2022y / June / 24d },
				{ 2023y / July / 10d, 2023y / July / 14d },
				{ 2024y / June / 29d, 2024y / June / 28d },
				{ 2025y / June / 19d, 2025y / June / 20d },
				{ 2026y / July / 8d, 2026y / July / 10d },
				{ 2027y / June / 27d, 2027y / June / 25d },
				{ 2028y / July / 15d, 2028y / July / 14d },
				{ 2029y / July / 4d, 2029y / July / 6d },
				{ 2030y / June / 23d, 2030y / June / 21d },
				{ 2031y / July / 11d, 2031y / July / 11d },
				{ 2032y / June / 30d, 2032y / July / 2d },
				{ 2033y / June / 20d, 2033y / June / 24d },
				{ 2034y / July / 9d, 2034y / July / 7d },
				{ 2035y / June / 29d, 2035y / June / 29d },
				{ 2036y / July / 17d, 2036y / July / 18d },
				{ 2037y / July / 6d, 2037y / July / 10d },
				{ 2038y / June / 25d, 2038y / June / 25d },
				{ 2039y / July / 13d, 2039y / July / 15d },
				{ 2040y / July / 1d, 2040y / July / 6d },
				{ 2041y / July / 21d, 2041y / July / 19d },
				{ 2042y / July / 10d, 2042y / July / 11d },
				{ 2043y / June / 30d, 2043y / July / 3d },
				{ 2044y / June / 19d, 2044y / June / 24d },
				{ 2045y / July / 7d, 2045y / July / 7d },
				{ 2046y / June / 26d, 2046y / June / 29d },
				{ 2047y / July / 15d, 2047y / July / 19d },
				{ 2048y / July / 3d, 2048y / July / 3d },
				{ 2049y / June / 22d, 2049y / June / 25d },
				{ 2050y / July / 11d, 2050y / July / 15d },
				{ 2051y / July / 1d, 2051y / June / 30d },
				{ 2052y / June / 20d, 2052y / June / 21d },
		};

		// our best guess rule differs from Schedule 1 in these years (we have asked Professor Rangi Matamua about them on 14 December 2026):
		// - 2041: the June last quarter (21 June) is not used, as Matariki was taken as not yet visible (so the extra month Ruhanui was added),
		//   and the Tangaroa period starts on 21 July although the last quarter is on 20 July (at 21:13 NZST)
		// - 2040 and 2044: the Tangaroa period is from Sunday to Wednesday, and the later Friday is in Schedule 1, but our rule takes the earlier one
		//   (as Schedule 1 does in 2027, 2030, 2034 and 2041)
		static auto _matariki_differs(const year y) -> bool
		{
			return y == 2040y || y == 2041y || y == 2044y;
		}


		TEST(_tangaroa_start, _tangaroa_start)
		{
			for (const auto& r : _matariki_rows)
			{
				const auto start = _tangaroa_start(_last_quarter_moon(sys_days{ r.tangaroa_start }));
				if (r.tangaroa_start.year() == 2041y)
					EXPECT_EQ(2041y / July / 20d, year_month_day{ start }); // the report has 21 July (see above)
				else
					EXPECT_EQ(r.tangaroa_start, year_month_day{ start });
			}
		}

		TEST(_closest_friday, _closest_friday)
		{
			for (const auto& r : _matariki_rows)
			{
				const auto friday = year_month_day{ _closest_friday(sys_days{ r.tangaroa_start }) };
				if (r.holiday.year() == 2040y)
					EXPECT_EQ(2040y / June / 29d, friday); // Schedule 1 has 6 July (see above)
				else if (r.holiday.year() == 2044y)
					EXPECT_EQ(2044y / June / 17d, friday); // Schedule 1 has 24 June (see above)
				else
					EXPECT_EQ(r.holiday, friday);
			}
		}

		TEST(_matariki_holiday, make_holiday)
		{
			for (const auto& r : _matariki_rows)
			{
				const auto h = _Matariki.make_holiday(r.holiday.year());
				EXPECT_EQ(Friday, weekday{ h });
				if (_matariki_differs(r.holiday.year()))
					EXPECT_NE(r.holiday, h);
				else
					EXPECT_EQ(r.holiday, h);
			}

			// what our best guess gives in the years it differs from Schedule 1
			EXPECT_EQ(2040y / June / 29d, _Matariki.make_holiday(2040y)); // Schedule 1: 6 July
			EXPECT_EQ(2041y / June / 21d, _Matariki.make_holiday(2041y)); // Schedule 1: 19 July
			EXPECT_EQ(2044y / June / 17d, _Matariki.make_holiday(2044y)); // Schedule 1: 24 June

			// the first year after Schedule 1 (our best guess only, as the date is not set yet) - checked by hand against NASA's moon phases:
			// the June last quarter is on 9 June 14:19 UT (10 June in New Zealand, before 19 June), so the next one is taken,
			// 9 July 01:47 UT (9 July 13:47 NZST, a Wednesday), and the closest Friday to 9 - 12 July is 11 July
			EXPECT_EQ(2053y / July / 11d, _Matariki.make_holiday(2053y));
		}

		TEST(_last_quarter_moon, _last_quarter_moon1)
		{
			// Meeus, Example 49.a - the New Moon of February 1977 (used here for the parts shared by all phases)
			const auto k = std::round(_k_approximate(1977.13)); // a new moon, so an integer
			EXPECT_EQ(-283.0, k);

			const auto T = _T(k);
			EXPECT_NEAR(-0.22881, T, 0.000005);

			EXPECT_NEAR(2'443'192.94102, _JDE0(k, T), 0.000005);

			EXPECT_NEAR(1.0005753, _E(T), 0.00000005);
			EXPECT_NEAR(45.7375, _M(k, T), 0.00005);
			EXPECT_NEAR(95.3722, _M_prime(k, T), 0.00005);
			EXPECT_NEAR(120.9584, _F(k, T), 0.00005);
			EXPECT_NEAR(207.3176, _Omega(k, T), 0.00005);

			EXPECT_NEAR(-0.00068, _additional_corrections(k, T), 0.000005);
		}

		TEST(_last_quarter_moon, _last_quarter_moon2)
		{
			// Meeus, Example 49.b - the first Last Quarter of A.D. 2044
			EXPECT_NEAR(544.21, _k_approximate(2044.0), 0.005);

			// the first Last Quarter of the year is the one after k = 544.21, so k = 544.75 is used in the example
			// (_k_last_quarter gives the nearest one instead, 543.75, which is the last quarter in December 2043)
			EXPECT_EQ(543.75, _k_last_quarter(_k_approximate(2044.0)));
			const auto k = 544.75;

			const auto T = _T(k);
			EXPECT_NEAR(2'467'636.88597, _JDE0(k, T), 0.000005);

			const auto E = _E(T);
			const auto M = _M(k, T);
			const auto M_prime = _M_prime(k, T);
			const auto F = _F(k, T);
			const auto Omega = _Omega(k, T);
			EXPECT_NEAR(-0.39153, _quarter_periodic_terms(E, M, M_prime, F, Omega), 0.000005);
			EXPECT_NEAR(-0.00251, -_W(E, M, M_prime, F), 0.000005);
			EXPECT_NEAR(-0.00007, _additional_corrections(k, T), 0.000005);

			EXPECT_NEAR(2'467'636.49186, _last_quarter_JDE(k), 0.000005);

			// "which corresponds to 2044 January 21, at 23h48m17s TD"
			const auto expected = sys_seconds{ sys_days{ 2044y / January / 21d } + 23h + 48min + 17s };
			const auto actual = _last_quarter_moon(sys_days{ 2044y / January / 21d });
			const auto difference = actual > expected ? actual - expected : expected - actual;
			EXPECT_LE(difference, seconds{ 1 });
		}

		TEST(_last_quarter_moon, _last_quarter_moon3)
		{
			// all last quarter moons from 2001 to 2100 from
			// Fred Espenak, NASA GSFC, "Phases of the Moon: 2001 to 2100" - https://eclipse.gsfc.nasa.gov/phase/phases2001.html
			// ("Permission is freely granted to reproduce this data when accompanied by an acknowledgment")
			// times are in Universal Time (UT) to the minute, and delta T (to convert Dynamical Time to UT) is given for each year to the minute
			// (the page notes that its algorithms are based on Meeus, Astronomical Algorithms, 1998 - the same as _last_quarter_moon)
			const auto rows = std::vector<_last_quarter_moon_row>{
				// 2001 (delta T 1 min)
				{ 2001y / January / 16d, 12h + 35min, 1min },
				{ 2001y / February / 15d, 3h + 24min, 1min },
				{ 2001y / March / 16d, 20h + 45min, 1min },
				{ 2001y / April / 15d, 15h + 31min, 1min },
				{ 2001y / May / 15d, 10h + 11min, 1min },
				{ 2001y / June / 14d, 3h + 28min, 1min },
				{ 2001y / July / 13d, 18h + 45min, 1min },
				{ 2001y / August / 12d, 7h + 53min, 1min },
				{ 2001y / September / 10d, 19h + 0min, 1min },
				{ 2001y / October / 10d, 4h + 20min, 1min },
				{ 2001y / November / 8d, 12h + 21min, 1min },
				{ 2001y / December / 7d, 19h + 52min, 1min },

				// 2002 (delta T 1 min)
				{ 2002y / January / 6d, 3h + 55min, 1min },
				{ 2002y / February / 4d, 13h + 33min, 1min },
				{ 2002y / March / 6d, 1h + 25min, 1min },
				{ 2002y / April / 4d, 15h + 29min, 1min },
				{ 2002y / May / 4d, 7h + 16min, 1min },
				{ 2002y / June / 3d, 0h + 5min, 1min },
				{ 2002y / July / 2d, 17h + 19min, 1min },
				{ 2002y / August / 1d, 10h + 22min, 1min },
				{ 2002y / August / 31d, 2h + 31min, 1min },
				{ 2002y / September / 29d, 17h + 3min, 1min },
				{ 2002y / October / 29d, 5h + 28min, 1min },
				{ 2002y / November / 27d, 15h + 46min, 1min },
				{ 2002y / December / 27d, 0h + 31min, 1min },

				// 2003 (delta T 1 min)
				{ 2003y / January / 25d, 8h + 33min, 1min },
				{ 2003y / February / 23d, 16h + 46min, 1min },
				{ 2003y / March / 25d, 1h + 51min, 1min },
				{ 2003y / April / 23d, 12h + 18min, 1min },
				{ 2003y / May / 23d, 0h + 31min, 1min },
				{ 2003y / June / 21d, 14h + 45min, 1min },
				{ 2003y / July / 21d, 7h + 1min, 1min },
				{ 2003y / August / 20d, 0h + 48min, 1min },
				{ 2003y / September / 18d, 19h + 3min, 1min },
				{ 2003y / October / 18d, 12h + 31min, 1min },
				{ 2003y / November / 17d, 4h + 15min, 1min },
				{ 2003y / December / 16d, 17h + 42min, 1min },

				// 2004 (delta T 1 min)
				{ 2004y / January / 15d, 4h + 46min, 1min },
				{ 2004y / February / 13d, 13h + 40min, 1min },
				{ 2004y / March / 13d, 21h + 1min, 1min },
				{ 2004y / April / 12d, 3h + 46min, 1min },
				{ 2004y / May / 11d, 11h + 4min, 1min },
				{ 2004y / June / 9d, 20h + 2min, 1min },
				{ 2004y / July / 9d, 7h + 34min, 1min },
				{ 2004y / August / 7d, 22h + 1min, 1min },
				{ 2004y / September / 6d, 15h + 11min, 1min },
				{ 2004y / October / 6d, 10h + 12min, 1min },
				{ 2004y / November / 5d, 5h + 53min, 1min },
				{ 2004y / December / 5d, 0h + 53min, 1min },

				// 2005 (delta T 1 min)
				{ 2005y / January / 3d, 17h + 46min, 1min },
				{ 2005y / February / 2d, 7h + 27min, 1min },
				{ 2005y / March / 3d, 17h + 36min, 1min },
				{ 2005y / April / 2d, 0h + 50min, 1min },
				{ 2005y / May / 1d, 6h + 24min, 1min },
				{ 2005y / May / 30d, 11h + 47min, 1min },
				{ 2005y / June / 28d, 18h + 23min, 1min },
				{ 2005y / July / 28d, 3h + 19min, 1min },
				{ 2005y / August / 26d, 15h + 18min, 1min },
				{ 2005y / September / 25d, 6h + 41min, 1min },
				{ 2005y / October / 25d, 1h + 17min, 1min },
				{ 2005y / November / 23d, 22h + 11min, 1min },
				{ 2005y / December / 23d, 19h + 36min, 1min },

				// 2006 (delta T 1 min)
				{ 2006y / January / 22d, 15h + 14min, 1min },
				{ 2006y / February / 21d, 7h + 17min, 1min },
				{ 2006y / March / 22d, 19h + 10min, 1min },
				{ 2006y / April / 21d, 3h + 28min, 1min },
				{ 2006y / May / 20d, 9h + 21min, 1min },
				{ 2006y / June / 18d, 14h + 8min, 1min },
				{ 2006y / July / 17d, 19h + 13min, 1min },
				{ 2006y / August / 16d, 1h + 51min, 1min },
				{ 2006y / September / 14d, 11h + 15min, 1min },
				{ 2006y / October / 14d, 0h + 25min, 1min },
				{ 2006y / November / 12d, 17h + 45min, 1min },
				{ 2006y / December / 12d, 14h + 32min, 1min },

				// 2007 (delta T 1 min)
				{ 2007y / January / 11d, 12h + 45min, 1min },
				{ 2007y / February / 10d, 9h + 51min, 1min },
				{ 2007y / March / 12d, 3h + 54min, 1min },
				{ 2007y / April / 10d, 18h + 4min, 1min },
				{ 2007y / May / 10d, 4h + 27min, 1min },
				{ 2007y / June / 8d, 11h + 43min, 1min },
				{ 2007y / July / 7d, 16h + 54min, 1min },
				{ 2007y / August / 5d, 21h + 20min, 1min },
				{ 2007y / September / 4d, 2h + 33min, 1min },
				{ 2007y / October / 3d, 10h + 6min, 1min },
				{ 2007y / November / 1d, 21h + 18min, 1min },
				{ 2007y / December / 1d, 12h + 44min, 1min },
				{ 2007y / December / 31d, 7h + 51min, 1min },

				// 2008 (delta T 1 min)
				{ 2008y / January / 30d, 5h + 3min, 1min },
				{ 2008y / February / 29d, 2h + 18min, 1min },
				{ 2008y / March / 29d, 21h + 47min, 1min },
				{ 2008y / April / 28d, 14h + 12min, 1min },
				{ 2008y / May / 28d, 2h + 57min, 1min },
				{ 2008y / June / 26d, 12h + 10min, 1min },
				{ 2008y / July / 25d, 18h + 42min, 1min },
				{ 2008y / August / 23d, 23h + 50min, 1min },
				{ 2008y / September / 22d, 5h + 4min, 1min },
				{ 2008y / October / 21d, 11h + 55min, 1min },
				{ 2008y / November / 19d, 21h + 31min, 1min },
				{ 2008y / December / 19d, 10h + 29min, 1min },

				// 2009 (delta T 1 min)
				{ 2009y / January / 18d, 2h + 46min, 1min },
				{ 2009y / February / 16d, 21h + 37min, 1min },
				{ 2009y / March / 18d, 17h + 47min, 1min },
				{ 2009y / April / 17d, 13h + 36min, 1min },
				{ 2009y / May / 17d, 7h + 26min, 1min },
				{ 2009y / June / 15d, 22h + 15min, 1min },
				{ 2009y / July / 15d, 9h + 53min, 1min },
				{ 2009y / August / 13d, 18h + 55min, 1min },
				{ 2009y / September / 12d, 2h + 16min, 1min },
				{ 2009y / October / 11d, 8h + 56min, 1min },
				{ 2009y / November / 9d, 15h + 56min, 1min },
				{ 2009y / December / 9d, 0h + 13min, 1min },

				// 2010 (delta T 1 min)
				{ 2010y / January / 7d, 10h + 40min, 1min },
				{ 2010y / February / 5d, 23h + 49min, 1min },
				{ 2010y / March / 7d, 15h + 42min, 1min },
				{ 2010y / April / 6d, 9h + 37min, 1min },
				{ 2010y / May / 6d, 4h + 15min, 1min },
				{ 2010y / June / 4d, 22h + 13min, 1min },
				{ 2010y / July / 4d, 14h + 35min, 1min },
				{ 2010y / August / 3d, 4h + 59min, 1min },
				{ 2010y / September / 1d, 17h + 22min, 1min },
				{ 2010y / October / 1d, 3h + 52min, 1min },
				{ 2010y / October / 30d, 12h + 46min, 1min },
				{ 2010y / November / 28d, 20h + 36min, 1min },
				{ 2010y / December / 28d, 4h + 18min, 1min },

				// 2011 (delta T 1 min)
				{ 2011y / January / 26d, 12h + 57min, 1min },
				{ 2011y / February / 24d, 23h + 26min, 1min },
				{ 2011y / March / 26d, 12h + 7min, 1min },
				{ 2011y / April / 25d, 2h + 47min, 1min },
				{ 2011y / May / 24d, 18h + 52min, 1min },
				{ 2011y / June / 23d, 11h + 48min, 1min },
				{ 2011y / July / 23d, 5h + 2min, 1min },
				{ 2011y / August / 21d, 21h + 55min, 1min },
				{ 2011y / September / 20d, 13h + 39min, 1min },
				{ 2011y / October / 20d, 3h + 30min, 1min },
				{ 2011y / November / 18d, 15h + 9min, 1min },
				{ 2011y / December / 18d, 0h + 48min, 1min },

				// 2012 (delta T 1 min)
				{ 2012y / January / 16d, 9h + 8min, 1min },
				{ 2012y / February / 14d, 17h + 4min, 1min },
				{ 2012y / March / 15d, 1h + 25min, 1min },
				{ 2012y / April / 13d, 10h + 50min, 1min },
				{ 2012y / May / 12d, 21h + 47min, 1min },
				{ 2012y / June / 11d, 10h + 41min, 1min },
				{ 2012y / July / 11d, 1h + 48min, 1min },
				{ 2012y / August / 9d, 18h + 55min, 1min },
				{ 2012y / September / 8d, 13h + 15min, 1min },
				{ 2012y / October / 8d, 7h + 33min, 1min },
				{ 2012y / November / 7d, 0h + 36min, 1min },
				{ 2012y / December / 6d, 15h + 32min, 1min },

				// 2013 (delta T 1 min)
				{ 2013y / January / 5d, 3h + 58min, 1min },
				{ 2013y / February / 3d, 13h + 56min, 1min },
				{ 2013y / March / 4d, 21h + 53min, 1min },
				{ 2013y / April / 3d, 4h + 37min, 1min },
				{ 2013y / May / 2d, 11h + 14min, 1min },
				{ 2013y / May / 31d, 18h + 58min, 1min },
				{ 2013y / June / 30d, 4h + 54min, 1min },
				{ 2013y / July / 29d, 17h + 43min, 1min },
				{ 2013y / August / 28d, 9h + 35min, 1min },
				{ 2013y / September / 27d, 3h + 56min, 1min },
				{ 2013y / October / 26d, 23h + 41min, 1min },
				{ 2013y / November / 25d, 19h + 28min, 1min },
				{ 2013y / December / 25d, 13h + 48min, 1min },

				// 2014 (delta T 1 min)
				{ 2014y / January / 24d, 5h + 19min, 1min },
				{ 2014y / February / 22d, 17h + 15min, 1min },
				{ 2014y / March / 24d, 1h + 46min, 1min },
				{ 2014y / April / 22d, 7h + 52min, 1min },
				{ 2014y / May / 21d, 12h + 59min, 1min },
				{ 2014y / June / 19d, 18h + 39min, 1min },
				{ 2014y / July / 19d, 2h + 8min, 1min },
				{ 2014y / August / 17d, 12h + 26min, 1min },
				{ 2014y / September / 16d, 2h + 5min, 1min },
				{ 2014y / October / 15d, 19h + 12min, 1min },
				{ 2014y / November / 14d, 15h + 16min, 1min },
				{ 2014y / December / 14d, 12h + 51min, 1min },

				// 2015 (delta T 1 min)
				{ 2015y / January / 13d, 9h + 47min, 1min },
				{ 2015y / February / 12d, 3h + 50min, 1min },
				{ 2015y / March / 13d, 17h + 48min, 1min },
				{ 2015y / April / 12d, 3h + 44min, 1min },
				{ 2015y / May / 11d, 10h + 36min, 1min },
				{ 2015y / June / 9d, 15h + 42min, 1min },
				{ 2015y / July / 8d, 20h + 24min, 1min },
				{ 2015y / August / 7d, 2h + 3min, 1min },
				{ 2015y / September / 5d, 9h + 54min, 1min },
				{ 2015y / October / 4d, 21h + 6min, 1min },
				{ 2015y / November / 3d, 12h + 24min, 1min },
				{ 2015y / December / 3d, 7h + 40min, 1min },

				// 2016 (delta T 1 min)
				{ 2016y / January / 2d, 5h + 30min, 1min },
				{ 2016y / February / 1d, 3h + 28min, 1min },
				{ 2016y / March / 1d, 23h + 11min, 1min },
				{ 2016y / March / 31d, 15h + 17min, 1min },
				{ 2016y / April / 30d, 3h + 29min, 1min },
				{ 2016y / May / 29d, 12h + 12min, 1min },
				{ 2016y / June / 27d, 18h + 19min, 1min },
				{ 2016y / July / 26d, 23h + 0min, 1min },
				{ 2016y / August / 25d, 3h + 41min, 1min },
				{ 2016y / September / 23d, 9h + 56min, 1min },
				{ 2016y / October / 22d, 19h + 14min, 1min },
				{ 2016y / November / 21d, 8h + 33min, 1min },
				{ 2016y / December / 21d, 1h + 56min, 1min },

				// 2017 (delta T 1 min)
				{ 2017y / January / 19d, 22h + 14min, 1min },
				{ 2017y / February / 18d, 19h + 33min, 1min },
				{ 2017y / March / 20d, 15h + 58min, 1min },
				{ 2017y / April / 19d, 9h + 57min, 1min },
				{ 2017y / May / 19d, 0h + 33min, 1min },
				{ 2017y / June / 17d, 11h + 33min, 1min },
				{ 2017y / July / 16d, 19h + 26min, 1min },
				{ 2017y / August / 15d, 1h + 15min, 1min },
				{ 2017y / September / 13d, 6h + 25min, 1min },
				{ 2017y / October / 12d, 12h + 25min, 1min },
				{ 2017y / November / 10d, 20h + 37min, 1min },
				{ 2017y / December / 10d, 7h + 51min, 1min },

				// 2018 (delta T 1 min)
				{ 2018y / January / 8d, 22h + 25min, 1min },
				{ 2018y / February / 7d, 15h + 54min, 1min },
				{ 2018y / March / 9d, 11h + 20min, 1min },
				{ 2018y / April / 8d, 7h + 18min, 1min },
				{ 2018y / May / 8d, 2h + 9min, 1min },
				{ 2018y / June / 6d, 18h + 32min, 1min },
				{ 2018y / July / 6d, 7h + 51min, 1min },
				{ 2018y / August / 4d, 18h + 18min, 1min },
				{ 2018y / September / 3d, 2h + 37min, 1min },
				{ 2018y / October / 2d, 9h + 45min, 1min },
				{ 2018y / October / 31d, 16h + 40min, 1min },
				{ 2018y / November / 30d, 0h + 19min, 1min },
				{ 2018y / December / 29d, 9h + 34min, 1min },

				// 2019 (delta T 1 min)
				{ 2019y / January / 27d, 21h + 10min, 1min },
				{ 2019y / February / 26d, 11h + 28min, 1min },
				{ 2019y / March / 28d, 4h + 10min, 1min },
				{ 2019y / April / 26d, 22h + 18min, 1min },
				{ 2019y / May / 26d, 16h + 33min, 1min },
				{ 2019y / June / 25d, 9h + 46min, 1min },
				{ 2019y / July / 25d, 1h + 18min, 1min },
				{ 2019y / August / 23d, 14h + 56min, 1min },
				{ 2019y / September / 22d, 2h + 41min, 1min },
				{ 2019y / October / 21d, 12h + 39min, 1min },
				{ 2019y / November / 19d, 21h + 11min, 1min },
				{ 2019y / December / 19d, 4h + 57min, 1min },

				// 2020 (delta T 1 min)
				{ 2020y / January / 17d, 12h + 58min, 1min },
				{ 2020y / February / 15d, 22h + 17min, 1min },
				{ 2020y / March / 16d, 9h + 34min, 1min },
				{ 2020y / April / 14d, 22h + 56min, 1min },
				{ 2020y / May / 14d, 14h + 3min, 1min },
				{ 2020y / June / 13d, 6h + 24min, 1min },
				{ 2020y / July / 12d, 23h + 29min, 1min },
				{ 2020y / August / 11d, 16h + 45min, 1min },
				{ 2020y / September / 10d, 9h + 26min, 1min },
				{ 2020y / October / 10d, 0h + 39min, 1min },
				{ 2020y / November / 8d, 13h + 46min, 1min },
				{ 2020y / December / 8d, 0h + 37min, 1min },

				// 2021 (delta T 1 min)
				{ 2021y / January / 6d, 9h + 37min, 1min },
				{ 2021y / February / 4d, 17h + 37min, 1min },
				{ 2021y / March / 6d, 1h + 30min, 1min },
				{ 2021y / April / 4d, 10h + 2min, 1min },
				{ 2021y / May / 3d, 19h + 50min, 1min },
				{ 2021y / June / 2d, 7h + 24min, 1min },
				{ 2021y / July / 1d, 21h + 11min, 1min },
				{ 2021y / July / 31d, 13h + 16min, 1min },
				{ 2021y / August / 30d, 7h + 13min, 1min },
				{ 2021y / September / 29d, 1h + 57min, 1min },
				{ 2021y / October / 28d, 20h + 5min, 1min },
				{ 2021y / November / 27d, 12h + 28min, 1min },
				{ 2021y / December / 27d, 2h + 24min, 1min },

				// 2022 (delta T 1 min)
				{ 2022y / January / 25d, 13h + 41min, 1min },
				{ 2022y / February / 23d, 22h + 32min, 1min },
				{ 2022y / March / 25d, 5h + 37min, 1min },
				{ 2022y / April / 23d, 11h + 56min, 1min },
				{ 2022y / May / 22d, 18h + 43min, 1min },
				{ 2022y / June / 21d, 3h + 11min, 1min },
				{ 2022y / July / 20d, 14h + 18min, 1min },
				{ 2022y / August / 19d, 4h + 36min, 1min },
				{ 2022y / September / 17d, 21h + 52min, 1min },
				{ 2022y / October / 17d, 17h + 15min, 1min },
				{ 2022y / November / 16d, 13h + 27min, 1min },
				{ 2022y / December / 16d, 8h + 56min, 1min },

				// 2023 (delta T 1 min)
				{ 2023y / January / 15d, 2h + 10min, 1min },
				{ 2023y / February / 13d, 16h + 1min, 1min },
				{ 2023y / March / 15d, 2h + 8min, 1min },
				{ 2023y / April / 13d, 9h + 11min, 1min },
				{ 2023y / May / 12d, 14h + 28min, 1min },
				{ 2023y / June / 10d, 19h + 31min, 1min },
				{ 2023y / July / 10d, 1h + 48min, 1min },
				{ 2023y / August / 8d, 10h + 28min, 1min },
				{ 2023y / September / 6d, 22h + 21min, 1min },
				{ 2023y / October / 6d, 13h + 48min, 1min },
				{ 2023y / November / 5d, 8h + 37min, 1min },
				{ 2023y / December / 5d, 5h + 49min, 1min },

				// 2024 (delta T 1 min)
				{ 2024y / January / 4d, 3h + 30min, 1min },
				{ 2024y / February / 2d, 23h + 18min, 1min },
				{ 2024y / March / 3d, 15h + 24min, 1min },
				{ 2024y / April / 2d, 3h + 15min, 1min },
				{ 2024y / May / 1d, 11h + 27min, 1min },
				{ 2024y / May / 30d, 17h + 13min, 1min },
				{ 2024y / June / 28d, 21h + 53min, 1min },
				{ 2024y / July / 28d, 2h + 51min, 1min },
				{ 2024y / August / 26d, 9h + 26min, 1min },
				{ 2024y / September / 24d, 18h + 50min, 1min },
				{ 2024y / October / 24d, 8h + 3min, 1min },
				{ 2024y / November / 23d, 1h + 28min, 1min },
				{ 2024y / December / 22d, 22h + 18min, 1min },

				// 2025 (delta T 1 min)
				{ 2025y / January / 21d, 20h + 31min, 1min },
				{ 2025y / February / 20d, 17h + 33min, 1min },
				{ 2025y / March / 22d, 11h + 30min, 1min },
				{ 2025y / April / 21d, 1h + 36min, 1min },
				{ 2025y / May / 20d, 11h + 59min, 1min },
				{ 2025y / June / 18d, 19h + 19min, 1min },
				{ 2025y / July / 18d, 0h + 38min, 1min },
				{ 2025y / August / 16d, 5h + 12min, 1min },
				{ 2025y / September / 14d, 10h + 33min, 1min },
				{ 2025y / October / 13d, 18h + 13min, 1min },
				{ 2025y / November / 12d, 5h + 28min, 1min },
				{ 2025y / December / 11d, 20h + 52min, 1min },

				// 2026 (delta T 1 min)
				{ 2026y / January / 10d, 15h + 48min, 1min },
				{ 2026y / February / 9d, 12h + 43min, 1min },
				{ 2026y / March / 11d, 9h + 39min, 1min },
				{ 2026y / April / 10d, 4h + 52min, 1min },
				{ 2026y / May / 9d, 21h + 10min, 1min },
				{ 2026y / June / 8d, 10h + 0min, 1min },
				{ 2026y / July / 7d, 19h + 29min, 1min },
				{ 2026y / August / 6d, 2h + 21min, 1min },
				{ 2026y / September / 4d, 7h + 51min, 1min },
				{ 2026y / October / 3d, 13h + 25min, 1min },
				{ 2026y / November / 1d, 20h + 28min, 1min },
				{ 2026y / December / 1d, 6h + 9min, 1min },
				{ 2026y / December / 30d, 18h + 59min, 1min },

				// 2027 (delta T 1 min)
				{ 2027y / January / 29d, 10h + 55min, 1min },
				{ 2027y / February / 28d, 5h + 16min, 1min },
				{ 2027y / March / 30d, 0h + 54min, 1min },
				{ 2027y / April / 28d, 20h + 18min, 1min },
				{ 2027y / May / 28d, 13h + 58min, 1min },
				{ 2027y / June / 27d, 4h + 54min, 1min },
				{ 2027y / July / 26d, 16h + 55min, 1min },
				{ 2027y / August / 25d, 2h + 27min, 1min },
				{ 2027y / September / 23d, 10h + 20min, 1min },
				{ 2027y / October / 22d, 17h + 29min, 1min },
				{ 2027y / November / 21d, 0h + 48min, 1min },
				{ 2027y / December / 20d, 9h + 11min, 1min },

				// 2028 (delta T 1 min)
				{ 2028y / January / 18d, 19h + 26min, 1min },
				{ 2028y / February / 17d, 8h + 8min, 1min },
				{ 2028y / March / 17d, 23h + 23min, 1min },
				{ 2028y / April / 16d, 16h + 37min, 1min },
				{ 2028y / May / 16d, 10h + 43min, 1min },
				{ 2028y / June / 15d, 4h + 27min, 1min },
				{ 2028y / July / 14d, 20h + 57min, 1min },
				{ 2028y / August / 13d, 11h + 45min, 1min },
				{ 2028y / September / 12d, 0h + 46min, 1min },
				{ 2028y / October / 11d, 11h + 57min, 1min },
				{ 2028y / November / 9d, 21h + 26min, 1min },
				{ 2028y / December / 9d, 5h + 39min, 1min },

				// 2029 (delta T 1 min)
				{ 2029y / January / 7d, 13h + 26min, 1min },
				{ 2029y / February / 5d, 21h + 52min, 1min },
				{ 2029y / March / 7d, 7h + 52min, 1min },
				{ 2029y / April / 5d, 19h + 51min, 1min },
				{ 2029y / May / 5d, 9h + 48min, 1min },
				{ 2029y / June / 4d, 1h + 19min, 1min },
				{ 2029y / July / 3d, 17h + 58min, 1min },
				{ 2029y / August / 2d, 11h + 15min, 1min },
				{ 2029y / September / 1d, 4h + 33min, 1min },
				{ 2029y / September / 30d, 20h + 57min, 1min },
				{ 2029y / October / 30d, 11h + 32min, 1min },
				{ 2029y / November / 28d, 23h + 48min, 1min },
				{ 2029y / December / 28d, 9h + 49min, 1min },

				// 2030 (delta T 1 min)
				{ 2030y / January / 26d, 18h + 14min, 1min },
				{ 2030y / February / 25d, 1h + 58min, 1min },
				{ 2030y / March / 26d, 9h + 51min, 1min },
				{ 2030y / April / 24d, 18h + 39min, 1min },
				{ 2030y / May / 24d, 4h + 57min, 1min },
				{ 2030y / June / 22d, 17h + 19min, 1min },
				{ 2030y / July / 22d, 8h + 7min, 1min },
				{ 2030y / August / 21d, 1h + 15min, 1min },
				{ 2030y / September / 19d, 19h + 56min, 1min },
				{ 2030y / October / 19d, 14h + 50min, 1min },
				{ 2030y / November / 18d, 8h + 32min, 1min },
				{ 2030y / December / 18d, 0h + 1min, 1min },

				// 2031 (delta T 1 min)
				{ 2031y / January / 16d, 12h + 47min, 1min },
				{ 2031y / February / 14d, 22h + 50min, 1min },
				{ 2031y / March / 16d, 6h + 36min, 1min },
				{ 2031y / April / 14d, 12h + 58min, 1min },
				{ 2031y / May / 13d, 19h + 7min, 1min },
				{ 2031y / June / 12d, 2h + 20min, 1min },
				{ 2031y / July / 11d, 11h + 50min, 1min },
				{ 2031y / August / 10d, 0h + 24min, 1min },
				{ 2031y / September / 8d, 16h + 14min, 1min },
				{ 2031y / October / 8d, 10h + 50min, 1min },
				{ 2031y / November / 7d, 7h + 2min, 1min },
				{ 2031y / December / 7d, 3h + 20min, 1min },

				// 2032 (delta T 1 min)
				{ 2032y / January / 5d, 22h + 4min, 1min },
				{ 2032y / February / 4d, 13h + 49min, 1min },
				{ 2032y / March / 5d, 1h + 47min, 1min },
				{ 2032y / April / 3d, 10h + 10min, 1min },
				{ 2032y / May / 2d, 16h + 2min, 1min },
				{ 2032y / May / 31d, 20h + 51min, 1min },
				{ 2032y / June / 30d, 2h + 12min, 1min },
				{ 2032y / July / 29d, 9h + 25min, 1min },
				{ 2032y / August / 27d, 19h + 33min, 1min },
				{ 2032y / September / 26d, 9h + 12min, 1min },
				{ 2032y / October / 26d, 2h + 29min, 1min },
				{ 2032y / November / 24d, 22h + 48min, 1min },
				{ 2032y / December / 24d, 20h + 39min, 1min },

				// 2033 (delta T 1 min)
				{ 2033y / January / 23d, 17h + 46min, 1min },
				{ 2033y / February / 22d, 11h + 53min, 1min },
				{ 2033y / March / 24d, 1h + 50min, 1min },
				{ 2033y / April / 22d, 11h + 42min, 1min },
				{ 2033y / May / 21d, 18h + 29min, 1min },
				{ 2033y / June / 19d, 23h + 29min, 1min },
				{ 2033y / July / 19d, 4h + 7min, 1min },
				{ 2033y / August / 17d, 9h + 43min, 1min },
				{ 2033y / September / 15d, 17h + 34min, 1min },
				{ 2033y / October / 15d, 4h + 47min, 1min },
				{ 2033y / November / 13d, 20h + 9min, 1min },
				{ 2033y / December / 13d, 15h + 28min, 1min },

				// 2034 (delta T 1 min)
				{ 2034y / January / 12d, 13h + 17min, 1min },
				{ 2034y / February / 11d, 11h + 9min, 1min },
				{ 2034y / March / 13d, 6h + 45min, 1min },
				{ 2034y / April / 11d, 22h + 45min, 1min },
				{ 2034y / May / 11d, 10h + 56min, 1min },
				{ 2034y / June / 9d, 19h + 44min, 1min },
				{ 2034y / July / 9d, 1h + 59min, 1min },
				{ 2034y / August / 7d, 6h + 50min, 1min },
				{ 2034y / September / 5d, 11h + 41min, 1min },
				{ 2034y / October / 4d, 18h + 5min, 1min },
				{ 2034y / November / 3d, 3h + 27min, 1min },
				{ 2034y / December / 2d, 16h + 46min, 1min },

				// 2035 (delta T 1 min)
				{ 2035y / January / 1d, 10h + 1min, 1min },
				{ 2035y / January / 31d, 6h + 2min, 1min },
				{ 2035y / March / 2d, 3h + 1min, 1min },
				{ 2035y / March / 31d, 23h + 6min, 1min },
				{ 2035y / April / 30d, 16h + 54min, 1min },
				{ 2035y / May / 30d, 7h + 31min, 1min },
				{ 2035y / June / 28d, 18h + 43min, 1min },
				{ 2035y / July / 28d, 2h + 55min, 1min },
				{ 2035y / August / 26d, 9h + 8min, 1min },
				{ 2035y / September / 24d, 14h + 39min, 1min },
				{ 2035y / October / 23d, 20h + 57min, 1min },
				{ 2035y / November / 22d, 5h + 16min, 1min },
				{ 2035y / December / 21d, 16h + 29min, 1min },

				// 2036 (delta T 1 min)
				{ 2036y / January / 20d, 6h + 46min, 1min },
				{ 2036y / February / 18d, 23h + 47min, 1min },
				{ 2036y / March / 19d, 18h + 39min, 1min },
				{ 2036y / April / 18d, 14h + 6min, 1min },
				{ 2036y / May / 18d, 8h + 39min, 1min },
				{ 2036y / June / 17d, 1h + 3min, 1min },
				{ 2036y / July / 16d, 14h + 39min, 1min },
				{ 2036y / August / 15d, 1h + 36min, 1min },
				{ 2036y / September / 13d, 10h + 29min, 1min },
				{ 2036y / October / 12d, 18h + 9min, 1min },
				{ 2036y / November / 11d, 1h + 28min, 1min },
				{ 2036y / December / 10d, 9h + 18min, 1min },

				// 2037 (delta T 1 min)
				{ 2037y / January / 8d, 18h + 29min, 1min },
				{ 2037y / February / 7d, 5h + 43min, 1min },
				{ 2037y / March / 8d, 19h + 25min, 1min },
				{ 2037y / April / 7d, 11h + 25min, 1min },
				{ 2037y / May / 7d, 4h + 56min, 1min },
				{ 2037y / June / 5d, 22h + 49min, 1min },
				{ 2037y / July / 5d, 16h + 0min, 1min },
				{ 2037y / August / 4d, 7h + 51min, 1min },
				{ 2037y / September / 2d, 22h + 3min, 1min },
				{ 2037y / October / 2d, 10h + 29min, 1min },
				{ 2037y / October / 31d, 21h + 6min, 1min },
				{ 2037y / November / 30d, 6h + 6min, 1min },
				{ 2037y / December / 29d, 14h + 5min, 1min },

				// 2038 (delta T 1 min)
				{ 2038y / January / 27d, 22h + 0min, 1min },
				{ 2038y / February / 26d, 6h + 56min, 1min },
				{ 2038y / March / 27d, 17h + 36min, 1min },
				{ 2038y / April / 26d, 6h + 15min, 1min },
				{ 2038y / May / 25d, 20h + 43min, 1min },
				{ 2038y / June / 24d, 12h + 39min, 1min },
				{ 2038y / July / 24d, 5h + 40min, 1min },
				{ 2038y / August / 22d, 23h + 12min, 1min },
				{ 2038y / September / 21d, 16h + 27min, 1min },
				{ 2038y / October / 21d, 8h + 23min, 1min },
				{ 2038y / November / 19d, 22h + 10min, 1min },
				{ 2038y / December / 19d, 9h + 29min, 1min },

				// 2039 (delta T 1 min)
				{ 2039y / January / 17d, 18h + 42min, 1min },
				{ 2039y / February / 16d, 2h + 36min, 1min },
				{ 2039y / March / 17d, 10h + 8min, 1min },
				{ 2039y / April / 15d, 18h + 7min, 1min },
				{ 2039y / May / 15d, 3h + 17min, 1min },
				{ 2039y / June / 13d, 14h + 16min, 1min },
				{ 2039y / July / 13d, 3h + 38min, 1min },
				{ 2039y / August / 11d, 19h + 36min, 1min },
				{ 2039y / September / 10d, 13h + 45min, 1min },
				{ 2039y / October / 10d, 8h + 59min, 1min },
				{ 2039y / November / 9d, 3h + 46min, 1min },
				{ 2039y / December / 8d, 20h + 44min, 1min },

				// 2040 (delta T 1 min)
				{ 2040y / January / 7d, 11h + 5min, 1min },
				{ 2040y / February / 5d, 22h + 32min, 1min },
				{ 2040y / March / 6d, 7h + 19min, 1min },
				{ 2040y / April / 4d, 14h + 6min, 1min },
				{ 2040y / May / 3d, 20h + 0min, 1min },
				{ 2040y / June / 2d, 2h + 17min, 1min },
				{ 2040y / July / 1d, 10h + 18min, 1min },
				{ 2040y / July / 30d, 21h + 6min, 1min },
				{ 2040y / August / 29d, 11h + 16min, 1min },
				{ 2040y / September / 28d, 4h + 41min, 1min },
				{ 2040y / October / 28d, 0h + 27min, 1min },
				{ 2040y / November / 26d, 21h + 7min, 1min },
				{ 2040y / December / 26d, 17h + 2min, 1min },

				// 2041 (delta T 1 min)
				{ 2041y / January / 25d, 10h + 33min, 1min },
				{ 2041y / February / 24d, 0h + 29min, 1min },
				{ 2041y / March / 25d, 10h + 32min, 1min },
				{ 2041y / April / 23d, 17h + 24min, 1min },
				{ 2041y / May / 22d, 22h + 26min, 1min },
				{ 2041y / June / 21d, 3h + 12min, 1min },
				{ 2041y / July / 20d, 9h + 13min, 1min },
				{ 2041y / August / 18d, 17h + 43min, 1min },
				{ 2041y / September / 17d, 5h + 33min, 1min },
				{ 2041y / October / 16d, 21h + 5min, 1min },
				{ 2041y / November / 15d, 16h + 6min, 1min },
				{ 2041y / December / 15d, 13h + 32min, 1min },

				// 2042 (delta T 1 min)
				{ 2042y / January / 14d, 11h + 24min, 1min },
				{ 2042y / February / 13d, 7h + 16min, 1min },
				{ 2042y / March / 14d, 23h + 21min, 1min },
				{ 2042y / April / 13d, 11h + 9min, 1min },
				{ 2042y / May / 12d, 19h + 18min, 1min },
				{ 2042y / June / 11d, 1h + 0min, 1min },
				{ 2042y / July / 10d, 5h + 38min, 1min },
				{ 2042y / August / 8d, 10h + 35min, 1min },
				{ 2042y / September / 6d, 17h + 9min, 1min },
				{ 2042y / October / 6d, 2h + 35min, 1min },
				{ 2042y / November / 4d, 15h + 51min, 1min },
				{ 2042y / December / 4d, 9h + 19min, 1min },

				// 2043 (delta T 1 min)
				{ 2043y / January / 3d, 6h + 8min, 1min },
				{ 2043y / February / 2d, 4h + 14min, 1min },
				{ 2043y / March / 4d, 1h + 7min, 1min },
				{ 2043y / April / 2d, 18h + 56min, 1min },
				{ 2043y / May / 2d, 8h + 59min, 1min },
				{ 2043y / May / 31d, 19h + 25min, 1min },
				{ 2043y / June / 30d, 2h + 53min, 1min },
				{ 2043y / July / 29d, 8h + 23min, 1min },
				{ 2043y / August / 27d, 13h + 9min, 1min },
				{ 2043y / September / 25d, 18h + 40min, 1min },
				{ 2043y / October / 25d, 2h + 27min, 1min },
				{ 2043y / November / 23d, 13h + 46min, 1min },
				{ 2043y / December / 23d, 5h + 4min, 1min },

				// 2044 (delta T 1 min)
				{ 2044y / January / 21d, 23h + 47min, 1min },
				{ 2044y / February / 20d, 20h + 20min, 1min },
				{ 2044y / March / 21d, 16h + 52min, 1min },
				{ 2044y / April / 20d, 11h + 48min, 1min },
				{ 2044y / May / 20d, 4h + 2min, 1min },
				{ 2044y / June / 18d, 17h + 0min, 1min },
				{ 2044y / July / 18d, 2h + 47min, 1min },
				{ 2044y / August / 16d, 10h + 3min, 1min },
				{ 2044y / September / 14d, 15h + 58min, 1min },
				{ 2044y / October / 13d, 21h + 52min, 1min },
				{ 2044y / November / 12d, 5h + 9min, 1min },
				{ 2044y / December / 11d, 14h + 52min, 1min },

				// 2045 (delta T 1 min)
				{ 2045y / January / 10d, 3h + 32min, 1min },
				{ 2045y / February / 8d, 19h + 3min, 1min },
				{ 2045y / March / 10d, 12h + 50min, 1min },
				{ 2045y / April / 9d, 7h + 52min, 1min },
				{ 2045y / May / 9d, 2h + 51min, 1min },
				{ 2045y / June / 7d, 20h + 23min, 1min },
				{ 2045y / July / 7d, 11h + 31min, 1min },
				{ 2045y / August / 5d, 23h + 57min, 1min },
				{ 2045y / September / 4d, 10h + 3min, 1min },
				{ 2045y / October / 3d, 18h + 31min, 1min },
				{ 2045y / November / 2d, 2h + 9min, 1min },
				{ 2045y / December / 1d, 9h + 46min, 1min },
				{ 2045y / December / 30d, 18h + 11min, 1min },

				// 2046 (delta T 1 min)
				{ 2046y / January / 29d, 4h + 11min, 1min },
				{ 2046y / February / 27d, 16h + 23min, 1min },
				{ 2046y / March / 29d, 6h + 57min, 1min },
				{ 2046y / April / 27d, 23h + 30min, 1min },
				{ 2046y / May / 27d, 17h + 6min, 1min },
				{ 2046y / June / 26d, 10h + 40min, 1min },
				{ 2046y / July / 26d, 3h + 19min, 1min },
				{ 2046y / August / 24d, 18h + 36min, 1min },
				{ 2046y / September / 23d, 8h + 16min, 1min },
				{ 2046y / October / 22d, 20h + 7min, 1min },
				{ 2046y / November / 21d, 6h + 10min, 1min },
				{ 2046y / December / 20d, 14h + 43min, 1min },

				// 2047 (delta T 2 min)
				{ 2047y / January / 18d, 22h + 32min, 2min },
				{ 2047y / February / 17d, 6h + 42min, 2min },
				{ 2047y / March / 18d, 16h + 11min, 2min },
				{ 2047y / April / 17d, 3h + 30min, 2min },
				{ 2047y / May / 16d, 16h + 46min, 2min },
				{ 2047y / June / 15d, 7h + 45min, 2min },
				{ 2047y / July / 15d, 0h + 9min, 2min },
				{ 2047y / August / 13d, 17h + 34min, 2min },
				{ 2047y / September / 12d, 11h + 18min, 2min },
				{ 2047y / October / 12d, 4h + 22min, 2min },
				{ 2047y / November / 10d, 19h + 39min, 2min },
				{ 2047y / December / 10d, 8h + 29min, 2min },

				// 2048 (delta T 2 min)
				{ 2048y / January / 8d, 18h + 49min, 2min },
				{ 2048y / February / 7d, 3h + 16min, 2min },
				{ 2048y / March / 7d, 10h + 45min, 2min },
				{ 2048y / April / 5d, 18h + 10min, 2min },
				{ 2048y / May / 5d, 2h + 22min, 2min },
				{ 2048y / June / 3d, 12h + 5min, 2min },
				{ 2048y / July / 2d, 23h + 58min, 2min },
				{ 2048y / August / 1d, 14h + 30min, 2min },
				{ 2048y / August / 31d, 7h + 42min, 2min },
				{ 2048y / September / 30d, 2h + 45min, 2min },
				{ 2048y / October / 29d, 22h + 15min, 2min },
				{ 2048y / November / 28d, 16h + 34min, 2min },
				{ 2048y / December / 28d, 8h + 31min, 2min },

				// 2049 (delta T 2 min)
				{ 2049y / January / 26d, 21h + 33min, 2min },
				{ 2049y / February / 25d, 7h + 36min, 2min },
				{ 2049y / March / 26d, 15h + 10min, 2min },
				{ 2049y / April / 24d, 21h + 11min, 2min },
				{ 2049y / May / 24d, 2h + 54min, 2min },
				{ 2049y / June / 22d, 9h + 41min, 2min },
				{ 2049y / July / 21d, 18h + 48min, 2min },
				{ 2049y / August / 20d, 7h + 10min, 2min },
				{ 2049y / September / 18d, 23h + 3min, 2min },
				{ 2049y / October / 18d, 17h + 55min, 2min },
				{ 2049y / November / 17d, 14h + 32min, 2min },
				{ 2049y / December / 17d, 11h + 15min, 2min },

				// 2050 (delta T 2 min)
				{ 2050y / January / 16d, 6h + 17min, 2min },
				{ 2050y / February / 14d, 22h + 10min, 2min },
				{ 2050y / March / 16d, 10h + 8min, 2min },
				{ 2050y / April / 14d, 18h + 24min, 2min },
				{ 2050y / May / 14d, 0h + 4min, 2min },
				{ 2050y / June / 12d, 4h + 39min, 2min },
				{ 2050y / July / 11d, 9h + 46min, 2min },
				{ 2050y / August / 9d, 16h + 48min, 2min },
				{ 2050y / September / 8d, 2h + 51min, 2min },
				{ 2050y / October / 7d, 16h + 32min, 2min },
				{ 2050y / November / 6d, 9h + 57min, 2min },
				{ 2050y / December / 6d, 6h + 27min, 2min },

				// 2051 (delta T 2 min)
				{ 2051y / January / 5d, 4h + 29min, 2min },
				{ 2051y / February / 4d, 1h + 40min, 2min },
				{ 2051y / March / 5d, 19h + 47min, 2min },
				{ 2051y / April / 4d, 9h + 41min, 2min },
				{ 2051y / May / 3d, 19h + 30min, 2min },
				{ 2051y / June / 2d, 2h + 15min, 2min },
				{ 2051y / July / 1d, 7h + 15min, 2min },
				{ 2051y / July / 30d, 11h + 52min, 2min },
				{ 2051y / August / 28d, 17h + 29min, 2min },
				{ 2051y / September / 27d, 1h + 22min, 2min },
				{ 2051y / October / 26d, 12h + 39min, 2min },
				{ 2051y / November / 25d, 4h + 2min, 2min },
				{ 2051y / December / 24d, 23h + 21min, 2min },

				// 2052 (delta T 2 min)
				{ 2052y / January / 23d, 21h + 3min, 2min },
				{ 2052y / February / 22d, 18h + 44min, 2min },
				{ 2052y / March / 23d, 14h + 9min, 2min },
				{ 2052y / April / 22d, 6h + 3min, 2min },
				{ 2052y / May / 21d, 18h + 15min, 2min },
				{ 2052y / June / 20d, 3h + 10min, 2min },
				{ 2052y / July / 19d, 9h + 37min, 2min },
				{ 2052y / August / 17d, 14h + 43min, 2min },
				{ 2052y / September / 15d, 19h + 48min, 2min },
				{ 2052y / October / 15d, 2h + 22min, 2min },
				{ 2052y / November / 13d, 11h + 50min, 2min },
				{ 2052y / December / 13d, 1h + 7min, 2min },

				// 2053 (delta T 2 min)
				{ 2053y / January / 11d, 18h + 9min, 2min },
				{ 2053y / February / 10d, 13h + 49min, 2min },
				{ 2053y / March / 12d, 10h + 21min, 2min },
				{ 2053y / April / 11d, 6h + 4min, 2min },
				{ 2053y / May / 10d, 23h + 40min, 2min },
				{ 2053y / June / 9d, 14h + 19min, 2min },
				{ 2053y / July / 9d, 1h + 47min, 2min },
				{ 2053y / August / 7d, 10h + 25min, 2min },
				{ 2053y / September / 5d, 17h + 5min, 2min },
				{ 2053y / October / 4d, 23h + 1min, 2min },
				{ 2053y / November / 3d, 5h + 37min, 2min },
				{ 2053y / December / 2d, 14h + 4min, 2min },

				// 2054 (delta T 2 min)
				{ 2054y / January / 1d, 1h + 11min, 2min },
				{ 2054y / January / 30d, 15h + 8min, 2min },
				{ 2054y / March / 1d, 7h + 36min, 2min },
				{ 2054y / March / 31d, 1h + 50min, 2min },
				{ 2054y / April / 29d, 20h + 46min, 2min },
				{ 2054y / May / 29d, 15h + 3min, 2min },
				{ 2054y / June / 28d, 7h + 30min, 2min },
				{ 2054y / July / 27d, 21h + 28min, 2min },
				{ 2054y / August / 26d, 8h + 56min, 2min },
				{ 2054y / September / 24d, 18h + 26min, 2min },
				{ 2054y / October / 24d, 2h + 39min, 2min },
				{ 2054y / November / 22d, 10h + 22min, 2min },
				{ 2054y / December / 21d, 18h + 22min, 2min },

				// 2055 (delta T 2 min)
				{ 2055y / January / 20d, 3h + 24min, 2min },
				{ 2055y / February / 18d, 14h + 14min, 2min },
				{ 2055y / March / 20d, 3h + 18min, 2min },
				{ 2055y / April / 18d, 18h + 35min, 2min },
				{ 2055y / May / 18d, 11h + 30min, 2min },
				{ 2055y / June / 17d, 5h + 2min, 2min },
				{ 2055y / July / 16d, 22h + 15min, 2min },
				{ 2055y / August / 15d, 14h + 26min, 2min },
				{ 2055y / September / 14d, 5h + 14min, 2min },
				{ 2055y / October / 13d, 18h + 22min, 2min },
				{ 2055y / November / 12d, 5h + 38min, 2min },
				{ 2055y / December / 11d, 15h + 5min, 2min },

				// 2056 (delta T 2 min)
				{ 2056y / January / 9d, 23h + 13min, 2min },
				{ 2056y / February / 8d, 7h + 1min, 2min },
				{ 2056y / March / 8d, 15h + 31min, 2min },
				{ 2056y / April / 7d, 1h + 33min, 2min },
				{ 2056y / May / 6d, 13h + 30min, 2min },
				{ 2056y / June / 5d, 3h + 21min, 2min },
				{ 2056y / July / 4d, 18h + 55min, 2min },
				{ 2056y / August / 3d, 11h + 52min, 2min },
				{ 2056y / September / 2d, 5h + 43min, 2min },
				{ 2056y / October / 1d, 23h + 33min, 2min },
				{ 2056y / October / 31d, 16h + 12min, 2min },
				{ 2056y / November / 30d, 6h + 37min, 2min },
				{ 2056y / December / 29d, 18h + 22min, 2min },

				// 2057 (delta T 2 min)
				{ 2057y / January / 28d, 3h + 44min, 2min },
				{ 2057y / February / 26d, 11h + 30min, 2min },
				{ 2057y / March / 27d, 18h + 39min, 2min },
				{ 2057y / April / 26d, 2h + 6min, 2min },
				{ 2057y / May / 25d, 10h + 40min, 2min },
				{ 2057y / June / 23d, 21h + 8min, 2min },
				{ 2057y / July / 23d, 10h + 9min, 2min },
				{ 2057y / August / 22d, 2h + 2min, 2min },
				{ 2057y / September / 20d, 20h + 25min, 2min },
				{ 2057y / October / 20d, 16h + 9min, 2min },
				{ 2057y / November / 19d, 11h + 31min, 2min },
				{ 2057y / December / 19d, 5h + 2min, 2min },

				// 2058 (delta T 2 min)
				{ 2058y / January / 17d, 19h + 43min, 2min },
				{ 2058y / February / 16d, 7h + 16min, 2min },
				{ 2058y / March / 17d, 15h + 56min, 2min },
				{ 2058y / April / 15d, 22h + 27min, 2min },
				{ 2058y / May / 15d, 3h + 58min, 2min },
				{ 2058y / June / 13d, 9h + 50min, 2min },
				{ 2058y / July / 12d, 17h + 28min, 2min },
				{ 2058y / August / 11d, 4h + 0min, 2min },
				{ 2058y / September / 9d, 18h + 7min, 2min },
				{ 2058y / October / 9d, 11h + 41min, 2min },
				{ 2058y / November / 8d, 7h + 47min, 2min },
				{ 2058y / December / 8d, 4h + 51min, 2min },

				// 2059 (delta T 2 min)
				{ 2059y / January / 7d, 1h + 6min, 2min },
				{ 2059y / February / 5d, 18h + 49min, 2min },
				{ 2059y / March / 7d, 8h + 47min, 2min },
				{ 2059y / April / 5d, 18h + 46min, 2min },
				{ 2059y / May / 5d, 1h + 29min, 2min },
				{ 2059y / June / 3d, 6h + 20min, 2min },
				{ 2059y / July / 2d, 10h + 53min, 2min },
				{ 2059y / July / 31d, 16h + 43min, 2min },
				{ 2059y / August / 30d, 1h + 5min, 2min },
				{ 2059y / September / 28d, 12h + 54min, 2min },
				{ 2059y / October / 28d, 4h + 31min, 2min },
				{ 2059y / November / 26d, 23h + 42min, 2min },
				{ 2059y / December / 26d, 21h + 17min, 2min },

				// 2060 (delta T 2 min)
				{ 2060y / January / 25d, 19h + 14min, 2min },
				{ 2060y / February / 24d, 15h + 6min, 2min },
				{ 2060y / March / 25d, 7h + 8min, 2min },
				{ 2060y / April / 23d, 18h + 53min, 2min },
				{ 2060y / May / 23d, 3h + 1min, 2min },
				{ 2060y / June / 21d, 8h + 44min, 2min },
				{ 2060y / July / 20d, 13h + 24min, 2min },
				{ 2060y / August / 18d, 18h + 23min, 2min },
				{ 2060y / September / 17d, 1h + 0min, 2min },
				{ 2060y / October / 16d, 10h + 30min, 2min },
				{ 2060y / November / 14d, 23h + 48min, 2min },
				{ 2060y / December / 14d, 17h + 15min, 2min },

				// 2061 (delta T 2 min)
				{ 2061y / January / 13d, 13h + 57min, 2min },
				{ 2061y / February / 12d, 11h + 52min, 2min },
				{ 2061y / March / 14d, 8h + 31min, 2min },
				{ 2061y / April / 13d, 2h + 10min, 2min },
				{ 2061y / May / 12d, 16h + 10min, 2min },
				{ 2061y / June / 11d, 2h + 42min, 2min },
				{ 2061y / July / 10d, 10h + 23min, 2min },
				{ 2061y / August / 8d, 16h + 9min, 2min },
				{ 2061y / September / 6d, 21h + 12min, 2min },
				{ 2061y / October / 6d, 2h + 57min, 2min },
				{ 2061y / November / 4d, 10h + 53min, 2min },
				{ 2061y / December / 3d, 22h + 12min, 2min },

				// 2062 (delta T 2 min)
				{ 2062y / January / 2d, 13h + 21min, 2min },
				{ 2062y / February / 1d, 7h + 43min, 2min },
				{ 2062y / March / 3d, 3h + 49min, 2min },
				{ 2062y / April / 1d, 23h + 55min, 2min },
				{ 2062y / May / 1d, 18h + 33min, 2min },
				{ 2062y / May / 31d, 10h + 44min, 2min },
				{ 2062y / June / 29d, 23h + 54min, 2min },
				{ 2062y / July / 29d, 10h + 4min, 2min },
				{ 2062y / August / 27d, 17h + 49min, 2min },
				{ 2062y / September / 26d, 0h + 11min, 2min },
				{ 2062y / October / 25d, 6h + 28min, 2min },
				{ 2062y / November / 23d, 13h + 58min, 2min },
				{ 2062y / December / 22d, 23h + 40min, 2min },

				// 2063 (delta T 2 min)
				{ 2063y / January / 21d, 12h + 5min, 2min },
				{ 2063y / February / 20d, 3h + 7min, 2min },
				{ 2063y / March / 21d, 20h + 16min, 2min },
				{ 2063y / April / 20d, 14h + 42min, 2min },
				{ 2063y / May / 20d, 9h + 16min, 2min },
				{ 2063y / June / 19d, 2h + 43min, 2min },
				{ 2063y / July / 18d, 18h + 5min, 2min },
				{ 2063y / August / 17d, 7h + 1min, 2min },
				{ 2063y / September / 15d, 17h + 44min, 2min },
				{ 2063y / October / 15d, 2h + 49min, 2min },
				{ 2063y / November / 13d, 10h + 56min, 2min },
				{ 2063y / December / 12d, 18h + 49min, 2min },

				// 2064 (delta T 2 min)
				{ 2064y / January / 11d, 3h + 14min, 2min },
				{ 2064y / February / 9d, 12h + 55min, 2min },
				{ 2064y / March / 10d, 0h + 33min, 2min },
				{ 2064y / April / 8d, 14h + 25min, 2min },
				{ 2064y / May / 8d, 6h + 16min, 2min },
				{ 2064y / June / 6d, 23h + 23min, 2min },
				{ 2064y / July / 6d, 16h + 48min, 2min },
				{ 2064y / August / 5d, 9h + 41min, 2min },
				{ 2064y / September / 4d, 1h + 29min, 2min },
				{ 2064y / October / 3d, 15h + 50min, 2min },
				{ 2064y / November / 2d, 4h + 24min, 2min },
				{ 2064y / December / 1d, 15h + 0min, 2min },
				{ 2064y / December / 30d, 23h + 50min, 2min },

				// 2065 (delta T 2 min)
				{ 2065y / January / 29d, 7h + 38min, 2min },
				{ 2065y / February / 27d, 15h + 29min, 2min },
				{ 2065y / March / 29d, 0h + 24min, 2min },
				{ 2065y / April / 27d, 11h + 2min, 2min },
				{ 2065y / May / 26d, 23h + 38min, 2min },
				{ 2065y / June / 25d, 14h + 8min, 2min },
				{ 2065y / July / 25d, 6h + 22min, 2min },
				{ 2065y / August / 23d, 23h + 56min, 2min },
				{ 2065y / September / 22d, 18h + 9min, 2min },
				{ 2065y / October / 22d, 11h + 53min, 2min },
				{ 2065y / November / 21d, 3h + 51min, 2min },
				{ 2065y / December / 20d, 17h + 12min, 2min },

				// 2066 (delta T 2 min)
				{ 2066y / January / 19d, 3h + 48min, 2min },
				{ 2066y / February / 17d, 12h + 14min, 2min },
				{ 2066y / March / 18d, 19h + 25min, 2min },
				{ 2066y / April / 17d, 2h + 23min, 2min },
				{ 2066y / May / 16d, 10h + 1min, 2min },
				{ 2066y / June / 14d, 19h + 10min, 2min },
				{ 2066y / July / 14d, 6h + 38min, 2min },
				{ 2066y / August / 12d, 20h + 59min, 2min },
				{ 2066y / September / 11d, 14h + 16min, 2min },
				{ 2066y / October / 11d, 9h + 43min, 2min },
				{ 2066y / November / 10d, 5h + 45min, 2min },
				{ 2066y / December / 10d, 0h + 38min, 2min },

				// 2067 (delta T 2 min)
				{ 2067y / January / 8d, 17h + 1min, 2min },
				{ 2067y / February / 7d, 6h + 14min, 2min },
				{ 2067y / March / 8d, 16h + 16min, 2min },
				{ 2067y / April / 6d, 23h + 37min, 2min },
				{ 2067y / May / 6d, 5h + 19min, 2min },
				{ 2067y / June / 4d, 10h + 38min, 2min },
				{ 2067y / July / 3d, 17h + 2min, 2min },
				{ 2067y / August / 2d, 1h + 51min, 2min },
				{ 2067y / August / 31d, 14h + 4min, 2min },
				{ 2067y / September / 30d, 6h + 1min, 2min },
				{ 2067y / October / 30d, 1h + 8min, 2min },
				{ 2067y / November / 28d, 22h + 6min, 2min },
				{ 2067y / December / 28d, 19h + 10min, 2min },

				// 2068 (delta T 2 min)
				{ 2068y / January / 27d, 14h + 27min, 2min },
				{ 2068y / February / 26d, 6h + 25min, 2min },
				{ 2068y / March / 26d, 18h + 20min, 2min },
				{ 2068y / April / 25d, 2h + 30min, 2min },
				{ 2068y / May / 24d, 8h + 0min, 2min },
				{ 2068y / June / 22d, 12h + 25min, 2min },
				{ 2068y / July / 21d, 17h + 22min, 2min },
				{ 2068y / August / 20d, 0h + 16min, 2min },
				{ 2068y / September / 18d, 10h + 16min, 2min },
				{ 2068y / October / 18d, 0h + 0min, 2min },
				{ 2068y / November / 16d, 17h + 33min, 2min },
				{ 2068y / December / 16d, 14h + 11min, 2min },

				// 2069 (delta T 2 min)
				{ 2069y / January / 15d, 12h + 16min, 2min },
				{ 2069y / February / 14d, 9h + 27min, 2min },
				{ 2069y / March / 16d, 3h + 31min, 2min },
				{ 2069y / April / 14d, 17h + 21min, 2min },
				{ 2069y / May / 14d, 3h + 10min, 2min },
				{ 2069y / June / 12d, 9h + 56min, 2min },
				{ 2069y / July / 11d, 14h + 59min, 2min },
				{ 2069y / August / 9d, 19h + 41min, 2min },
				{ 2069y / September / 8d, 1h + 22min, 2min },
				{ 2069y / October / 7d, 9h + 20min, 2min },
				{ 2069y / November / 5d, 20h + 40min, 2min },
				{ 2069y / December / 5d, 12h + 3min, 2min },

				// 2070 (delta T 2 min)
				{ 2070y / January / 4d, 7h + 16min, 2min },
				{ 2070y / February / 3d, 4h + 46min, 2min },
				{ 2070y / March / 5d, 2h + 11min, 2min },
				{ 2070y / April / 3d, 21h + 23min, 2min },
				{ 2070y / May / 3d, 13h + 11min, 2min },
				{ 2070y / June / 2d, 1h + 26min, 2min },
				{ 2070y / July / 1d, 10h + 33min, 2min },
				{ 2070y / July / 30d, 17h + 17min, 2min },
				{ 2070y / August / 28d, 22h + 41min, 2min },
				{ 2070y / September / 27d, 4h + 2min, 2min },
				{ 2070y / October / 26d, 10h + 47min, 2min },
				{ 2070y / November / 24d, 20h + 20min, 2min },
				{ 2070y / December / 24d, 9h + 31min, 2min },

				// 2071 (delta T 2 min)
				{ 2071y / January / 23d, 2h + 16min, 2min },
				{ 2071y / February / 21d, 21h + 29min, 2min },
				{ 2071y / March / 23d, 17h + 32min, 2min },
				{ 2071y / April / 22d, 12h + 52min, 2min },
				{ 2071y / May / 22d, 6h + 18min, 2min },
				{ 2071y / June / 20d, 21h + 4min, 2min },
				{ 2071y / July / 20d, 8h + 52min, 2min },
				{ 2071y / August / 18d, 17h + 57min, 2min },
				{ 2071y / September / 17d, 1h + 7min, 2min },
				{ 2071y / October / 16d, 7h + 30min, 2min },
				{ 2071y / November / 14d, 14h + 24min, 2min },
				{ 2071y / December / 13d, 22h + 57min, 2min },

				// 2072 (delta T 2 min)
				{ 2072y / January / 12d, 9h + 54min, 2min },
				{ 2072y / February / 10d, 23h + 27min, 2min },
				{ 2072y / March / 11d, 15h + 18min, 2min },
				{ 2072y / April / 10d, 8h + 53min, 2min },
				{ 2072y / May / 10d, 3h + 17min, 2min },
				{ 2072y / June / 8d, 21h + 20min, 2min },
				{ 2072y / July / 8d, 13h + 53min, 2min },
				{ 2072y / August / 7d, 4h + 15min, 2min },
				{ 2072y / September / 5d, 16h + 19min, 2min },
				{ 2072y / October / 5d, 2h + 28min, 2min },
				{ 2072y / November / 3d, 11h + 16min, 2min },
				{ 2072y / December / 2d, 19h + 22min, 2min },

				// 2073 (delta T 2 min)
				{ 2073y / January / 1d, 3h + 27min, 2min },
				{ 2073y / January / 30d, 12h + 18min, 2min },
				{ 2073y / February / 28d, 22h + 40min, 2min },
				{ 2073y / March / 30d, 11h + 4min, 2min },
				{ 2073y / April / 29d, 1h + 38min, 2min },
				{ 2073y / May / 28d, 17h + 57min, 2min },
				{ 2073y / June / 27d, 11h + 12min, 2min },
				{ 2073y / July / 27d, 4h + 29min, 2min },
				{ 2073y / August / 25d, 21h + 5min, 2min },
				{ 2073y / September / 24d, 12h + 32min, 2min },
				{ 2073y / October / 24d, 2h + 22min, 2min },
				{ 2073y / November / 22d, 14h + 15min, 2min },
				{ 2073y / December / 22d, 0h + 6min, 2min },

				// 2074 (delta T 2 min)
				{ 2074y / January / 20d, 8h + 20min, 2min },
				{ 2074y / February / 18d, 15h + 55min, 2min },
				{ 2074y / March / 19d, 23h + 58min, 2min },
				{ 2074y / April / 18d, 9h + 22min, 2min },
				{ 2074y / May / 17d, 20h + 39min, 2min },
				{ 2074y / June / 16d, 9h + 57min, 2min },
				{ 2074y / July / 16d, 1h + 11min, 2min },
				{ 2074y / August / 14d, 18h + 10min, 2min },
				{ 2074y / September / 13d, 12h + 21min, 2min },
				{ 2074y / October / 13d, 6h + 47min, 2min },
				{ 2074y / November / 12d, 0h + 7min, 2min },
				{ 2074y / December / 11d, 15h + 8min, 2min },

				// 2075 (delta T 2 min)
				{ 2075y / January / 10d, 3h + 14min, 2min },
				{ 2075y / February / 8d, 12h + 41min, 2min },
				{ 2075y / March / 9d, 20h + 17min, 2min },
				{ 2075y / April / 8d, 3h + 3min, 2min },
				{ 2075y / May / 7d, 9h + 59min, 2min },
				{ 2075y / June / 5d, 18h + 0min, 2min },
				{ 2075y / July / 5d, 4h + 0min, 2min },
				{ 2075y / August / 3d, 16h + 43min, 2min },
				{ 2075y / September / 2d, 8h + 34min, 2min },
				{ 2075y / October / 2d, 3h + 13min, 2min },
				{ 2075y / October / 31d, 23h + 26min, 2min },
				{ 2075y / November / 30d, 19h + 22min, 2min },
				{ 2075y / December / 30d, 13h + 20min, 2min },

				// 2076 (delta T 2 min)
				{ 2076y / January / 29d, 4h + 17min, 2min },
				{ 2076y / February / 27d, 15h + 54min, 2min },
				{ 2076y / March / 28d, 0h + 26min, 2min },
				{ 2076y / April / 26d, 6h + 41min, 2min },
				{ 2076y / May / 25d, 11h + 51min, 2min },
				{ 2076y / June / 23d, 17h + 21min, 2min },
				{ 2076y / July / 23d, 0h + 40min, 2min },
				{ 2076y / August / 21d, 11h + 0min, 2min },
				{ 2076y / September / 20d, 1h + 6min, 2min },
				{ 2076y / October / 19d, 18h + 51min, 2min },
				{ 2076y / November / 18d, 15h + 15min, 2min },
				{ 2076y / December / 18d, 12h + 39min, 2min },

				// 2077 (delta T 3 min)
				{ 2077y / January / 17d, 9h + 9min, 3min },
				{ 2077y / February / 16d, 2h + 58min, 3min },
				{ 2077y / March / 17d, 16h + 56min, 3min },
				{ 2077y / April / 16d, 2h + 50min, 3min },
				{ 2077y / May / 15d, 9h + 26min, 3min },
				{ 2077y / June / 13d, 14h + 8min, 3min },
				{ 2077y / July / 12d, 18h + 33min, 3min },
				{ 2077y / August / 11d, 0h + 16min, 3min },
				{ 2077y / September / 9d, 8h + 36min, 3min },
				{ 2077y / October / 8d, 20h + 26min, 3min },
				{ 2077y / November / 7d, 12h + 9min, 3min },
				{ 2077y / December / 7d, 7h + 25min, 3min },

				// 2078 (delta T 3 min)
				{ 2078y / January / 6d, 5h + 4min, 3min },
				{ 2078y / February / 5d, 3h + 0min, 3min },
				{ 2078y / March / 6d, 22h + 47min, 3min },
				{ 2078y / April / 5d, 14h + 45min, 3min },
				{ 2078y / May / 5d, 2h + 29min, 3min },
				{ 2078y / June / 3d, 10h + 38min, 3min },
				{ 2078y / July / 2d, 16h + 25min, 3min },
				{ 2078y / July / 31d, 21h + 11min, 3min },
				{ 2078y / August / 30d, 2h + 16min, 3min },
				{ 2078y / September / 28d, 9h + 0min, 3min },
				{ 2078y / October / 27d, 18h + 34min, 3min },
				{ 2078y / November / 26d, 7h + 54min, 3min },
				{ 2078y / December / 26d, 1h + 16min, 3min },

				// 2079 (delta T 3 min)
				{ 2079y / January / 24d, 21h + 46min, 3min },
				{ 2079y / February / 23d, 19h + 23min, 3min },
				{ 2079y / March / 25d, 15h + 46min, 3min },
				{ 2079y / April / 24d, 9h + 15min, 3min },
				{ 2079y / May / 23d, 23h + 15min, 3min },
				{ 2079y / June / 22d, 9h + 56min, 3min },
				{ 2079y / July / 21d, 17h + 54min, 3min },
				{ 2079y / August / 20d, 0h + 0min, 3min },
				{ 2079y / September / 18d, 5h + 22min, 3min },
				{ 2079y / October / 17d, 11h + 22min, 3min },
				{ 2079y / November / 15d, 19h + 26min, 3min },
				{ 2079y / December / 15d, 6h + 43min, 3min },

				// 2080 (delta T 3 min)
				{ 2080y / January / 13d, 21h + 40min, 3min },
				{ 2080y / February / 12d, 15h + 37min, 3min },
				{ 2080y / March / 13d, 11h + 12min, 3min },
				{ 2080y / April / 12d, 6h + 49min, 3min },
				{ 2080y / May / 12d, 1h + 11min, 3min },
				{ 2080y / June / 10d, 17h + 20min, 3min },
				{ 2080y / July / 10d, 6h + 45min, 3min },
				{ 2080y / August / 8d, 17h + 21min, 3min },
				{ 2080y / September / 7d, 1h + 37min, 3min },
				{ 2080y / October / 6d, 8h + 30min, 3min },
				{ 2080y / November / 4d, 15h + 10min, 3min },
				{ 2080y / December / 3d, 22h + 52min, 3min },

				// 2081 (delta T 3 min)
				{ 2081y / January / 2d, 8h + 32min, 3min },
				{ 2081y / January / 31d, 20h + 37min, 3min },
				{ 2081y / March / 2d, 11h + 6min, 3min },
				{ 2081y / April / 1d, 3h + 35min, 3min },
				{ 2081y / April / 30d, 21h + 24min, 3min },
				{ 2081y / May / 30d, 15h + 35min, 3min },
				{ 2081y / June / 29d, 9h + 0min, 3min },
				{ 2081y / July / 29d, 0h + 39min, 3min },
				{ 2081y / August / 27d, 14h + 8min, 3min },
				{ 2081y / September / 26d, 1h + 30min, 3min },
				{ 2081y / October / 25d, 11h + 13min, 3min },
				{ 2081y / November / 23d, 19h + 49min, 3min },
				{ 2081y / December / 23d, 3h + 55min, 3min },

				// 2082 (delta T 3 min)
				{ 2082y / January / 21d, 12h + 15min, 3min },
				{ 2082y / February / 19d, 21h + 35min, 3min },
				{ 2082y / March / 21d, 8h + 37min, 3min },
				{ 2082y / April / 19d, 21h + 46min, 3min },
				{ 2082y / May / 19d, 12h + 58min, 3min },
				{ 2082y / June / 18d, 5h + 39min, 3min },
				{ 2082y / July / 17d, 22h + 58min, 3min },
				{ 2082y / August / 16d, 16h + 7min, 3min },
				{ 2082y / September / 15d, 8h + 29min, 3min },
				{ 2082y / October / 14d, 23h + 32min, 3min },
				{ 2082y / November / 13d, 12h + 46min, 3min },
				{ 2082y / December / 12d, 23h + 51min, 3min },

				// 2083 (delta T 3 min)
				{ 2083y / January / 11d, 8h + 55min, 3min },
				{ 2083y / February / 9d, 16h + 39min, 3min },
				{ 2083y / March / 11d, 0h + 10min, 3min },
				{ 2083y / April / 9d, 8h + 31min, 3min },
				{ 2083y / May / 8d, 18h + 30min, 3min },
				{ 2083y / June / 7d, 6h + 29min, 3min },
				{ 2083y / July / 6d, 20h + 33min, 3min },
				{ 2083y / August / 5d, 12h + 38min, 3min },
				{ 2083y / September / 4d, 6h + 24min, 3min },
				{ 2083y / October / 4d, 1h + 7min, 3min },
				{ 2083y / November / 2d, 19h + 30min, 3min },
				{ 2083y / December / 2d, 12h + 6min, 3min },

				// 2084 (delta T 3 min)
				{ 2084y / January / 1d, 1h + 54min, 3min },
				{ 2084y / January / 30d, 12h + 42min, 3min },
				{ 2084y / February / 28d, 21h + 4min, 3min },
				{ 2084y / March / 29d, 3h + 58min, 3min },
				{ 2084y / April / 27d, 10h + 29min, 3min },
				{ 2084y / May / 26d, 17h + 35min, 3min },
				{ 2084y / June / 25d, 2h + 15min, 3min },
				{ 2084y / July / 24d, 13h + 22min, 3min },
				{ 2084y / August / 23d, 3h + 34min, 3min },
				{ 2084y / September / 21d, 20h + 59min, 3min },
				{ 2084y / October / 21d, 16h + 49min, 3min },
				{ 2084y / November / 20d, 13h + 23min, 3min },
				{ 2084y / December / 20d, 8h + 44min, 3min },

				// 2085 (delta T 3 min)
				{ 2085y / January / 19d, 1h + 26min, 3min },
				{ 2085y / February / 17d, 14h + 47min, 3min },
				{ 2085y / March / 19d, 0h + 45min, 3min },
				{ 2085y / April / 17d, 7h + 54min, 3min },
				{ 2085y / May / 16d, 13h + 18min, 3min },
				{ 2085y / June / 14d, 18h + 19min, 3min },
				{ 2085y / July / 14d, 0h + 24min, 3min },
				{ 2085y / August / 12d, 9h + 0min, 3min },
				{ 2085y / September / 10d, 21h + 7min, 3min },
				{ 2085y / October / 10d, 13h + 9min, 3min },
				{ 2085y / November / 9d, 8h + 31min, 3min },
				{ 2085y / December / 9d, 5h + 47min, 3min },

				// 2086 (delta T 3 min)
				{ 2086y / January / 8d, 3h + 6min, 3min },
				{ 2086y / February / 6d, 22h + 30min, 3min },
				{ 2086y / March / 8d, 14h + 30min, 3min },
				{ 2086y / April / 7d, 2h + 22min, 3min },
				{ 2086y / May / 6d, 10h + 26min, 3min },
				{ 2086y / June / 4d, 15h + 51min, 3min },
				{ 2086y / July / 3d, 20h + 10min, 3min },
				{ 2086y / August / 2d, 1h + 1min, 3min },
				{ 2086y / August / 31d, 7h + 52min, 3min },
				{ 2086y / September / 29d, 17h + 52min, 3min },
				{ 2086y / October / 29d, 7h + 40min, 3min },
				{ 2086y / November / 28d, 1h + 17min, 3min },
				{ 2086y / December / 27d, 21h + 58min, 3min },

				// 2087 (delta T 3 min)
				{ 2087y / January / 26d, 20h + 1min, 3min },
				{ 2087y / February / 25d, 17h + 6min, 3min },
				{ 2087y / March / 27d, 11h + 4min, 3min },
				{ 2087y / April / 26d, 0h + 51min, 3min },
				{ 2087y / May / 25d, 10h + 41min, 3min },
				{ 2087y / June / 23d, 17h + 33min, 3min },
				{ 2087y / July / 22d, 22h + 43min, 3min },
				{ 2087y / August / 21d, 3h + 34min, 3min },
				{ 2087y / September / 19d, 9h + 23min, 3min },
				{ 2087y / October / 18d, 17h + 27min, 3min },
				{ 2087y / November / 17d, 4h + 51min, 3min },
				{ 2087y / December / 16d, 20h + 11min, 3min },

				// 2088 (delta T 3 min)
				{ 2088y / January / 15d, 15h + 13min, 3min },
				{ 2088y / February / 14d, 12h + 24min, 3min },
				{ 2088y / March / 15d, 9h + 29min, 3min },
				{ 2088y / April / 14d, 4h + 26min, 3min },
				{ 2088y / May / 13d, 20h + 9min, 3min },
				{ 2088y / June / 12d, 8h + 30min, 3min },
				{ 2088y / July / 11d, 17h + 52min, 3min },
				{ 2088y / August / 10d, 0h + 57min, 3min },
				{ 2088y / September / 8d, 6h + 43min, 3min },
				{ 2088y / October / 7d, 12h + 24min, 3min },
				{ 2088y / November / 5d, 19h + 22min, 3min },
				{ 2088y / December / 5d, 4h + 58min, 3min },

				// 2089 (delta T 3 min)
				{ 2089y / January / 3d, 18h + 0min, 3min },
				{ 2089y / February / 2d, 10h + 23min, 3min },
				{ 2089y / March / 4d, 5h + 5min, 3min },
				{ 2089y / April / 3d, 0h + 36min, 3min },
				{ 2089y / May / 2d, 19h + 31min, 3min },
				{ 2089y / June / 1d, 12h + 49min, 3min },
				{ 2089y / July / 1d, 3h + 43min, 3min },
				{ 2089y / July / 30d, 15h + 55min, 3min },
				{ 2089y / August / 29d, 1h + 32min, 3min },
				{ 2089y / September / 27d, 9h + 15min, 3min },
				{ 2089y / October / 26d, 16h + 6min, 3min },
				{ 2089y / November / 24d, 23h + 18min, 3min },
				{ 2089y / December / 24d, 7h + 55min, 3min },

				// 2090 (delta T 3 min)
				{ 2090y / January / 22d, 18h + 38min, 3min },
				{ 2090y / February / 21d, 7h + 42min, 3min },
				{ 2090y / March / 22d, 22h + 55min, 3min },
				{ 2090y / April / 21d, 15h + 50min, 3min },
				{ 2090y / May / 21d, 9h + 43min, 3min },
				{ 2090y / June / 20d, 3h + 33min, 3min },
				{ 2090y / July / 19d, 20h + 16min, 3min },
				{ 2090y / August / 18d, 11h + 5min, 3min },
				{ 2090y / September / 16d, 23h + 48min, 3min },
				{ 2090y / October / 16d, 10h + 36min, 3min },
				{ 2090y / November / 14d, 19h + 58min, 3min },
				{ 2090y / December / 14d, 4h + 25min, 3min },

				// 2091 (delta T 3 min)
				{ 2091y / January / 12d, 12h + 34min, 3min },
				{ 2091y / February / 10d, 21h + 11min, 3min },
				{ 2091y / March / 12d, 7h + 2min, 3min },
				{ 2091y / April / 10d, 18h + 45min, 3min },
				{ 2091y / May / 10d, 8h + 36min, 3min },
				{ 2091y / June / 9d, 0h + 22min, 3min },
				{ 2091y / July / 8d, 17h + 21min, 3min },
				{ 2091y / August / 7d, 10h + 44min, 3min },
				{ 2091y / September / 6d, 3h + 47min, 3min },
				{ 2091y / October / 5d, 19h + 53min, 3min },
				{ 2091y / November / 4d, 10h + 27min, 3min },
				{ 2091y / December / 3d, 22h + 55min, 3min },

				// 2092 (delta T 3 min)
				{ 2092y / January / 2d, 9h + 7min, 3min },
				{ 2092y / January / 31d, 17h + 25min, 3min },
				{ 2092y / March / 1d, 0h + 46min, 3min },
				{ 2092y / March / 30d, 8h + 21min, 3min },
				{ 2092y / April / 28d, 17h + 8min, 3min },
				{ 2092y / May / 28d, 3h + 46min, 3min },
				{ 2092y / June / 26d, 16h + 32min, 3min },
				{ 2092y / July / 26d, 7h + 31min, 3min },
				{ 2092y / August / 25d, 0h + 32min, 3min },
				{ 2092y / September / 23d, 19h + 5min, 3min },
				{ 2092y / October / 23d, 14h + 7min, 3min },
				{ 2092y / November / 22d, 8h + 7min, 3min },
				{ 2092y / December / 21d, 23h + 39min, 3min },

				// 2093 (delta T 3 min)
				{ 2093y / January / 20d, 12h + 3min, 3min },
				{ 2093y / February / 18d, 21h + 32min, 3min },
				{ 2093y / March / 20d, 4h + 57min, 3min },
				{ 2093y / April / 18d, 11h + 20min, 3min },
				{ 2093y / May / 17d, 17h + 47min, 3min },
				{ 2093y / June / 16d, 1h + 19min, 3min },
				{ 2093y / July / 15d, 10h + 54min, 3min },
				{ 2093y / August / 13d, 23h + 23min, 3min },
				{ 2093y / September / 12d, 15h + 15min, 3min },
				{ 2093y / October / 12d, 10h + 10min, 3min },
				{ 2093y / November / 11d, 6h + 50min, 3min },
				{ 2093y / December / 11d, 3h + 15min, 3min },

				// 2094 (delta T 3 min)
				{ 2094y / January / 9d, 21h + 36min, 3min },
				{ 2094y / February / 8d, 12h + 45min, 3min },
				{ 2094y / March / 10d, 0h + 22min, 3min },
				{ 2094y / April / 8d, 8h + 46min, 3min },
				{ 2094y / May / 7d, 14h + 47min, 3min },
				{ 2094y / June / 5d, 19h + 41min, 3min },
				{ 2094y / July / 5d, 0h + 54min, 3min },
				{ 2094y / August / 3d, 7h + 58min, 3min },
				{ 2094y / September / 1d, 18h + 9min, 3min },
				{ 2094y / October / 1d, 8h + 15min, 3min },
				{ 2094y / October / 31d, 2h + 9min, 3min },
				{ 2094y / November / 29d, 22h + 48min, 3min },
				{ 2094y / December / 29d, 20h + 27min, 3min },

				// 2095 (delta T 3 min)
				{ 2095y / January / 28d, 17h + 7min, 3min },
				{ 2095y / February / 27d, 10h + 58min, 3min },
				{ 2095y / March / 29d, 0h + 54min, 3min },
				{ 2095y / April / 27d, 10h + 45min, 3min },
				{ 2095y / May / 26d, 17h + 17min, 3min },
				{ 2095y / June / 24d, 21h + 55min, 3min },
				{ 2095y / July / 24d, 2h + 17min, 3min },
				{ 2095y / August / 22d, 7h + 57min, 3min },
				{ 2095y / September / 20d, 16h + 15min, 3min },
				{ 2095y / October / 20d, 4h + 8min, 3min },
				{ 2095y / November / 18d, 19h + 55min, 3min },
				{ 2095y / December / 18d, 15h + 14min, 3min },

				// 2096 (delta T 3 min)
				{ 2096y / January / 17d, 12h + 50min, 3min },
				{ 2096y / February / 16d, 10h + 39min, 3min },
				{ 2096y / March / 17d, 6h + 18min, 3min },
				{ 2096y / April / 15d, 22h + 10min, 3min },
				{ 2096y / May / 15d, 9h + 54min, 3min },
				{ 2096y / June / 13d, 18h + 9min, 3min },
				{ 2096y / July / 13d, 0h + 5min, 3min },
				{ 2096y / August / 11d, 5h + 1min, 3min },
				{ 2096y / September / 9d, 10h + 17min, 3min },
				{ 2096y / October / 8d, 17h + 9min, 3min },
				{ 2096y / November / 7d, 2h + 48min, 3min },
				{ 2096y / December / 6d, 16h + 7min, 3min },

				// 2097 (delta T 3 min)
				{ 2097y / January / 5d, 9h + 20min, 3min },
				{ 2097y / February / 4d, 5h + 32min, 3min },
				{ 2097y / March / 6d, 2h + 47min, 3min },
				{ 2097y / April / 4d, 22h + 50min, 3min },
				{ 2097y / May / 4d, 16h + 9min, 3min },
				{ 2097y / June / 3d, 6h + 11min, 3min },
				{ 2097y / July / 2d, 17h + 5min, 3min },
				{ 2097y / August / 1d, 1h + 24min, 3min },
				{ 2097y / August / 30d, 7h + 54min, 3min },
				{ 2097y / September / 28d, 13h + 39min, 3min },
				{ 2097y / October / 27d, 19h + 56min, 3min },
				{ 2097y / November / 26d, 4h + 7min, 3min },
				{ 2097y / December / 25d, 15h + 20min, 3min },

				// 2098 (delta T 3 min)
				{ 2098y / January / 24d, 5h + 58min, 3min },
				{ 2098y / February / 22d, 23h + 26min, 3min },
				{ 2098y / March / 24d, 18h + 26min, 3min },
				{ 2098y / April / 23d, 13h + 33min, 3min },
				{ 2098y / May / 23d, 7h + 39min, 3min },
				{ 2098y / June / 21d, 23h + 50min, 3min },
				{ 2098y / July / 21d, 13h + 34min, 3min },
				{ 2098y / August / 20d, 0h + 41min, 3min },
				{ 2098y / September / 18d, 9h + 33min, 3min },
				{ 2098y / October / 17d, 16h + 57min, 3min },
				{ 2098y / November / 16d, 0h + 1min, 3min },
				{ 2098y / December / 15d, 7h + 52min, 3min },

				// 2099 (delta T 3 min)
				{ 2099y / January / 13d, 17h + 26min, 3min },
				{ 2099y / February / 12d, 5h + 8min, 3min },
				{ 2099y / March / 13d, 19h + 0min, 3min },
				{ 2099y / April / 12d, 10h + 47min, 3min },
				{ 2099y / May / 12d, 4h + 0min, 3min },
				{ 2099y / June / 10d, 21h + 49min, 3min },
				{ 2099y / July / 10d, 15h + 13min, 3min },
				{ 2099y / August / 9d, 7h + 14min, 3min },
				{ 2099y / September / 7d, 21h + 18min, 3min },
				{ 2099y / October / 7d, 9h + 21min, 3min },
				{ 2099y / November / 5d, 19h + 42min, 3min },
				{ 2099y / December / 5d, 4h + 46min, 3min },

				// 2100 (delta T 3 min)
				{ 2100y / January / 3d, 13h + 3min, 3min },
				{ 2100y / February / 1d, 21h + 16min, 3min },
				{ 2100y / March / 3d, 6h + 11min, 3min },
				{ 2100y / April / 1d, 16h + 35min, 3min },
				{ 2100y / May / 1d, 5h + 1min, 3min },
				{ 2100y / May / 30d, 19h + 35min, 3min },
				{ 2100y / June / 29d, 11h + 52min, 3min },
				{ 2100y / July / 29d, 5h + 9min, 3min },
				{ 2100y / August / 27d, 22h + 36min, 3min },
				{ 2100y / September / 26d, 15h + 33min, 3min },
				{ 2100y / October / 26d, 7h + 19min, 3min },
				{ 2100y / November / 24d, 21h + 13min, 3min },
				{ 2100y / December / 24d, 8h + 46min, 3min },
			};

			EXPECT_EQ(1237u, rows.size());

			// both the time and delta T are rounded to the minute (so up to 30 seconds each), and Meeus is within 13 seconds
			// (but all 1237 last quarters are within 60 seconds, so that is used)
			const auto tolerance = seconds{ 60 };

			for (const auto& r : rows)
			{
				const auto expected = sys_seconds{ sys_days{ r.date } + r.time + r.delta_t }; // in TD
				const auto actual = _last_quarter_moon(sys_days{ r.date });
				const auto difference = actual > expected ? actual - expected : expected - actual;
				EXPECT_LE(difference, tolerance) << r.date << " " << hh_mm_ss{ r.time } << " UT";
			}
		}

	}

}
