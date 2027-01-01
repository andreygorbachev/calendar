// The MIT License (MIT)
//
// Copyright (c) 2026 Andrey Gorbachev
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

#include <calendar_versions.h>

#include <calendar.h>
#include <schedule.h>
#include <period.h>
#include <weekend.h>

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		namespace _registry
		{

			// a calendar with 2 versions
			static auto _make_foo_calendar_versions() -> calendar_versions
			{
				const auto period = util::days_period{ 2024y / FirstDayOfJanuary, 2024y / LastDayOfDecember };

				return {
					{ 2024y / January / 1d, calendar{ SaturdaySundayWeekend, schedule{ period, schedule::dates{ 2024y / December / 25d } } } },
					{ 2024y / June / 3d, calendar{ SaturdaySundayWeekend, schedule{ period, schedule::dates{ 2024y / December / 25d, 2024y / December / 26d } } } }
				};
			}

			// a registry with that calendar
			static auto _make_test_registry() -> calendar_registry
			{
				return {
					{ "foo", &make_once<_make_foo_calendar_versions> }
				};
			}

			TEST(remove_duplicate_versions, equal_to_previous)
			{
				const auto period = util::days_period{ 2024y / FirstDayOfJanuary, 2024y / LastDayOfDecember };
				const auto cal1 = calendar{ SaturdaySundayWeekend, schedule{ period, schedule::dates{ 2024y / December / 25d } } };
				const auto cal2 = calendar{ SaturdaySundayWeekend, schedule{ period, schedule::dates{ 2024y / December / 25d, 2024y / December / 26d } } };

				auto versions = calendar_versions{
					{ 2024y / January / 1d, cal1 },
					{ 2024y / February / 1d, cal1 }, // the same as the previous version
					{ 2024y / March / 1d, cal1 }, // and once more
					{ 2024y / April / 1d, cal2 },
					{ 2024y / May / 1d, cal1 } // the same as an earlier version, but not as the previous one
				};
				remove_duplicate_versions(versions);

				const auto expected = calendar_versions{
					{ 2024y / January / 1d, cal1 },
					{ 2024y / April / 1d, cal2 },
					{ 2024y / May / 1d, cal1 }
				};
				EXPECT_TRUE(expected == versions);
			}


			// a calendar with a duplicate version
			static auto _make_bar_calendar_versions() -> calendar_versions
			{
				const auto period = util::days_period{ 2024y / FirstDayOfJanuary, 2024y / LastDayOfDecember };
				const auto cal = calendar{ SaturdaySundayWeekend, schedule{ period, schedule::dates{ 2024y / December / 25d } } };

				return {
					{ 2024y / January / 1d, cal },
					{ 2024y / June / 3d, cal } // the same as the previous version
				};
			}

			TEST(make_once, make_once_1)
			{
				const auto& versions = make_once<_make_bar_calendar_versions>();
				EXPECT_EQ(1uz, versions.size()); // without the duplicate version
				EXPECT_EQ(&versions, &make_once<_make_bar_calendar_versions>()); // made only once
			}


			TEST(locate_calendar_versions, locate_calendar_versions_1)
			{
				const auto registry = _make_test_registry();

				EXPECT_EQ(&registry.at("foo")(), &locate_calendar_versions(registry, "foo"));
				EXPECT_THROW(static_cast<void>(locate_calendar_versions(registry, "bar")), std::runtime_error); // no such calendar
			}


			TEST(locate_calendar, version)
			{
				const auto registry = _make_test_registry();
				const auto& versions = registry.at("foo")();
				const auto& first = versions.at(2024y / January / 1d);
				const auto& second = versions.at(2024y / June / 3d);

				EXPECT_EQ(&first, &locate_calendar(registry, "foo", 2024y / January / 1d)); // from its date
				EXPECT_EQ(&first, &locate_calendar(registry, "foo", 2024y / June / 2d)); // until the day before the next version
				EXPECT_EQ(&second, &locate_calendar(registry, "foo", 2024y / June / 3d));
				EXPECT_EQ(&second, &locate_calendar(registry, "foo", 2030y / January / 1d)); // the latest version has no end
			}

			TEST(locate_calendar, not_located_1)
			{
				const auto registry = _make_test_registry();

				EXPECT_THROW(static_cast<void>(locate_calendar(registry, "bar", 2024y / June / 3d)), std::runtime_error); // no such calendar
				EXPECT_THROW(static_cast<void>(locate_calendar(registry, "foo", 2023y / December / 31d)), std::runtime_error); // before the first version
			}

			TEST(locate_calendar, not_located_2) // the exception says which calendar (and which date) it was
			{
				const auto registry = _make_test_registry();

				try
				{
					static_cast<void>(locate_calendar(registry, "bar", 2024y / June / 3d));
					FAIL();
				}
				catch (const std::runtime_error& e)
				{
					EXPECT_STREQ("unknown calendar: bar", e.what());
				}

				try
				{
					static_cast<void>(locate_calendar(registry, "foo", 2023y / December / 31d));
					FAIL();
				}
				catch (const std::runtime_error& e)
				{
					EXPECT_STREQ("no version of the calendar foo as of 2023-12-31", e.what());
				}
			}

		}

	}

}
