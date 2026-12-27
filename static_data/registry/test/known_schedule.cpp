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

#include <known_schedule.h>

#include <schedule.h>
#include <period.h>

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

			const auto _2024 = schedule::dates{ 2024y / January / 1d, 2024y / December / 25d };
			const auto _2025a = schedule::dates{ 2025y / April / 18d };
			const auto _2025b = schedule::dates{ 2025y / April / 18d, 2025y / May / 8d };
			const auto _2026 = schedule::dates{ 2026y / April / 3d, 2026y / December / 28d };

			TEST(make_known_schedule, one_year)
			{
				// the period is the whole year, although there is only one date
				const auto expected = schedule{
					util::days_period{ 2025y / FirstDayOfJanuary, 2025y / LastDayOfDecember },
					schedule::dates{ 2025y / April / 18d }
				};

				EXPECT_EQ(expected, make_known_schedule({ _2025a }));
			}

			TEST(make_known_schedule, years)
			{
				const auto expected = schedule{
					util::days_period{ 2024y / FirstDayOfJanuary, 2026y / LastDayOfDecember },
					schedule::dates{
						2024y / January / 1d,
						2024y / December / 25d,
						2025y / April / 18d,
						2026y / April / 3d,
						2026y / December / 28d
					}
				};

				EXPECT_EQ(expected, make_known_schedule({ _2024, _2025a, _2026 }));
			}

			TEST(make_known_schedule, one_off)
			{
				// before and after an announcement of a one-off holiday
				const auto before = make_known_schedule({ _2024, _2025a, _2026 });
				const auto after = make_known_schedule({ _2024, _2025b, _2026 });

				EXPECT_FALSE(before.contains(2025y / May / 8d));
				EXPECT_TRUE(after.contains(2025y / May / 8d));

				EXPECT_EQ(before.get_period(), after.get_period());

				auto s = before;
				s += 2025y / May / 8d;
				EXPECT_EQ(after, s); // nothing else is different
			}

			TEST(make_known_schedule, followed_by_generated)
			{
				const auto generated = schedule{
					util::days_period{ 2026y / FirstDayOfJanuary, 2030y / LastDayOfDecember },
					schedule::dates{ 2026y / April / 3d }
				};

				const auto s = make_known_schedule({ _2024, _2025a }) + generated;
				const auto expected = util::days_period{ 2024y / FirstDayOfJanuary, 2030y / LastDayOfDecember };
				EXPECT_EQ(expected, s.get_period());

				// a known year is added, but the generated part still starts from the same year
				EXPECT_THROW((void)(make_known_schedule({ _2024, _2025a, _2026 }) + generated), std::out_of_range);

				// the last known year is missing
				EXPECT_THROW((void)(make_known_schedule({ _2024 }) + generated), std::out_of_range);
			}

		}

	}

}
