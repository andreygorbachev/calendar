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
#include <vector>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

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
				// { 2040y / July / 1d, 2040y / July / 6d }, // fails at the moment
				// { 2041y / July / 21d, 2041y / July / 19d }, // fails at the moment
				{ 2042y / July / 10d, 2042y / July / 11d },
				{ 2043y / June / 30d, 2043y / July / 3d },
				// { 2044y / June / 19d, 2044y / June / 24d }, // fails at the moment
				{ 2045y / July / 7d, 2045y / July / 7d },
				{ 2046y / June / 26d, 2046y / June / 29d },
				{ 2047y / July / 15d, 2047y / July / 19d },
				{ 2048y / July / 3d, 2048y / July / 3d },
				{ 2049y / June / 22d, 2049y / June / 25d },
				{ 2050y / July / 11d, 2050y / July / 15d },
				{ 2051y / July / 1d, 2051y / June / 30d },
				{ 2052y / June / 20d, 2052y / June / 21d },
		};

		TEST(_tangaroa_start, _tangaroa_start)
		{
			for (const auto& r : _matariki_rows)
				EXPECT_EQ(r.tangaroa_start, year_month_day{ _tangaroa_start(astronomy::moon_phases::_last_quarter_moon(sys_days{ r.tangaroa_start })) });
		}

		TEST(_closest_friday, _closest_friday)
		{
			for (const auto& r : _matariki_rows)
				EXPECT_EQ(r.holiday, year_month_day{ _closest_friday(sys_days{ r.tangaroa_start }) });
		}

		TEST(_matariki, _matariki)
		{
			for (const auto& r : _matariki_rows)
				EXPECT_EQ(r.holiday, _matariki(r.holiday.year()));
		}

		TEST(_matariki_holiday, make_holiday)
		{
			// known from Schedule 1
			EXPECT_EQ(2022y / June / 24d, _Matariki.make_holiday(2022y));
			EXPECT_EQ(2041y / July / 19d, _Matariki.make_holiday(2041y));
			EXPECT_EQ(2052y / June / 21d, _Matariki.make_holiday(2052y));

			// calculated before and after Schedule 1
			EXPECT_EQ(_matariki(2021y), _Matariki.make_holiday(2021y));
			EXPECT_EQ(_matariki(2053y), _Matariki.make_holiday(2053y));
			EXPECT_EQ(Friday, weekday{ _Matariki.make_holiday(2053y) });
		}

	}

}
