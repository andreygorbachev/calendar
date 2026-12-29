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

#include <period.h>
#include <time_series.h>

#include <weekend.h>
#include <schedule.h>
#include <calendar.h>
#include <holiday_adjusters.h>

#include <gtest/gtest.h>

#include <stdexcept>
#include <chrono>

#include "setup.h"

using namespace std;
using namespace std::chrono;
using namespace gregorian::util;


namespace gregorian
{

	TEST(calendar, constructor_1)
	{
		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c = calendar{
			SaturdaySundayWeekend,
			s
		};

		EXPECT_EQ(SaturdaySundayWeekend, c.get_weekend());
		EXPECT_EQ(s, c.get_schedule());
	}

	TEST(calendar, constructor_2)
	{
		// all good business days

		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{}
		};

		const auto c = calendar{
			NoWeekend,
			s
		};

		EXPECT_EQ(NoWeekend, c.get_weekend());
		EXPECT_EQ(s, c.get_schedule());
	}

	TEST(calendar, constructor_3)
	{
		// duplicate holidays are ok

		const auto s_expected = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
				2023y / January / 1d,
			}
		};

		const auto c_expected = calendar{
			SaturdaySundayWeekend,
			s_expected
		};

		const auto c = calendar{
			SaturdaySundayWeekend,
			s
		};

		EXPECT_EQ(c_expected, c);
	}

	TEST(calendar, substitute_1)
	{
		const auto expected = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2023y / January / 1d, 2023y / January / 31d },
				schedule::dates{
					2023y / January / 2d,
				}
			}
		};

		auto c = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2023y / January / 1d, 2023y / January / 31d },
				schedule::dates{
					2023y / January / 1d,
				}
			}
		};
		c.substitute(Following);

		EXPECT_EQ(expected, c);
	}

	TEST(calendar, add_substitutes_1)
	{
		// Japan, Golden Week 2026: Constitution Memorial Day on a Sunday adds the nearest following day which is not a national holiday
		// (Monday and Tuesday are Greenery Day and Children's Day, so it is Wednesday 6 May), and Sunday 3 May remains a holiday
		const auto expected = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2026y / May / 1d, 2026y / May / 31d },
				schedule::dates{
					2026y / May / 3d, // Constitution Memorial Day (Sunday)
					2026y / May / 4d, // Greenery Day
					2026y / May / 5d, // Children's Day
					2026y / May / 6d, // substitute holiday
				}
			}
		};

		auto c = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2026y / May / 1d, 2026y / May / 31d },
				schedule::dates{
					2026y / May / 3d,
					2026y / May / 4d,
					2026y / May / 5d,
				}
			}
		};
		c.add_substitutes(SundayFollowing);

		EXPECT_EQ(expected, c);
	}

	TEST(calendar, add_substitutes_2)
	{
		// Christmas Day on Saturday and Boxing Day on Sunday, each with an additional day (as in New South Wales) - the weekend days remain holidays
		const auto expected = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2027y / December / 1d, 2027y / December / 31d },
				schedule::dates{
					2027y / December / 25d, // Christmas Day (Saturday)
					2027y / December / 26d, // Boxing Day (Sunday)
					2027y / December / 27d, // additional day for Christmas Day
					2027y / December / 28d, // additional day for Boxing Day
				}
			}
		};

		auto c = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2027y / December / 1d, 2027y / December / 31d },
				schedule::dates{
					2027y / December / 25d,
					2027y / December / 26d,
				}
			}
		};
		c.add_substitutes(Following);

		EXPECT_EQ(expected, c);
	}

	TEST(calendar, add_substitutes_3)
	{
		// substitute and add_substitutes give the same business days (equivalent calendars), but different schedules (not ==)
		const auto s = schedule{
			period{ 2027y / December / 1d, 2027y / December / 31d },
			schedule::dates{
				2027y / December / 25d,
				2027y / December / 26d,
			}
		};

		auto moved = calendar{ SaturdaySundayWeekend, s };
		moved.substitute(Following);

		auto added = calendar{ SaturdaySundayWeekend, s };
		added.add_substitutes(Following);

		EXPECT_TRUE(equivalent(moved, added));
		EXPECT_NE(moved, added);
	}

	TEST(calendar, substitute_2)
	{
		auto c = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2028y / January / 1d, 2028y / January / 31d },
				schedule::dates{
					2028y / January / 1d,
				}
			}
		};
		EXPECT_THROW(c.substitute(Nearest), out_of_range); // stepping outside of the schedule period
	}

	TEST(calendar, substitute_3)
	{
		// Christmas Day on Saturday and Boxing Day on Sunday - both need to be substituted (and to different days)
		const auto expected = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2027y / December / 1d, 2027y / December / 31d },
				schedule::dates{
					2027y / December / 27d, // Christmas Day (substitute day)
					2027y / December / 28d, // Boxing Day (substitute day)
				}
			}
		};

		auto c = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2027y / December / 1d, 2027y / December / 31d },
				schedule::dates{
					2027y / December / 25d, // Christmas Day (Saturday)
					2027y / December / 26d, // Boxing Day (Sunday)
				}
			}
		};
		c.substitute(Following);

		EXPECT_TRUE(c.is_non_business_day(2027y / December / 27d));
		EXPECT_TRUE(c.is_non_business_day(2027y / December / 28d));
		EXPECT_EQ(expected, c);
	}

	TEST(calendar, get_weekend)
	{
		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c = calendar{
			SaturdaySundayWeekend,
			s
		};

		EXPECT_EQ(SaturdaySundayWeekend, c.get_weekend());
	}

	TEST(calendar, get_schedule)
	{
		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c = calendar{
			SaturdaySundayWeekend,
			s
		};

		EXPECT_EQ(s, c.get_schedule());
	}

	TEST(calendar, is_non_business_day_1)
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE(c.is_non_business_day(2023y / May / 1d));
		EXPECT_FALSE(c.is_non_business_day(2023y / May / 2d));
		EXPECT_THROW(static_cast<void>(c.is_non_business_day(1y / May / 1d)), out_of_range);
		EXPECT_THROW(static_cast<void>(c.is_non_business_day(9999y / May / 1d)), out_of_range);
		EXPECT_THROW(static_cast<void>(c.is_non_business_day(2023y / February / 30d)), domain_error); // not .ok()
	}

	TEST(calendar, is_non_business_day_2)
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE(c.is_non_business_day(sys_days{ 2023y / May / 1d }));
		EXPECT_FALSE(c.is_non_business_day(sys_days{ 2023y / May / 2d }));
		EXPECT_THROW(static_cast<void>(c.is_non_business_day(sys_days{ 1y / May / 1d })), out_of_range);
		EXPECT_THROW(static_cast<void>(c.is_non_business_day(sys_days{ 9999y / May / 1d })), out_of_range);
		EXPECT_FALSE(c.is_non_business_day(sys_days{ 2023y / February / 30d })); // March 2, converted by the caller
	}

	TEST(calendar, is_non_business_day_3) // the types which convert to year_month_day or sys_days
	{
		const auto& c = make_calendar_england();

		EXPECT_TRUE(c.is_non_business_day(2023y / April / last)); // a Sunday
		EXPECT_FALSE(c.is_non_business_day(2023y / May / last));

		EXPECT_TRUE(c.is_non_business_day(2023y / May / Monday[1])); // a holiday
		EXPECT_FALSE(c.is_non_business_day(2023y / May / Tuesday[1]));
		EXPECT_TRUE(c.is_non_business_day(2023y / May / Monday[last])); // a holiday
	}

	TEST(calendar, is_business_day_1)
	{
		const auto& c = make_calendar_england();

		EXPECT_FALSE(c.is_business_day(2023y / May / 1d));
		EXPECT_TRUE(c.is_business_day(2023y / May / 2d));
		EXPECT_THROW(static_cast<void>(c.is_business_day(1y / May / 1d)), out_of_range);
		EXPECT_THROW(static_cast<void>(c.is_business_day(9999y / May / 1d)), out_of_range);
		EXPECT_THROW(static_cast<void>(c.is_business_day(2023y / February / 30d)), domain_error); // not .ok()
	}

	TEST(calendar, is_business_day_2)
	{
		const auto& c = make_calendar_england();

		EXPECT_FALSE(c.is_business_day(sys_days{ 2023y / May / 1d }));
		EXPECT_TRUE(c.is_business_day(sys_days{ 2023y / May / 2d }));
		EXPECT_THROW(static_cast<void>(c.is_business_day(sys_days{ 1y / May / 1d })), out_of_range);
		EXPECT_THROW(static_cast<void>(c.is_business_day(sys_days{ 9999y / May / 1d })), out_of_range);
		EXPECT_TRUE(c.is_business_day(sys_days{ 2023y / February / 30d })); // March 2, converted by the caller
	}

	TEST(calendar, is_business_day_3) // the types which convert to year_month_day or sys_days
	{
		const auto& c = make_calendar_england();

		EXPECT_FALSE(c.is_business_day(2023y / April / last)); // a Sunday
		EXPECT_TRUE(c.is_business_day(2023y / May / last));

		EXPECT_FALSE(c.is_business_day(2023y / May / Monday[1])); // a holiday
		EXPECT_TRUE(c.is_business_day(2023y / May / Tuesday[1]));
		EXPECT_FALSE(c.is_business_day(2023y / May / Monday[last])); // a holiday
	}

	TEST(calendar, count_business_days_1)
	{
		const auto& c = make_calendar_england();

		const auto bd1 =
			c.count_business_days(days_period{ 2023y / May / 1d, 2023y / May / 1d });
		const auto bd2 =
			c.count_business_days(days_period{ 2023y / May / 31d, 2023y / May / 31d });
		const auto bd3 =
			c.count_business_days(days_period{ 2023y / April / 28d, 2023y / May / 31d });

		EXPECT_EQ(0uz, bd1);
		EXPECT_EQ(1uz, bd2);
		EXPECT_EQ(21uz, bd3);

		const auto bd4 =
			c.count_business_days(days_period{ 2023y / May / 1d, 2023y / May / 31d }); // from a non-business day
		const auto bd5 =
			c.count_business_days(days_period{ 2023y / April / 28d, 2023y / May / 29d }); // until a non-business day
		const auto bd6 =
			c.count_business_days(days_period{ 2023y / May / 1d, 2023y / May / 29d }); // from a non-business day, until a non-business day

		EXPECT_EQ(20uz, bd4);
		EXPECT_EQ(19uz, bd5);
		EXPECT_EQ(18uz, bd6);
	}

	TEST(calendar, count_business_days_2)
	{
		const auto& c = make_calendar_england();

		const auto bd1 =
			c.count_business_days(period{ sys_days{ 2023y / May / 1d }, sys_days{ 2023y / May / 1d } });
		const auto bd2 =
			c.count_business_days(period{ sys_days{ 2023y / May / 31d }, sys_days{ 2023y / May / 31d } });
		const auto bd3 =
			c.count_business_days(period{ sys_days{ 2023y / April / 28d }, sys_days{ 2023y / May / 31d } });

		EXPECT_EQ(0uz, bd1);
		EXPECT_EQ(1uz, bd2);
		EXPECT_EQ(21uz, bd3);

		const auto bd4 =
			c.count_business_days(period{ sys_days{ 2023y / May / 1d }, sys_days{ 2023y / May / 31d } }); // from a non-business day
		const auto bd5 =
			c.count_business_days(period{ sys_days{ 2023y / April / 28d }, sys_days{ 2023y / May / 29d } }); // until a non-business day
		const auto bd6 =
			c.count_business_days(period{ sys_days{ 2023y / May / 1d }, sys_days{ 2023y / May / 29d } }); // from a non-business day, until a non-business day

		EXPECT_EQ(20uz, bd4);
		EXPECT_EQ(19uz, bd5);
		EXPECT_EQ(18uz, bd6);
	}

	// should this be a _time_series_bool test?
	TEST(calendar, count_business_days_3)
	{
		const auto cs = time_series<bool>::get_chunk_size();

		const auto& c = make_calendar_england();
		const auto& cp = c.get_schedule().get_period();

		// both from and until are on the boundary of the same chunk
		const auto bd1 =
			c.count_business_days(days_period{
				cp.get_from(),
				sys_days{ cp.get_from() } + days{ cs } - days{ 1 }
			});
		// both from and until are inside of the same chunk
		const auto bd2 =
			c.count_business_days(days_period{
				sys_days{ cp.get_from() } + days{ 1 },
				sys_days{ cp.get_from() } + days{ cs } - days{ 1 } - days{ 1 }
			});
		// from is inside the chunk and until is on the boundary of a different chunk
		const auto bd3 =
			c.count_business_days(days_period{
				sys_days{ cp.get_from() } + days{ 1 },
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } - days{ 1 }
			});
		// from is on the boundary of a chunk and until is inside the different chunk
		const auto bd4 =
			c.count_business_days(days_period{
				cp.get_from(),
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } - days{ 1 } - days{ 1 }
			});
		// from is on the boundary of a chunk and until is on the boundary of a different chunk
		const auto bd5 =
			c.count_business_days(days_period{
				cp.get_from(),
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } - days{ 1 }
			});
		// at least 3 chunks involved
		const auto bd6 =
			c.count_business_days(days_period{
				sys_days{ cp.get_from() } + days{ 1 },
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } + days{ cs } - days{ 1 } - days{ 1 }
			});

		EXPECT_EQ(45uz, bd1);
		EXPECT_EQ(44uz, bd2);
		EXPECT_EQ(88uz, bd3);
		EXPECT_EQ(87uz, bd4);
		EXPECT_EQ(88uz, bd5);
		EXPECT_EQ(132uz, bd6);
		// we assume 64 days in a chunk
	}

	// should this be a _time_series_bool test?
	TEST(calendar, count_business_days_4)
	{
		const auto cs = time_series<bool>::get_chunk_size();

		const auto& c = make_calendar_england();
		const auto& cp = c.get_schedule().get_period();

		// both from and until are on the boundary of the same chunk
		const auto bd1 =
			c.count_business_days(period{
				sys_days{ cp.get_from() },
				sys_days{ cp.get_from() } + days{ cs } - days{ 1 }
			});
		// both from and until are inside of the same chunk
		const auto bd2 =
			c.count_business_days(period{
				sys_days{ cp.get_from() } + days{ 1 },
				sys_days{ cp.get_from() } + days{ cs } - days{ 1 } - days{ 1 }
				});
		// from is inside the chunk and until is on the boundary of a different chunk
		const auto bd3 =
			c.count_business_days(period{
				sys_days{ cp.get_from() } + days{ 1 },
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } - days{ 1 }
			});
		// from is on the boundary of a chunk and until is inside the different chunk
		const auto bd4 =
			c.count_business_days(period{
				sys_days{ cp.get_from() },
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } - days{ 1 } - days{ 1 }
			});
		// from is on the boundary of a chunk and until is on the boundary of a different chunk
		const auto bd5 =
			c.count_business_days(period{
				sys_days{ cp.get_from() },
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } - days{ 1 }
			});
		// at least 3 chunks involved
		const auto bd6 =
			c.count_business_days(days_period{
				sys_days{ cp.get_from() } + days{ 1 },
				sys_days{ cp.get_from() } + days{ cs } + days{ cs } + days{ cs } - days{ 1 } - days{ 1 }
			});

		EXPECT_EQ(45uz, bd1);
		EXPECT_EQ(44uz, bd2);
		EXPECT_EQ(88uz, bd3);
		EXPECT_EQ(87uz, bd4);
		EXPECT_EQ(88uz, bd5);
		EXPECT_EQ(132uz, bd6);
		// we assume 64 days in a chunk
	}

	TEST(calendar, make_business_days_schedule_1)
	{
		const auto& c = make_calendar_england();

		const auto s1 =
			c.make_business_days_schedule(days_period{ 2023y / May / 1d, 2023y / May / 1d });
		const auto expected_s1 = schedule{
			days_period{ 2023y / May / 1d, 2023y / May / 1d },
			{
			}
		};
		const auto s2 =
			c.make_business_days_schedule(days_period{ 2023y / May / 31d, 2023y / May / 31d });
		const auto expected_s2 = schedule{
			days_period{ 2023y / May / 31d, 2023y / May / 31d },
			{
				2023y / May / 31d
			}
		};
		const auto s3 =
			c.make_business_days_schedule(days_period{ 2023y / April / 28d, 2023y / May / 31d });
		const auto expected_s3 = schedule{
			days_period{ 2023y / April / 28d, 2023y / May / 31d },
			{
				2023y / April / 28d,
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
				2023y / May / 30d,
				2023y / May / 31d,
			}
		};

		EXPECT_EQ(expected_s1, s1);
		EXPECT_EQ(expected_s2, s2);
		EXPECT_EQ(expected_s3, s3);

		const auto s4 =
			c.make_business_days_schedule(days_period{ 2023y / May / 1d, 2023y / May / 31d }); // from a non-business day
		const auto expected_s4 = schedule{
			days_period{ 2023y / May / 1d, 2023y / May / 31d },
			{
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
				2023y / May / 30d,
				2023y / May / 31d,
			}
		};
		const auto s5 =
			c.make_business_days_schedule(days_period{ 2023y / April / 28d, 2023y / May / 29d }); // until a non-business day
		const auto expected_s5 = schedule{
			days_period{ 2023y / April / 28d, 2023y / May / 29d },
			{
				2023y / April / 28d,
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
			}
		};
		const auto s6 =
			c.make_business_days_schedule(days_period{ 2023y / May / 1d, 2023y / May / 29d }); // from a non-business day, until a non-business day
		const auto expected_s6 = schedule{
			days_period{ 2023y / May / 1d, 2023y / May / 29d },
			{
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
			}
		};

		EXPECT_EQ(expected_s4, s4);
		EXPECT_EQ(expected_s5, s5);
		EXPECT_EQ(expected_s6, s6);
	}

	TEST(calendar, make_business_days_schedule_2)
	{
		const auto& c = make_calendar_england();

		const auto s1 =
			c.make_business_days_schedule(days_period{ sys_days{ 2023y / May / 1d }, sys_days{ 2023y / May / 1d } });
		const auto expected_s1 = schedule{
			days_period{ 2023y / May / 1d, 2023y / May / 1d },
			{
			}
		};
		const auto s2 =
			c.make_business_days_schedule(days_period{ sys_days{ 2023y / May / 31d }, sys_days{ 2023y / May / 31d } });
		const auto expected_s2 = schedule{
			days_period{ 2023y / May / 31d, 2023y / May / 31d },
			{
				2023y / May / 31d
			}
		};
		const auto s3 =
			c.make_business_days_schedule(days_period{ sys_days{ 2023y / April / 28d }, sys_days{ 2023y / May / 31d } });
		const auto expected_s3 = schedule{
			days_period{ 2023y / April / 28d, 2023y / May / 31d },
			{
				2023y / April / 28d,
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
				2023y / May / 30d,
				2023y / May / 31d,
			}
		};

		EXPECT_EQ(expected_s1, s1);
		EXPECT_EQ(expected_s2, s2);
		EXPECT_EQ(expected_s3, s3);

		const auto s4 =
			c.make_business_days_schedule(days_period{ sys_days{ 2023y / May / 1d }, sys_days{ 2023y / May / 31d } }); // from a non-business day
		const auto expected_s4 = schedule{
			days_period{ 2023y / May / 1d, 2023y / May / 31d },
			{
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
				2023y / May / 30d,
				2023y / May / 31d,
			}
		};
		const auto s5 =
			c.make_business_days_schedule(days_period{ sys_days{ 2023y / April / 28d }, sys_days{ 2023y / May / 29d } }); // until a non-business day
		const auto expected_s5 = schedule{
			days_period{ 2023y / April / 28d, 2023y / May / 29d },
			{
				2023y / April / 28d,
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
			}
		};
		const auto s6 =
			c.make_business_days_schedule(days_period{ sys_days{ 2023y / May / 1d }, sys_days{ 2023y / May / 29d } }); // from a non-business day, until a non-business day
		const auto expected_s6 = schedule{
			days_period{ 2023y / May / 1d, 2023y / May / 29d },
			{
				2023y / May / 2d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / May / 9d,
				2023y / May / 10d,
				2023y / May / 11d,
				2023y / May / 12d,
				2023y / May / 15d,
				2023y / May / 16d,
				2023y / May / 17d,
				2023y / May / 18d,
				2023y / May / 19d,
				2023y / May / 22d,
				2023y / May / 23d,
				2023y / May / 24d,
				2023y / May / 25d,
				2023y / May / 26d,
			}
		};

		EXPECT_EQ(expected_s4, s4);
		EXPECT_EQ(expected_s5, s5);
		EXPECT_EQ(expected_s6, s6);
	}

	TEST(calendar, operator_equal_to)
	{
		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s
		};

		EXPECT_TRUE(c1 == c2);
	}

	TEST(calendar, operator_not_equal_to_1)
	{
		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s
		};

		const auto c2 = calendar{
			SundayWeekend,
			s
		};

		EXPECT_TRUE(c1 != c2);
	}

	TEST(calendar, operator_not_equal_to_2)
	{
		const auto s1 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s1
		};

		const auto s2 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 31d,
			}
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s2
		};

		EXPECT_TRUE(c1 != c2);
	}

	TEST(calendar, operator_not_equal_to_3)
	{
		const auto s1 = schedule{
			period{ 2022y / December / 1d, 2023y / February / 28d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s1
		};

		const auto s2 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 31d,
			}
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s2
		};

		EXPECT_TRUE(c1 != c2);
	}

	TEST(calendar, operator_not_equal_to_4)
	{
		// 1 January 2023 is a Sunday, so both calendars have the same business days, but different schedules

		const auto s1 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s1
		};

		const auto s2 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{}
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s2
		};

		EXPECT_TRUE(c1 != c2);
		EXPECT_TRUE(equivalent(c1, c2));
	}

	TEST(calendar, equivalent_1)
	{
		const auto s = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s
		};

		EXPECT_TRUE(c1 == c2);
		EXPECT_TRUE(equivalent(c1, c2));
	}

	TEST(calendar, equivalent_2)
	{
		// a Sunday only weekend with all Saturdays as holidays has the same business days as a Saturday and Sunday weekend without holidays

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			schedule{
				period{ 2023y / January / 1d, 2023y / January / 31d },
				schedule::dates{}
			}
		};

		const auto c2 = calendar{
			SundayWeekend,
			schedule{
				period{ 2023y / January / 1d, 2023y / January / 31d },
				schedule::dates{
					2023y / January / 7d,
					2023y / January / 14d,
					2023y / January / 21d,
					2023y / January / 28d,
				}
			}
		};

		EXPECT_TRUE(c1 != c2);
		EXPECT_TRUE(equivalent(c1, c2));
	}

	TEST(calendar, equivalent_3)
	{
		const auto s1 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 2d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s1
		};

		const auto s2 = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 3d,
			}
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s2
		};

		EXPECT_FALSE(equivalent(c1, c2));
	}

	TEST(calendar, operator_bitwise_and_1)
	{
		const auto s_expected = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto expected = calendar{
			SaturdaySundayWeekend,
			s_expected
		};

		const auto s1 = schedule{
			period{ 2022y / December / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
				2023y / January / 31d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s1
		};

		const auto s2 = schedule{
			period{ 2023y / January / 1d, 2023y / February / 28d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s2
		};

		EXPECT_EQ(expected, c1 & c2);
	}

	TEST(calendar, operator_bitwise_or_1)
	{
		const auto s_expected = schedule{
			period{ 2023y / January / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
				2023y / January / 31d,
			}
		};

		const auto expected = calendar{
			SaturdaySundayWeekend,
			s_expected
		};

		const auto s1 = schedule{
			period{ 2022y / December / 1d, 2023y / January / 31d },
			schedule::dates{
				2023y / January / 1d,
			}
		};

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			s1
		};

		const auto s2 = schedule{
			period{ 2023y / January / 1d, 2023y / February / 28d },
			schedule::dates{
				2023y / January / 31d,
			}
		};

		const auto c2 = calendar{
			SaturdaySundayWeekend,
			s2
		};

		EXPECT_EQ(expected, c1 | c2);
	}

	// with different weekends: c1 & c2 should have a business day when c1 or c2 has one, and c1 | c2 when both have one
	// (for every day, not only on the days in the schedules); January 1, 2023 is a Sunday, the weekend of c1 and a holiday of c2,
	// so a business day in neither
	TEST(calendar, operator_bitwise_and_2)
	{
		const auto p = period{ 2023y / January / 1d, 2023y / January / 31d };

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			schedule{ p, schedule::dates{} }
		};

		const auto c2 = calendar{
			FridaySaturdayWeekend,
			schedule{ p, schedule::dates{ 2023y / January / 1d } }
		};

		const auto c = c1 & c2;

		for (auto d = sys_days{ p.get_from() }; d <= sys_days{ p.get_until() }; d += days{ 1 })
			EXPECT_EQ(c1.is_business_day(d) || c2.is_business_day(d), c.is_business_day(d)) << year_month_day{ d };
	}

	TEST(calendar, operator_bitwise_or_2)
	{
		const auto p = period{ 2023y / January / 1d, 2023y / January / 31d };

		const auto c1 = calendar{
			SaturdaySundayWeekend,
			schedule{ p, schedule::dates{} }
		};

		const auto c2 = calendar{
			FridaySaturdayWeekend,
			schedule{ p, schedule::dates{ 2023y / January / 1d } }
		};

		const auto c = c1 | c2;

		for (auto d = sys_days{ p.get_from() }; d <= sys_days{ p.get_until() }; d += days{ 1 })
			EXPECT_EQ(c1.is_business_day(d) && c2.is_business_day(d), c.is_business_day(d)) << year_month_day{ d };
	}

	TEST(calendar, not_ok_1) // the exception says which date it was
	{
		const auto& c = make_calendar_england();

		try
		{
			static_cast<void>(c.is_business_day(2023y / February / 30d));
			FAIL();
		}
		catch (const domain_error& e)
		{
			EXPECT_STREQ("2023-02-30 is not a valid date", e.what());
		}
	}

#ifdef __cpp_lib_constexpr_flat_set // C++26 (P3372) - in C++23 std::flat_set is not constexpr, so schedule and calendar are only used at run time

	// a calendar can not be a constexpr variable (its containers can not outlive the evaluation), but it can be used inside one
	TEST(calendar, constexpr_1)
	{
		constexpr auto f = []()
		{
			auto cal = calendar{
				SaturdaySundayWeekend,
				make_holiday_schedule(2026y, annual_holiday_storage{ &NewYearsDay, &GoodFriday, &EasterMonday, &ChristmasDay, &BoxingDay })
			};
			cal.substitute(Following); // Boxing Day is a Saturday in 2026, so it moves to December 28
			return cal;
		};

		static_assert(f().is_business_day(2026y / December / 24d));
		static_assert(!f().is_business_day(2026y / December / 25d));
		static_assert(!f().is_business_day(2026y / December / 28d));
		static_assert(21uz == f().count_business_days(days_period{ 2026y / December / 1d, 2026y / December / 31d }));
	}

#endif

}
