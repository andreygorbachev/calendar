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

#include "static_data.h"
#include "makers.h"

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <business_day_adjusters.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		namespace UK
		{
		
			namespace England
			{

				// each announcement makes a new version of the calendar, numbered in the order of the announcements (0 is before any of them, see static_data.h):
				// 1 - Millennium Eve (_1999b) - announced on 3 June 1998 - https://hansard.parliament.uk/Commons/1998-06-03/debates/a62c58b8-642b-4c7a-8727-93fee4d70e00/MillenniumBankHoliday
				// 2 - Queen's Golden Jubilee (_2002b) - announced on 23 November 2000 - https://en.wikipedia.org/wiki/Golden_Jubilee_of_Elizabeth_II
				// 3 - Queen's Diamond Jubilee (_2012b) - announced on 5 January 2010 - https://en.wikipedia.org/wiki/Diamond_Jubilee_of_Elizabeth_II#:~:text=old%20Katherine%20Dewar.-,Extended%20weekend,honour%20of%20the%20Diamond%20Jubilee.
				// 4 - Royal wedding (_2011b) - announced on 23 November 2010 - https://www.gov.uk/government/news/pm-welcomes-announcement-of-date-for-royal-wedding
				// 5 - 75th anniversary of VE Day (_2020b) - announced on 7 June 2019 - https://www.gov.uk/government/news/2020-may-bank-holiday-will-be-moved-to-mark-75th-anniversary-of-ve-day
				// 6 - Queen’s Platinum Jubilee (_2022b) - announced on 12 November 2020 - https://www.gov.uk/government/news/extra-bank-holiday-to-mark-the-queens-platinum-jubilee-in-2022
				// 7 - State Funeral of Queen Elizabeth II (_2022c) - announced on 10 September 2022 - https://www.gov.uk/government/news/bank-holiday-announced-for-her-majesty-queen-elizabeth-iis-state-funeral-on-monday-19-september
				// 8 - coronation of King Charles III (_2023b) - announced on 6 November 2022 - https://www.gov.uk/government/news/bank-holiday-proclaimed-in-honour-of-the-coronation-of-his-majesty-king-charles-iii
				//
				// a year changed by an announcement has a list for before (a) and after it (b, then c if it is changed again); the other years are the same in all the versions

				const auto _1997 = schedule::dates
				{
					// based on SONIA historical publication dates from https://www.bankofengland.co.uk/boeapps/database/
					// (SONIA started in March 1997)
					1997y / January / 1d,   // New Year's Day
					1997y / March / 28d,    // Good Friday
					1997y / March / 31d,    // Easter Monday
					1997y / May / 5d,       // Early May bank holiday
					1997y / May / 26d,      // Spring bank holiday
					1997y / August / 25d,   // Summer bank holiday
					1997y / December / 25d, // Christmas Day
					1997y / December / 26d, // Boxing Day
				};

				const auto _1998 = schedule::dates
				{
					// from https://www.dmo.gov.uk/ (file ukbankholidays-nov23a.xls)
					1998y / January / 1d,
					1998y / April / 10d,
					1998y / April / 13d,
					1998y / May / 4d,
					1998y / May / 25d,
					1998y / August / 31d,
					1998y / December / 25d,
					1998y / December / 28d,
				};

				const auto _1999a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					1999y / January / 1d,
					1999y / April / 2d,
					1999y / April / 5d,
					1999y / May / 3d,
					1999y / May / 31d,
					1999y / August / 30d,
					1999y / December / 27d,
					1999y / December / 28d,
				};

				const auto _1999b = schedule::dates
				{
					1999y / January / 1d,
					1999y / April / 2d,
					1999y / April / 5d,
					1999y / May / 3d,
					1999y / May / 31d,
					1999y / August / 30d,
					1999y / December / 27d,
					1999y / December / 28d,
					1999y / December / 31d, // Millennium Eve
				};

				const auto _2000 = schedule::dates
				{
					2000y / January / 3d,
					2000y / April / 21d,
					2000y / April / 24d,
					2000y / May / 1d,
					2000y / May / 29d,
					2000y / August / 28d,
					2000y / December / 25d,
					2000y / December / 26d,
				};

				const auto _2001 = schedule::dates
				{
					2001y / January / 1d,
					2001y / April / 13d,
					2001y / April / 16d,
					2001y / May / 7d,
					2001y / May / 28d,
					2001y / August / 27d,
					2001y / December / 25d,
					2001y / December / 26d,
				};

				const auto _2002a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2002y / January / 1d,
					2002y / March / 29d,
					2002y / April / 1d,
					2002y / May / 6d,
					2002y / May / 27d, // Spring bank holiday
					2002y / August / 26d,
					2002y / December / 25d,
					2002y / December / 26d,
				};

				const auto _2002b = schedule::dates
				{
					2002y / January / 1d,
					2002y / March / 29d,
					2002y / April / 1d,
					2002y / May / 6d,
					2002y / June / 3d, // Golden Jubilee
					2002y / June / 4d, // Golden Jubilee
					2002y / August / 26d,
					2002y / December / 25d,
					2002y / December / 26d,
				};

				const auto _2003 = schedule::dates
				{
					2003y / January / 1d,
					2003y / April / 18d,
					2003y / April / 21d,
					2003y / May / 5d,
					2003y / May / 26d,
					2003y / August / 25d,
					2003y / December / 25d,
					2003y / December / 26d,
				};

				const auto _2004 = schedule::dates
				{
					2004y / January / 1d,
					2004y / April / 9d,
					2004y / April / 12d,
					2004y / May / 3d,
					2004y / May / 31d,
					2004y / August / 30d,
					2004y / December / 27d,
					2004y / December / 28d,
				};

				const auto _2005 = schedule::dates
				{
					2005y / January / 3d,
					2005y / March / 25d,
					2005y / March / 28d,
					2005y / May / 2d,
					2005y / May / 30d,
					2005y / August / 29d,
					2005y / December / 26d,
					2005y / December / 27d,
				};

				const auto _2006 = schedule::dates
				{
					2006y / January / 2d,
					2006y / April / 14d,
					2006y / April / 17d,
					2006y / May / 1d,
					2006y / May / 29d,
					2006y / August / 28d,
					2006y / December / 25d,
					2006y / December / 26d,
				};

				const auto _2007 = schedule::dates
				{
					2007y / January / 1d,
					2007y / April / 6d,
					2007y / April / 9d,
					2007y / May / 7d,
					2007y / May / 28d,
					2007y / August / 27d,
					2007y / December / 25d,
					2007y / December / 26d,
				};

				const auto _2008 = schedule::dates
				{
					2008y / January / 1d,
					2008y / March / 21d,
					2008y / March / 24d,
					2008y / May / 5d,
					2008y / May / 26d,
					2008y / August / 25d,
					2008y / December / 25d,
					2008y / December / 26d,
				};

				const auto _2009 = schedule::dates
				{
					2009y / January / 1d,
					2009y / April / 10d,
					2009y / April / 13d,
					2009y / May / 4d,
					2009y / May / 25d,
					2009y / August / 31d,
					2009y / December / 25d,
					2009y / December / 28d,
				};

				const auto _2010 = schedule::dates
				{
					2010y / January / 1d,
					2010y / April / 2d,
					2010y / April / 5d,
					2010y / May / 3d,
					2010y / May / 31d,
					2010y / August / 30d,
					2010y / December / 27d,
					2010y / December / 28d,
				};

				const auto _2011a = schedule::dates
				{
					2011y / January / 3d,
					2011y / April / 22d,
					2011y / April / 25d,
					2011y / May / 2d,
					2011y / May / 30d,
					2011y / August / 29d,
					2011y / December / 26d,
					2011y / December / 27d,
				};

				const auto _2011b = schedule::dates
				{
					2011y / January / 3d,
					2011y / April / 22d,
					2011y / April / 25d,
					2011y / April / 29d, // Royal Wedding
					2011y / May / 2d,
					2011y / May / 30d,
					2011y / August / 29d,
					2011y / December / 26d,
					2011y / December / 27d,
				};

				const auto _2012a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2012y / January / 2d, // New Year’s Day (substitute day)
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					2012y / May / 7d, // Early May bank holiday
					2012y / May / 28d, // Spring bank holiday
					2012y / August / 27d, // Summer bank holiday
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2012b = schedule::dates
				{
					// from https://www.gov.uk/bank-holidays
					2012y / January / 2d, // New Year’s Day (substitute day)
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					2012y / May / 7d, // Early May bank holiday
					2012y / June / 4d, // Spring bank holiday (substitute day)
					2012y / June / 5d, // Queen's Diamond Jubilee (extra bank holiday)
					2012y / August / 27d, // Summer bank holiday
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year’s Day
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday
					2013y / May / 6d, // Early May bank holiday
					2013y / May / 27d, // Spring bank holiday
					2013y / August / 26d, // Summer bank holiday
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year’s Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday
					2014y / May / 5d, // Early May bank holiday
					2014y / May / 26d, // Spring bank holiday
					2014y / August / 25d, // Summer bank holiday
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year’s Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday
					2015y / May / 4d, // Early May bank holiday
					2015y / May / 25d, // Spring bank holiday
					2015y / August / 31d, // Summer bank holiday
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year’s Day
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / May / 2d, // Early May bank holiday
					2016y / May / 30d, // Spring bank holiday
					2016y / August / 29d, // Summer bank holiday
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year’s Day (substitute day)
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday
					2017y / May / 1d, // Early May bank holiday
					2017y / May / 29d, // Spring bank holiday
					2017y / August / 28d, // Summer bank holiday
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year’s Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday
					2018y / May / 7d, // Early May bank holiday
					2018y / May / 28d, // Spring bank holiday
					2018y / August / 27d, // Summer bank holiday
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year’s Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday
					2019y / May / 6d, // Early May bank holiday
					2019y / May / 27d, // Spring bank holiday
					2019y / August / 26d, // Summer bank holiday
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				const auto _2020a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2020y / January / 1d, // New Year’s Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / May / 4d, // Early May bank holiday
					2020y / May / 25d, // Spring bank holiday
					2020y / August / 31d, // Summer bank holiday
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2020b = schedule::dates
				{
					2020y / January / 1d, // New Year’s Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / May / 8d, // Early May bank holiday (VE day)
					2020y / May / 25d, // Spring bank holiday
					2020y / August / 31d, // Summer bank holiday
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year’s Day
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday
					2021y / May / 3d, // Early May bank holiday
					2021y / May / 31d, // Spring bank holiday
					2021y / August / 30d, // Summer bank holiday
					2021y / December / 27d, // Christmas Day (substitute day)
					2021y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2022a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / May / 2d, // Early May bank holiday
					2022y / May / 30d, // Spring bank holiday
					2022y / August / 29d, // Summer bank holiday
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2022b = schedule::dates
				{
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / May / 2d, // Early May bank holiday
					2022y / June / 2d, // Spring bank holiday
					2022y / June / 3d, // Platinum Jubilee bank holiday
					2022y / August / 29d, // Summer bank holiday
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2022c = schedule::dates
				{
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / May / 2d, // Early May bank holiday
					2022y / June / 2d, // Spring bank holiday
					2022y / June / 3d, // Platinum Jubilee bank holiday
					2022y / August / 29d, // Summer bank holiday
					2022y / September / 19d, // Bank Holiday for the State Funeral of Queen Elizabeth II
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2023a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2023y / January / 2d, // New Year’s Day (substitute day)
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 1d, // Early May bank holiday
					2023y / May / 29d, // Spring bank holiday
					2023y / August / 28d, // Summer bank holiday
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2023b = schedule::dates
				{
					2023y / January / 2d, // New Year’s Day (substitute day)
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 1d, // Early May bank holiday
					2023y / May / 8d, // Bank holiday for the coronation of King Charles III
					2023y / May / 29d, // Spring bank holiday
					2023y / August / 28d, // Summer bank holiday
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year’s Day
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / May / 6d, // Early May bank holiday
					2024y / May / 27d, // Spring bank holiday
					2024y / August / 26d, // Summer bank holiday
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year’s Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday
					2025y / May / 5d, // Early May bank holiday
					2025y / May / 26d, // Spring bank holiday
					2025y / August / 25d, // Summer bank holiday
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year’s Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / May / 4d, // Early May bank holiday
					2026y / May / 25d, // Spring bank holiday
					2026y / August / 31d, // Summer bank holiday
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year’s Day
					2027y / March / 26d, // Good Friday
					2027y / March / 29d, // Easter Monday
					2027y / May / 3d, // Early May bank holiday
					2027y / May / 31d, // Spring bank holiday
					2027y / August / 30d, // Summer bank holiday
					2027y / December / 27d, // Christmas Day (substitute day)
					2027y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2028 = schedule::dates
				{
					2028y / January / 3d, // New Year’s Day (substitute day)
					2028y / April / 14d, // Good Friday
					2028y / April / 17d, // Easter Monday
					2028y / May / 1d, // Early May bank holiday
					2028y / May / 29d, // Spring bank holiday
					2028y / August / 28d, // Summer bank holiday
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year’s Day
					2029y / March / 30d, // Good Friday
					2029y / April / 2d, // Easter Monday
					2029y / May / 7d, // Early May bank holiday
					2029y / May / 28d, // Spring bank holiday
					2029y / August / 27d, // Summer bank holiday
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};


				static auto _make_known_schedule(
					std::initializer_list<schedule::dates> years
				) -> schedule
				{
					auto holidays = schedule::dates{};
					for (const auto& y : years)
						holidays.insert(y.cbegin(), y.cend());

					return schedule{
						days_period{ 1997y / FirstDayOfJanuary, 2029y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_0() -> schedule // before Millennium Eve
				{
					return _make_known_schedule({
						_1997, _1998, _1999a,
						_2000, _2001, _2002a, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011a, _2012a, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Millennium Eve
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002a, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011a, _2012a, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Queen's Golden Jubilee
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011a, _2012a, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after Queen's Diamond Jubilee
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011a, _2012b, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after Royal wedding
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012b, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after 75th anniversary of VE Day
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012b, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after Queen’s Platinum Jubilee
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012b, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after State Funeral of Queen Elizabeth II
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012b, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_8() -> schedule // after coronation of King Charles III
				{
					return _make_known_schedule({
						_1997, _1998, _1999b,
						_2000, _2001, _2002b, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012b, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				// 0 - the rules before any of the announcements, used by all the versions so far (0 to 8), as all the announcements were one-offs
				// (a new rule would make a new generated schedule, with the number of its announcement)
				static auto _make_generated_schedule_0() -> schedule
				{
					const auto EarlyMayBankHoliday = weekday_indexed_holiday{ May / Monday[1] };
					const auto SpringBankHoliday = weekday_last_holiday{ May / Monday[last] };
					const auto SummerBankHoliday = weekday_last_holiday{ August / Monday[last] };

					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&EarlyMayBankHoliday,
						&SpringBankHoliday,
						&SummerBankHoliday,
						&ChristmasDay,
						&BoxingDay
					};

					const auto s = make_holiday_schedule(
						years_period{ 2030y, Epoch.get_until().year() },
						rules
					);

					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Following);

					return cal.get_schedule();
				}

			}


			auto make_England_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_0() +
					England::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_1() +
					England::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_2() +
					England::_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_3() +
					England::_make_generated_schedule_0()
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_4() +
					England::_make_generated_schedule_0()
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_5() +
					England::_make_generated_schedule_0()
				};

				auto cal6 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_6() +
					England::_make_generated_schedule_0()
				};

				auto cal7 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_7() +
					England::_make_generated_schedule_0()
				};

				auto cal8 = calendar{
					SaturdaySundayWeekend,
					England::_make_known_schedule_8() +
					England::_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 1998y / June / 3d, std::move(cal1) },
					{ 2000y / November / 23d, std::move(cal2) },
					{ 2010y / January / 5d, std::move(cal3) },
					{ 2010y / November / 23d, std::move(cal4) },
					{ 2019y / June / 7d, std::move(cal5) },
					{ 2020y / November / 12d, std::move(cal6) },
					{ 2022y / September / 10d, std::move(cal7) },
					{ 2022y / November / 6d, std::move(cal8) },
				};
			}



			auto make_Wales_calendar_versions() -> _calendar_versions
			{
				return make_England_calendar_versions();
			}



			namespace Scotland
			{

				// the announcements (numbered in their order, as for England above, which has the sources unless given here; Queen's Diamond Jubilee in 2012 is already in 0):
				// 1 - 75th anniversary of VE Day (_2020b) - announced on 7 June 2019
				// 2 - Queen’s Platinum Jubilee (_2022b) - announced on 12 November 2020
				// 3 - State Funeral of Queen Elizabeth II (_2022c) - announced on 10 September 2022
				// 4 - coronation of King Charles III (_2023b) - announced on 6 November 2022
				// 5 - World Cup bank holiday (_2026b) - announced on 5 February 2026 - https://www.gov.scot/news/world-cup-bank-holiday-confirmed/

				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // 2nd January
					2012y / January / 3d, // New Year’s Day (substitute day)
					2012y / April / 6d, // Good Friday
					2012y / May / 7d, // Early May bank holiday
					2012y / June / 4d, // Spring bank holiday (substitute day)
					2012y / June / 5d, // Queen's Diamond Jubilee (extra bank holiday)
					2012y / August / 6d, // Summer bank holiday
					2012y / November / 30d, // St Andrew’s Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year’s Day
					2013y / January / 2d, // 2nd January
					2013y / March / 29d, // Good Friday
					2013y / May / 6d, // Early May bank holiday
					2013y / May / 27d, // Spring bank holiday
					2013y / August / 5d, // Summer bank holiday
					2013y / December / 2d, // St Andrew’s Day (substitute day)
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year’s Day
					2014y / January / 2d, // 2nd January
					2014y / April / 18d, // Good Friday
					2014y / May / 5d, // Early May bank holiday
					2014y / May / 26d, // Spring bank holiday
					2014y / August / 4d, // Summer bank holiday
					2014y / December / 1d, // St Andrew’s Day (substitute day)
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year’s Day
					2015y / January / 2d, // 2nd January
					2015y / April / 3d, // Good Friday
					2015y / May / 4d, // Early May bank holiday
					2015y / May / 25d, // Spring bank holiday
					2015y / August / 3d, // Summer bank holiday
					2015y / November / 30d, // St Andrew’s Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year’s Day
					2016y / January / 4d, // 2nd January (subsitute day)
					2016y / March / 25d, // Good Friday
					2016y / May / 2d, // Early May bank holiday
					2016y / May / 30d, // Spring bank holiday
					2016y / August / 1d, // Summer bank holiday
					2016y / November / 30d, // St Andrew’s Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // 2nd January
					2017y / January / 3d, // New Year’s Day (subsitute day)
					2017y / April / 14d, // Good Friday
					2017y / May / 1d, // Early May bank holiday
					2017y / May / 29d, // Spring bank holiday
					2017y / August / 7d, // Summer bank holiday
					2017y / November / 30d, // St Andrew’s Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year’s Day
					2018y / January / 2d, // 2nd January
					2018y / March / 30d, // Good Friday
					2018y / May / 7d, // Early May bank holiday
					2018y / May / 28d, // Spring bank holiday
					2018y / August / 6d, // Summer bank holiday
					2018y / November / 30d, // St Andrew’s Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year’s Day
					2019y / January / 2d, // 2nd January
					2019y / April / 19d, // Good Friday
					2019y / May / 6d, // Early May bank holiday
					2019y / May / 27d, // Spring bank holiday
					2019y / August / 5d, // Summer bank holiday
					2019y / December / 2d, // St Andrew’s Day (substitute day)
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				const auto _2020a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2020y / January / 1d, // New Year’s Day
					2020y / January / 2d, // 2nd January
					2020y / April / 10d, // Good Friday
					2020y / May / 4d, // Early May bank holiday
					2020y / May / 25d, // Spring bank holiday
					2020y / August / 3d, // Summer bank holiday
					2020y / November / 30d, // St Andrew’s Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2020b = schedule::dates
				{
					2020y / January / 1d, // New Year’s Day
					2020y / January / 2d, // 2nd January
					2020y / April / 10d, // Good Friday
					2020y / May / 8d, // Early May bank holiday (VE day)
					2020y / May / 25d, // Spring bank holiday
					2020y / August / 3d, // Summer bank holiday
					2020y / November / 30d, // St Andrew’s Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year’s Day
					2021y / January / 4d, // 2nd January (substitute day)
					2021y / April / 2d, // Good Friday
					2021y / May / 3d, // Early May bank holiday
					2021y / May / 31d, // Spring bank holiday
					2021y / August / 2d, // Summer bank holiday
					2021y / November / 30d, // St Andrew’s Day
					2021y / December / 27d, // Christmas Day (substitute day)
					2021y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2022a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / January / 4d, // 2nd January (substitute day)
					2022y / April / 15d, // Good Friday
					2022y / May / 2d, // Early May bank holiday
					2022y / May / 30d, // Spring bank holiday
					2022y / August / 1d, // Summer bank holiday
					2022y / November / 30d, // St Andrew’s Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2022b = schedule::dates
				{
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / January / 4d, // 2nd January (substitute day)
					2022y / April / 15d, // Good Friday
					2022y / May / 2d, // Early May bank holiday
					2022y / June / 2d, // Spring bank holiday
					2022y / June / 3d, // Platinum Jubilee bank holiday
					2022y / August / 1d, // Summer bank holiday
					2022y / November / 30d, // St Andrew’s Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2022c = schedule::dates
				{
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / January / 4d, // 2nd January (substitute day)
					2022y / April / 15d, // Good Friday
					2022y / May / 2d, // Early May bank holiday
					2022y / June / 2d, // Spring bank holiday
					2022y / June / 3d, // Platinum Jubilee bank holiday
					2022y / August / 1d, // Summer bank holiday
					2022y / September / 19d, // Bank Holiday for the State Funeral of Queen Elizabeth II
					2022y / November / 30d, // St Andrew’s Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2023a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2023y / January / 2d, // New Year’s Day (substitute day)
					2023y / January / 3d, // 2nd January (substitute day)
					2023y / April / 7d, // Good Friday
					2023y / May / 1d, // Early May bank holiday
					2023y / May / 29d, // Spring bank holiday
					2023y / August / 7d, // Summer bank holiday
					2023y / November / 30d, // St Andrew’s Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2023b = schedule::dates
				{
					2023y / January / 2d, // New Year’s Day (substitute day)
					2023y / January / 3d, // 2nd January (substitute day)
					2023y / April / 7d, // Good Friday
					2023y / May / 1d, // Early May bank holiday
					2023y / May / 8d, // Bank holiday for the coronation of King Charles III
					2023y / May / 29d, // Spring bank holiday
					2023y / August / 7d, // Summer bank holiday
					2023y / November / 30d, // St Andrew’s Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year’s Day
					2024y / January / 2d, // 2nd January
					2024y / March / 29d, // Good Friday
					2024y / May / 6d, // Early May bank holiday
					2024y / May / 27d, // Spring bank holiday
					2024y / August / 5d, // Summer bank holiday
					2024y / December / 2d, // St Andrew’s Day (substitute day)
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year’s Day
					2025y / January / 2d, // 2nd January
					2025y / April / 18d, // Good Friday
					2025y / May / 5d, // Early May bank holiday
					2025y / May / 26d, // Spring bank holiday
					2025y / August / 4d, // Summer bank holiday
					2025y / December / 1d, // St Andrew’s Day (substitute day)
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				const auto _2026a = schedule::dates
				{
					2026y / January / 1d, // New Year’s Day
					2026y / January / 2d, // 2nd January
					2026y / April / 3d, // Good Friday
					2026y / May / 4d, // Early May bank holiday
					2026y / May / 25d, // Spring bank holiday
					2026y / August / 3d, // Summer bank holiday
					2026y / November / 30d, // St Andrew’s Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2026b = schedule::dates
				{
					// also from https://www.gov.scot/publications/bank-holidays/
					2026y / January / 1d, // New Year’s Day
					2026y / January / 2d, // 2nd January
					2026y / April / 3d, // Good Friday
					2026y / May / 4d, // Early May bank holiday
					2026y / May / 25d, // Spring bank holiday
					2026y / June / 15d, // World Cup
					2026y / August / 3d, // Summer bank holiday
					2026y / November / 30d, // St Andrew’s Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year’s Day
					2027y / January / 4d, // 2nd January (substitute day)
					2027y / March / 26d, // Good Friday
					2027y / May / 3d, // Early May bank holiday
					2027y / May / 31d, // Spring bank holiday
					2027y / August / 2d, // Summer bank holiday
					2027y / November / 30d, // St Andrew’s Day
					2027y / December / 27d, // Christmas Day (substitute day)
					2027y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2028 = schedule::dates
				{
					2028y / January / 3d, // New Year’s Day (substitute day)
					2028y / January / 4d, // 2nd January (substitute day)
					2028y / April / 14d, // Good Friday
					2028y / May / 1d, // Early May bank holiday
					2028y / May / 29d, // Spring bank holiday
					2028y / August / 7d, // Summer bank holiday
					2028y / November / 30d, // St Andrew’s Day
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year’s Day
					2029y / January / 2d, // 2nd January
					2029y / March / 30d, // Good Friday
					2029y / May / 7d, // Early May bank holiday
					2029y / May / 28d, // Spring bank holiday
					2029y / August / 6d, // Summer bank holiday
					2029y / November / 30d, // St Andrew’s Day
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};


				static auto _make_known_schedule(
					std::initializer_list<schedule::dates> years
				) -> schedule
				{
					auto holidays = schedule::dates{};
					for (const auto& y : years)
						holidays.insert(y.cbegin(), y.cend());

					return schedule{
						days_period{ 2012y / FirstDayOfJanuary, 2029y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_0() -> schedule // before 75th anniversary of VE Day
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after 75th anniversary of VE Day
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Queen’s Platinum Jubilee
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after State Funeral of Queen Elizabeth II
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after coronation of King Charles III
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after World Cup bank holiday
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026b, _2027, _2028, _2029,
					});
				}

				// 0 - the rules before any of the announcements, used by all the versions so far (0 to 5), as all the announcements were one-offs
				// (a new rule would make a new generated schedule, with the number of its announcement)
				static auto _make_generated_schedule_0() -> schedule
				{
					const auto SecondJanuary = offset_holiday{ &NewYearsDay, days{ 1 } };
					const auto EarlyMayBankHoliday = weekday_indexed_holiday{ May / Monday[1] };
					const auto SpringBankHoliday = weekday_last_holiday{ May / Monday[last] };
					const auto SummerBankHoliday = weekday_indexed_holiday{ August / Monday[1] };
					const auto StAndrewsDay = named_holiday{ November / 30d };

					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&SecondJanuary,
						&GoodFriday,
						&EarlyMayBankHoliday,
						&SpringBankHoliday,
						&SummerBankHoliday,
						&StAndrewsDay,
						&ChristmasDay,
						&BoxingDay
					};

					const auto s = make_holiday_schedule(
						years_period{ 2030y, Epoch.get_until().year() },
						rules
					);

					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Following);

					return cal.get_schedule();
				}

			}


			auto make_Scotland_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Scotland::_make_known_schedule_0() +
					Scotland::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Scotland::_make_known_schedule_1() +
					Scotland::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Scotland::_make_known_schedule_2() +
					Scotland::_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Scotland::_make_known_schedule_3() +
					Scotland::_make_generated_schedule_0()
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					Scotland::_make_known_schedule_4() +
					Scotland::_make_generated_schedule_0()
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					Scotland::_make_known_schedule_5() +
					Scotland::_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2019y / June / 7d, std::move(cal1) },
					{ 2020y / November / 12d, std::move(cal2) },
					{ 2022y / September / 10d, std::move(cal3) },
					{ 2022y / November / 6d, std::move(cal4) },
					{ 2026y / February / 5d, std::move(cal5) }, // https://www.gov.scot/news/world-cup-bank-holiday-confirmed/
				};
			}



			namespace Northern_Ireland
			{

				// the announcements (numbered in their order, as for England above, which has the sources; Queen's Diamond Jubilee in 2012 is already in 0):
				// 1 - 75th anniversary of VE Day (_2020b) - announced on 7 June 2019
				// 2 - Queen’s Platinum Jubilee (_2022b) - announced on 12 November 2020
				// 3 - State Funeral of Queen Elizabeth II (_2022c) - announced on 10 September 2022
				// 4 - coronation of King Charles III (_2023b) - announced on 6 November 2022

				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year’s Day (substitute day)
					2012y / March / 19d, // St Patrick’s Day (substitute day)
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					2012y / May / 7d, // Early May bank holiday
					2012y / June / 4d, // Spring bank holiday (substitute day)
					2012y / June / 5d, // Queen's Diamond Jubilee (extra bank holiday)
					2012y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2012y / August / 27d, // Summer bank holiday
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year’s Day
					2013y / March / 18d, // St Patrick’s Day (substitute day)
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday
					2013y / May / 6d, // Early May bank holiday
					2013y / May / 27d, // Spring bank holiday
					2013y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2013y / August / 26d, // Summer bank holiday
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year’s Day
					2014y / March / 17d, // St Patrick’s Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday
					2014y / May / 5d, // Early May bank holiday
					2014y / May / 26d, // Spring bank holiday
					2014y / July / 14d, // Battle of the Boyne (Orangemen’s Day) (substitute day)
					2014y / August / 25d, // Summer bank holiday
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year’s Day
					2015y / March / 17d, // St Patrick’s Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday
					2015y / May / 4d, // Early May bank holiday
					2015y / May / 25d, // Spring bank holiday
					2015y / July / 13d, // Battle of the Boyne (Orangemen’s Day) (substitute day)
					2015y / August / 31d, // Summer bank holiday
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (substitite day)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year’s Day
					2016y / March / 17d, // St Patrick’s Day
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / May / 2d, // Early May bank holiday
					2016y / May / 30d, // Spring bank holiday
					2016y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2016y / August / 29d, // Summer bank holiday
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year’s Day (substitute day)
					2017y / March / 17d, // St Patrick’s Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday
					2017y / May / 1d, // Early May bank holiday
					2017y / May / 29d, // Spring bank holiday
					2017y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2017y / August / 28d, // Summer bank holiday
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year’s Day
					2018y / March / 19d, // St Patrick’s Day (substitute day)
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday
					2018y / May / 7d, // Early May bank holiday
					2018y / May / 28d, // Spring bank holiday
					2018y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2018y / August / 27d, // Summer bank holiday
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year’s Day
					2019y / March / 18d, // St Patrick’s Day (substitute day)
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday
					2019y / May / 6d, // Early May bank holiday
					2019y / May / 27d, // Spring bank holiday
					2019y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2019y / August / 26d, // Summer bank holiday
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				const auto _2020a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2020y / January / 1d, // New Year’s Day
					2020y / March / 17d, // St Patrick’s Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / May / 4d, // Early May bank holiday
					2020y / May / 25d, // Spring bank holiday
					2020y / July / 13d, // Battle of the Boyne (Orangemen’s Day) (substitute day)
					2020y / August / 31d, // Summer bank holiday
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2020b = schedule::dates
				{
					2020y / January / 1d, // New Year’s Day
					2020y / March / 17d, // St Patrick’s Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / May / 8d, // Early May bank holiday (VE day)
					2020y / May / 25d, // Spring bank holiday
					2020y / July / 13d, // Battle of the Boyne (Orangemen’s Day) (substitute day)
					2020y / August / 31d, // Summer bank holiday
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year’s Day
					2021y / March / 17d, // St Patrick’s Day
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday
					2021y / May / 3d, // Early May bank holiday
					2021y / May / 31d, // Spring bank holiday
					2021y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2021y / August / 30d, // Summer bank holiday
					2021y / December / 27d, // Christmas Day (substitute day)
					2021y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2022a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / March / 17d, // St Patrick’s Day
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / May / 2d, // Early May bank holiday
					2022y / May / 30d, // Spring bank holiday
					2022y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2022y / August / 29d, // Summer bank holiday
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2022b = schedule::dates
				{
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / March / 17d, // St Patrick’s Day
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / May / 2d, // Early May bank holiday
					2022y / June / 2d, // Spring bank holiday
					2022y / June / 3d, // Platinum Jubilee bank holiday
					2022y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2022y / August / 29d, // Summer bank holiday
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2022c = schedule::dates
				{
					2022y / January / 3d, // New Year’s Day (substitute day)
					2022y / March / 17d, // St Patrick’s Day
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / May / 2d, // Early May bank holiday
					2022y / June / 2d, // Spring bank holiday
					2022y / June / 3d, // Platinum Jubilee bank holiday
					2022y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2022y / August / 29d, // Summer bank holiday
					2022y / September / 19d, // Bank Holiday for the State Funeral of Queen Elizabeth II
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (substitute day)
				};

				const auto _2023a = schedule::dates
				{
					// from the rules (see _make_generated_schedule_0), as if there was no announcement
					2023y / January / 2d, // New Year’s Day (substitute day)
					2023y / March / 17d, // St Patrick’s Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 1d, // Early May bank holiday
					2023y / May / 29d, // Spring bank holiday
					2023y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2023y / August / 28d, // Summer bank holiday
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2023b = schedule::dates
				{
					2023y / January / 2d, // New Year’s Day (substitute day)
					2023y / March / 17d, // St Patrick’s Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 1d, // Early May bank holiday
					2023y / May / 8d, // Bank holiday for the coronation of King Charles III
					2023y / May / 29d, // Spring bank holiday
					2023y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2023y / August / 28d, // Summer bank holiday
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year’s Day
					2024y / March / 18d, // St Patrick’s Day (substitute day)
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / May / 6d, // Early May bank holiday
					2024y / May / 27d, // Spring bank holiday
					2024y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2024y / August / 26d, // Summer bank holiday
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year’s Day
					2025y / March / 17d, // St Patrick’s Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday
					2025y / May / 5d, // Early May bank holiday
					2025y / May / 26d, // Spring bank holiday
					2025y / July / 14d, // Battle of the Boyne (Orangemen’s Day) (substitute day)
					2025y / August / 25d, // Summer bank holiday
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year’s Day
					2026y / March / 17d, // St Patrick’s Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / May / 4d, // Early May bank holiday
					2026y / May / 25d, // Spring bank holiday
					2026y / July / 13d, // Battle of the Boyne (Orangemen’s Day) (substitute day)
					2026y / August / 31d, // Summer bank holiday
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year’s Day
					2027y / March / 17d, // St Patrick’s Day
					2027y / March / 26d, // Good Friday
					2027y / March / 29d, // Easter Monday
					2027y / May / 3d, // Early May bank holiday
					2027y / May / 31d, // Spring bank holiday
					2027y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2027y / August / 30d, // Summer bank holiday
					2027y / December / 27d, // Christmas Day (substitute day)
					2027y / December / 28d, // Boxing Day (substitute day)
				};

				const auto _2028 = schedule::dates
				{
					2028y / January / 3d, // New Year’s Day (substitute day)
					2028y / March / 17d, // St Patrick’s Day
					2028y / April / 14d, // Good Friday
					2028y / April / 17d, // Easter Monday
					2028y / May / 1d, // Early May bank holiday
					2028y / May / 29d, // Spring bank holiday
					2028y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2028y / August / 28d, // Summer bank holiday
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year’s Day
					2029y / March / 19d, // St Patrick’s Day (substitute day)
					2029y / March / 30d, // Good Friday
					2029y / April / 2d, // Easter Monday
					2029y / May / 7d, // Early May bank holiday
					2029y / May / 28d, // Spring bank holiday
					2029y / July / 12d, // Battle of the Boyne (Orangemen’s Day)
					2029y / August / 27d, // Summer bank holiday
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};


				static auto _make_known_schedule(
					std::initializer_list<schedule::dates> years
				) -> schedule
				{
					auto holidays = schedule::dates{};
					for (const auto& y : years)
						holidays.insert(y.cbegin(), y.cend());

					return schedule{
						days_period{ 2012y / FirstDayOfJanuary, 2029y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				static auto _make_known_schedule_0() -> schedule // before 75th anniversary of VE Day
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after 75th anniversary of VE Day
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Queen’s Platinum Jubilee
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after State Funeral of Queen Elizabeth II
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after coronation of King Charles III
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				// 0 - the rules before any of the announcements, used by all the versions so far (0 to 4), as all the announcements were one-offs
				// (a new rule would make a new generated schedule, with the number of its announcement)
				static auto _make_generated_schedule_0() -> schedule
				{
					const auto StPatricsDay = named_holiday{ March / 17d };
					const auto EarlyMayBankHoliday = weekday_indexed_holiday{ May / Monday[1] };
					const auto SpringBankHoliday = weekday_last_holiday{ May / Monday[last] };
					const auto OrangemensDay = named_holiday{ July / 12d };
					const auto SummerBankHoliday = weekday_last_holiday{ August / Monday[last] };

					const auto rules = annual_holiday_storage{
						&NewYearsDay,
						&StPatricsDay,
						&GoodFriday,
						&EasterMonday,
						&EarlyMayBankHoliday,
						&SpringBankHoliday,
						&OrangemensDay,
						&SummerBankHoliday,
						&ChristmasDay,
						&BoxingDay
					};

					const auto s = make_holiday_schedule(
						years_period{ 2030y, Epoch.get_until().year() },
						rules
					);

					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Following);

					return cal.get_schedule();
				}

			}


			auto make_Northern_Ireland_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Northern_Ireland::_make_known_schedule_0() +
					Northern_Ireland::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Northern_Ireland::_make_known_schedule_1() +
					Northern_Ireland::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Northern_Ireland::_make_known_schedule_2() +
					Northern_Ireland::_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Northern_Ireland::_make_known_schedule_3() +
					Northern_Ireland::_make_generated_schedule_0()
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					Northern_Ireland::_make_known_schedule_4() +
					Northern_Ireland::_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2019y / June / 7d, std::move(cal1) },
					{ 2020y / November / 12d, std::move(cal2) },
					{ 2022y / September / 10d, std::move(cal3) },
					{ 2022y / November / 6d, std::move(cal4) },
				};
			}



			// Europe/MPC: the days of the scheduled MPC announcements on Bank Rate (the schedule holds the days without an announcement)
			// only scheduled announcements are included (as used by futures and swaps), not unscheduled ones (e.g. the Bank Rate cuts announced on 11 and 19 March 2020)
			// the dates are announced year by year and there is no rule beyond them, so there is no generated part:
			// each version has the years known on its date and ends at the end of the furthest year announced (see static_data.h)
			// sources: Bank of England news releases (https://www.bankofengland.co.uk/news/..., retrieved 21 December 2026), named for each version below
			namespace MPC
			{

				const auto _2012 = schedule::dates{
					2012y / January / 12d,
					2012y / February / 9d,
					2012y / March / 8d,
					2012y / April / 5d,
					2012y / May / 10d,
					2012y / June / 7d,
					2012y / July / 5d,
					2012y / August / 2d,
					2012y / September / 6d,
					2012y / October / 4d,
					2012y / November / 8d,
					2012y / December / 6d,
				};

				const auto _2013 = schedule::dates{
					2013y / January / 10d,
					2013y / February / 7d,
					2013y / March / 7d,
					2013y / April / 4d,
					2013y / May / 9d,
					2013y / June / 6d,
					2013y / July / 4d,
					2013y / August / 1d,
					2013y / September / 5d,
					2013y / October / 10d, // the meeting was on Wednesday 9 October, the announcement on Thursday 10 October
					2013y / November / 7d,
					2013y / December / 5d,
				};

				const auto _2014 = schedule::dates{
					2014y / January / 9d,
					2014y / February / 6d,
					2014y / March / 6d,
					2014y / April / 10d, // the meeting was on Wednesday 9 April, the announcement on Thursday 10 April
					2014y / May / 8d,
					2014y / June / 5d,
					2014y / July / 10d,
					2014y / August / 7d,
					2014y / September / 4d,
					2014y / October / 9d, // the meeting was on Wednesday 8 October, the announcement on Thursday 9 October
					2014y / November / 6d,
					2014y / December / 4d,
				};

				const auto _2015 = schedule::dates{
					2015y / January / 8d,
					2015y / February / 5d,
					2015y / March / 5d,
					2015y / April / 9d,
					2015y / May / 11d, // Monday: "Because the scheduled date for the May 2015 general election falls on a day when the MPC meeting would usually
					// take place, the meeting will be deferred by 24 hours to Thursday afternoon and Friday morning. The decision would be
					// announced at 12 noon on the Monday after the election, as previously published."
					2015y / June / 4d,
					2015y / July / 9d,
					2015y / August / 6d,
					2015y / September / 10d,
					2015y / October / 8d,
					2015y / November / 5d,
					2015y / December / 10d,
				};

				const auto _2016a = schedule::dates{ // twelve meetings
					2016y / January / 14d,
					2016y / February / 4d,
					2016y / March / 17d,
					2016y / April / 14d,
					2016y / May / 12d,
					2016y / June / 16d,
					2016y / July / 14d,
					2016y / August / 4d,
					2016y / September / 15d,
					2016y / October / 13d,
					2016y / November / 3d,
					2016y / December / 15d,
				};

				const auto _2016b = schedule::dates{ // 13 October dropped (eight meetings a year from then on)
					2016y / January / 14d,
					2016y / February / 4d,
					2016y / March / 17d,
					2016y / April / 14d,
					2016y / May / 12d,
					2016y / June / 16d,
					2016y / July / 14d,
					2016y / August / 4d,
					2016y / September / 15d,
					2016y / November / 3d,
					2016y / December / 15d,
				};

				const auto _2017a = schedule::dates{ // twelve meetings
					2017y / January / 12d,
					2017y / February / 2d,
					2017y / March / 16d,
					2017y / April / 13d,
					2017y / May / 11d,
					2017y / June / 15d,
					2017y / July / 13d,
					2017y / August / 3d,
					2017y / September / 14d,
					2017y / October / 12d,
					2017y / November / 2d,
					2017y / December / 14d,
				};

				const auto _2017b = schedule::dates{ // January, April, July and October dropped
					2017y / February / 2d,
					2017y / March / 16d,
					2017y / May / 11d,
					2017y / June / 15d,
					2017y / August / 3d,
					2017y / September / 14d,
					2017y / November / 2d,
					2017y / December / 14d,
				};

				const auto _2018a = schedule::dates{
					2018y / February / 8d,
					2018y / March / 22d,
					2018y / May / 10d,
					2018y / June / 21d,
					2018y / August / 2d,
					2018y / September / 13d,
					2018y / November / 8d,
					2018y / December / 20d,
				};

				const auto _2018b = schedule::dates{ // November confirmed as 1 November
					2018y / February / 8d,
					2018y / March / 22d,
					2018y / May / 10d,
					2018y / June / 21d,
					2018y / August / 2d,
					2018y / September / 13d,
					2018y / November / 1d,
					2018y / December / 20d,
				};

				const auto _2019 = schedule::dates{
					2019y / February / 7d,
					2019y / March / 21d,
					2019y / May / 2d,
					2019y / June / 20d,
					2019y / August / 1d,
					2019y / September / 19d,
					2019y / November / 7d,
					2019y / December / 19d,
				};

				const auto _2020 = schedule::dates{
					2020y / January / 30d,
					2020y / March / 26d,
					2020y / May / 7d,
					2020y / June / 18d,
					2020y / August / 6d,
					2020y / September / 17d,
					2020y / November / 5d,
					2020y / December / 17d,
				};

				const auto _2021 = schedule::dates{
					2021y / February / 4d,
					2021y / March / 18d,
					2021y / May / 6d,
					2021y / June / 24d,
					2021y / August / 5d,
					2021y / September / 23d,
					2021y / November / 4d,
					2021y / December / 16d,
				};

				const auto _2022a = schedule::dates{
					2022y / February / 3d,
					2022y / March / 17d,
					2022y / May / 5d,
					2022y / June / 16d,
					2022y / August / 4d,
					2022y / September / 15d,
					2022y / November / 3d,
					2022y / December / 15d,
				};

				const auto _2022b = schedule::dates{ // September postponed by a week (national mourning)
					2022y / February / 3d,
					2022y / March / 17d,
					2022y / May / 5d,
					2022y / June / 16d,
					2022y / August / 4d,
					2022y / September / 22d,
					2022y / November / 3d,
					2022y / December / 15d,
				};

				const auto _2023 = schedule::dates{
					2023y / February / 2d,
					2023y / March / 23d,
					2023y / May / 11d,
					2023y / June / 22d,
					2023y / August / 3d,
					2023y / September / 21d,
					2023y / November / 2d,
					2023y / December / 14d,
				};

				const auto _2024 = schedule::dates{
					2024y / February / 1d,
					2024y / March / 21d,
					2024y / May / 9d,
					2024y / June / 20d,
					2024y / August / 1d,
					2024y / September / 19d,
					2024y / November / 7d,
					2024y / December / 19d,
				};

				const auto _2025 = schedule::dates{
					2025y / February / 6d,
					2025y / March / 20d,
					2025y / May / 8d,
					2025y / June / 19d,
					2025y / August / 7d,
					2025y / September / 18d,
					2025y / November / 6d,
					2025y / December / 18d,
				};

				const auto _2026 = schedule::dates{
					2026y / February / 5d,
					2026y / March / 19d,
					2026y / April / 30d,
					2026y / June / 18d,
					2026y / July / 30d,
					2026y / September / 17d,
					2026y / November / 5d,
					2026y / December / 17d,
				};

				const auto _2027 = schedule::dates{
					2027y / February / 4d,
					2027y / March / 18d,
					2027y / April / 29d,
					2027y / June / 17d,
					2027y / July / 29d,
					2027y / September / 16d,
					2027y / November / 4d,
					2027y / December / 16d,
				};

				const auto _2028 = schedule::dates{
					2028y / February / 3d,
					2028y / March / 9d,
					2028y / April / 27d,
					2028y / June / 15d,
					2028y / August / 3d,
					2028y / September / 21d,
					2028y / November / 2d,
					2028y / December / 14d,
				};


				// a version with the given years, known from the beginning of Epoch to the end of the last year announced
				static auto _make_calendar(
					const year& until,
					std::initializer_list<schedule::dates> years
				) -> calendar
				{
					auto meeting_dates = schedule::dates{};
					for (const auto& y : years)
						meeting_dates.insert(y.cbegin(), y.cend());

					const auto s = schedule{
						days_period{ Epoch.get_from(), until / LastDayOfDecember },
						std::move(meeting_dates)
					};

					return calendar{ NoWeekend, ~s }; // the schedule of the calendar holds the days without an announcement
				}

			}


			auto make_MPC_calendar_versions() -> _calendar_versions
			{
				// a confirmation without a change is still listed (it is a decision of the maintainers),
				// the registry removes the versions equal to the previous one (see _remove_duplicate_versions)

				return {
					// 21 September 2011 "Monetary Policy Committee Dates for 2012 and Provisional Dates for 2013" (news/2011/september/mpc-dates-for-2012-and-provisional-dates-for-2013),
					// known at the beginning of Epoch
					{ Epoch.get_from(), MPC::_make_calendar(2013y, { MPC::_2012, MPC::_2013 }) },

					// 19 September 2012 "Monetary Policy Committee dates for 2013 and 2014" (news/2012/september/monetary-policy-committee-dates-for-2013-and-2014,
					// the dates are in an image in the PDF): 2013 confirmed (as provisional), 2014 provisional
					{ 2012y / September / 19d, MPC::_make_calendar(2014y, { MPC::_2012, MPC::_2013, MPC::_2014 }) },

					// 18 September 2013 "Monetary Policy Committee dates for 2014 and provisional dates for 2015" (news/2013/september/mpc-dates-for-2014-and-provisional-dates-for-2015):
					// 2014 confirmed (as provisional), 2015 provisional
					{ 2013y / September / 18d, MPC::_make_calendar(2015y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015 }) },

					// 17 September 2014 "Monetary Policy Committee dates for 2015 and provisional dates for 2016" (news/2014/september/mpc-dates-for-2015-and-provisional-dates-for-2016):
					// 2015 confirmed (as provisional), 2016 provisional
					// to be checked: the PDF published now (and a copy found by the author) is the version updated after "Transparency and Accountability at the Bank of England"
					// (11 December 2014), where "the MPC has updated its provisional schedule for 2016 (Annex 1)", so the 2016 dates first published on 17 September 2014
					// are not known for sure: the updated dates are used from 17 September 2014, and a separate version from 11 December 2014 should be added
					// if the original release is found (e.g. on the Wayback Machine, captured between 17 September and 10 December 2014)
					{ 2014y / September / 17d, MPC::_make_calendar(2016y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016a }) },

					// 24 September 2015 "Monetary Policy Committee publication dates for 2016 and provisional dates for 2017" (news/2015/september/mpc-publication-dates-for-2016-and-provisional-dates-for-2017):
					// 2016 confirmed, 2017 provisional (twelve meetings, the four in January, April, July and October to be dropped once the law changes)
					{ 2015y / September / 24d, MPC::_make_calendar(2017y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016a, MPC::_2017a }) },

					// 9 May 2016 "Confirmation of changes to the Monetary Policy Committee meeting schedule" (news/2016/may/confirmation-of-changes-to-the-mpc-meeting-schedule),
					// after Royal Assent to the Bank of England and Financial Services Act 2016 on 4 May 2016: "the scheduled MPC meeting ending on 13 October will be the first to be dropped",
					// and the meetings provisionally planned for January, April, July and October 2017 removed
					{ 2016y / May / 9d, MPC::_make_calendar(2017y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b }) },

					// 15 September 2016 "Monetary Policy Committee announcement dates for 2017 and 2018" (news/2016/september/mpc-announcement-dates-for-2017-and-2018):
					// 2017 confirmed, 2018 provisional
					{ 2016y / September / 15d, MPC::_make_calendar(2018y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018a }) },

					// 14 September 2017 "Monetary Policy Committee dates for 2018 and provisional dates for 2019" (news/2017/september/mpc-dates-for-2018-and-provisional-dates-for-2019):
					// 2018 confirmed apart from November ("Thursday 1 or Thursday 8 November", depending on an ONS consultation), 2019 provisional
					// to be decided: how to represent "1 or 8 November" - for now 8 November (the date already published) is kept until it was changed
					{ 2017y / September / 14d, MPC::_make_calendar(2019y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018a, MPC::_2019 }) },

					// 19 October 2017 "Updated Monetary Policy Committee dates for 2018" (news/2017/october/updated-monetary-policy-committee-dates-for-2018):
					// November 2018 confirmed as 1 November
					{ 2017y / October / 19d, MPC::_make_calendar(2019y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019 }) },

					// 13 September 2018 "Monetary Policy Committee dates for 2019" (news/2018/september/monetary-policy-committee-dates-for-2019): 2019 confirmed
					{ 2018y / September / 13d, MPC::_make_calendar(2019y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019 }) },

					// 1 November 2018 "Provisional Monetary Policy Committee dates for 2020" (news/2018/november/provisional-mpc-dates-for-2020)
					{ 2018y / November / 1d, MPC::_make_calendar(2020y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020 }) },

					// 19 September 2019 "Monetary Policy Committee dates for 2020" (news/2019/september/monetary-policy-committee-dates-for-2020): 2020 confirmed
					{ 2019y / September / 19d, MPC::_make_calendar(2020y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020 }) },

					// 19 December 2019 "Monetary Policy Committee dates for 2021" (news/2019/december/mpc-dates-for-2021): 2021 provisional
					{ 2019y / December / 19d, MPC::_make_calendar(2021y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021 }) },

					// 17 September 2020 "Monetary Policy Committee dates for 2021" (news/2020/september/monetary-policy-committee-dates-for-2021): 2021 confirmed, 2022 provisional
					{ 2020y / September / 17d, MPC::_make_calendar(2022y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022a }) },

					// 23 September 2021 "Monetary Policy Committee dates for 2022" (news/2021/september/monetary-policy-committee-dates-for-2022): 2022 confirmed
					{ 2021y / September / 23d, MPC::_make_calendar(2022y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022a }) },

					// 16 December 2021 "Monetary Policy Committee dates for 2023" (news/2021/december/mpc-dates-for-2023): 2023 provisional
					{ 2021y / December / 16d, MPC::_make_calendar(2023y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022a, MPC::_2023 }) },

					// 9 September 2022 "MPC announcement postponed to 12pm 22 September 2022" (news/2022/september/mpc-announcement-postponed):
					// "In light of the period of national mourning now being observed in the United Kingdom, the September 2022 meeting of the Monetary Policy Committee has been postponed for a period of one week"
					{ 2022y / September / 9d, MPC::_make_calendar(2023y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023 }) },

					// 22 September 2022 "Monetary Policy Committee dates for 2023" (news/2022/september/monetary-policy-committee-dates-for-2023): 2023 confirmed
					{ 2022y / September / 22d, MPC::_make_calendar(2023y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023 }) },

					// 15 December 2022 "Monetary Policy Committee dates for 2024" (news/2022/december/mpc-dates-for-2024): 2024 provisional
					{ 2022y / December / 15d, MPC::_make_calendar(2024y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024 }) },

					// 21 September 2023 "Monetary Policy Committee dates for 2024" (news/2023/september/mpc-confirmed-dates-for-2024): 2024 confirmed
					{ 2023y / September / 21d, MPC::_make_calendar(2024y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024 }) },

					// 14 December 2023 "Monetary Policy Committee dates for 2025" (news/2023/december/mpc-dates-for-2025): 2025 provisional
					{ 2023y / December / 14d, MPC::_make_calendar(2025y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025 }) },

					// 19 September 2024 "Monetary Policy Committee dates for 2025" (news/2024/september/monetary-policy-committee-dates-for-2025): 2025 confirmed
					{ 2024y / September / 19d, MPC::_make_calendar(2025y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025 }) },

					// 19 December 2024 "Monetary Policy Committee dates for 2026" (news/2024/december/mpc-dates-for-2026): 2026 provisional
					{ 2024y / December / 19d, MPC::_make_calendar(2026y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026 }) },

					// 18 September 2025 "Monetary Policy Committee dates for 2026" (news/2025/september/monetary-policy-committee-dates-for-2026): 2026 confirmed
					{ 2025y / September / 18d, MPC::_make_calendar(2026y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026 }) },

					// 18 December 2025 "Monetary Policy Committee dates for 2027" (news/2025/december/mpc-dates-for-2027): 2027 provisional
					{ 2025y / December / 18d, MPC::_make_calendar(2027y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026, MPC::_2027 }) },

					// 17 September 2026 "Monetary Policy Committee dates for 2027" (news/2026/september/mpc-dates-for-2027): 2027 confirmed
					{ 2026y / September / 17d, MPC::_make_calendar(2027y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026, MPC::_2027 }) },

					// 17 December 2026 "Monetary Policy Committee dates for 2028" (news/2026/december/mpc-dates-for-2028): 2028 provisional
					{ 2026y / December / 17d, MPC::_make_calendar(2028y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026, MPC::_2027, MPC::_2028 }) },
				};
			}

		}

	}

}
