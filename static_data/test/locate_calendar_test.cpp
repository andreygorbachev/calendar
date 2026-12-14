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
#include <makers.h>

#include <gtest/gtest.h>

#include <schedule.h>

#include <chrono>
#include <stdexcept>
#include <iterator>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		TEST(locate_calendar, locate_calendar1)
		{
			// none existing name
			EXPECT_THROW(static_cast<void>(locate_calendar("foo", 2025y / LastDayOfDecember)), runtime_error);

			// none existing version
			EXPECT_THROW(static_cast<void>(locate_calendar("America/ANBIMA", 1999y / LastDayOfDecember)), runtime_error);

			// also test the first and last date of the applicable epoch
			// (do we need to do anything special for after the epoch?)
		}

		TEST(locate_calendar, locate_calendar2)
		{
			// test 2 different versions of the same calendar (ANBIMA)
			// Black Consciousness Day

			const auto& cal_ver1 = locate_calendar("America/ANBIMA", 2023y / December / 20d); // prior to announcement of the new holiday
			const auto& cal_ver2 = locate_calendar("America/ANBIMA", 2023y / December / 21d); // on the announcement date of the new holiday
			EXPECT_TRUE(cal_ver1 != cal_ver2);

			// holiday did not exist at all before it was announced
			EXPECT_TRUE(cal_ver1.is_business_day(2023y / November / 20d));
			EXPECT_TRUE(cal_ver1.is_business_day(2024y / November / 20d));
			// holiday exists after it was announced (but starting from 2024)
			EXPECT_TRUE(cal_ver2.is_business_day(2023y / November / 20d));
			EXPECT_FALSE(cal_ver2.is_business_day(2024y / November / 20d));
		}


		TEST(_remove_duplicate_versions, _remove_duplicate_versions1)
		{
			// _remove_duplicate_versions is internal to makers.cpp, so it is tested through the registry (_get_calendar_registry) and locate_calendar
			// a calendar version equal to the previous version is removed from the registry
			for (const auto& [tz_name, versions] : _get_calendar_registry())
				for (auto it = versions.begin(); it != versions.end(); ++it)
					if (it != versions.begin())
					{
						EXPECT_FALSE(std::prev(it)->second == it->second) << tz_name << " " << it->first;
					}
		}

		TEST(_remove_duplicate_versions, _remove_duplicate_versions2)
		{
			// the 2023 AFL Grand Final date (announced on or before 17 May 2023) confirmed the assumed date,
			// so the calendar is the same as the version from 11 September 2022 (National Day of Mourning) and is shared
			const auto& cal1 = locate_calendar("Australia/Melbourne", 2023y / May / 16d);
			const auto& cal2 = locate_calendar("Australia/Melbourne", 2023y / May / 17d);
			EXPECT_EQ(&cal1, &cal2);

			// while the 2027 AFL Grand Final date (announced on 2 September 2026) changed the date, so it is a different version
			const auto& cal3 = locate_calendar("Australia/Melbourne", 2026y / September / 1d);
			const auto& cal4 = locate_calendar("Australia/Melbourne", 2026y / September / 2d);
			EXPECT_NE(&cal3, &cal4);
			EXPECT_TRUE(cal3.is_non_business_day(2027y / September / 24d));
			EXPECT_TRUE(cal4.is_non_business_day(2027y / October / 1d));
		}

	}

}
