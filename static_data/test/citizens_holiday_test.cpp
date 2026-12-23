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

#include <citizens_holiday.h>

#include <period.h>
#include <schedule.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;
using namespace gregorian::util;


namespace gregorian
{

	namespace static_data
	{

		// the dates are from the Cabinet Office list (https://www8.cao.go.jp/chosei/shukujitsu/syukujitsu.csv)

		static auto _year(const year y, schedule::dates ds) -> schedule
		{
			return schedule{ days_period{ y / January / 1d, y / December / 31d }, std::move(ds) };
		}


		TEST(_make_citizens_holidays_2007, make1)
		{
			// 2026: between Respect for the Aged Day (Monday 21 September) and Autumnal Equinox Day (Wednesday 23 September)
			const auto national = _year(2026y, { 2026y / September / 21d, 2026y / September / 23d });
			EXPECT_EQ(_year(2026y, { 2026y / September / 22d }), _make_citizens_holidays_2007(national));
		}

		TEST(_make_citizens_holidays_2007, make2)
		{
			// 2019: around the enthronement day (1 May, treated as a national holiday), so 30 April and 2 May
			const auto national = _year(2019y, { 2019y / April / 29d, 2019y / May / 1d, 2019y / May / 3d, 2019y / May / 4d, 2019y / May / 5d });
			EXPECT_EQ(_year(2019y, { 2019y / April / 30d, 2019y / May / 2d }), _make_citizens_holidays_2007(national));
		}

		TEST(_make_citizens_holidays_2007, make3)
		{
			// national holidays next to each other (Golden Week 2026) leave no day between them
			const auto national = _year(2026y, { 2026y / May / 3d, 2026y / May / 4d, 2026y / May / 5d });
			EXPECT_EQ(_year(2026y, {}), _make_citizens_holidays_2007(national));
		}

		TEST(_make_citizens_holidays_1985, make1)
		{
			// 1988: 4 May (a Wednesday) between Constitution Memorial Day and Children's Day - the first year of this
			const auto national = _year(1988y, { 1988y / May / 3d, 1988y / May / 5d });
			EXPECT_EQ(_year(1988y, { 1988y / May / 4d }), _make_citizens_holidays_1985(national, _year(1988y, {})));
		}

		TEST(_make_citizens_holidays_1985, make2)
		{
			// 1997: 4 May was a Sunday, so it was not a citizens' holiday (and the list has no 4 May in 1997)
			const auto national = _year(1997y, { 1997y / May / 3d, 1997y / May / 5d });
			EXPECT_EQ(_year(1997y, {}), _make_citizens_holidays_1985(national, _year(1997y, {})));
		}

		TEST(_make_citizens_holidays_1985, make3)
		{
			// 1992: Constitution Memorial Day was a Sunday, so 4 May was a substitute holiday, and not a citizens' holiday as well
			const auto national = _year(1992y, { 1992y / May / 3d, 1992y / May / 5d });
			const auto substitutes = _year(1992y, { 1992y / May / 4d });
			EXPECT_EQ(_year(1992y, {}), _make_citizens_holidays_1985(national, substitutes));
		}

	}

}
