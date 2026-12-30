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

#include <known_schedule.h>

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <holiday_adjusters.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		using _registry::make_known_schedule;


		namespace UK
		{
		
			// the calendars are named by the capitals (as the time zones are), but the bank holidays are of the whole countries:
			// London - England, Cardiff - Wales, Edinburgh - Scotland, Belfast - Northern Ireland
			//
			// the law: the Banking and Financial Dealings Act 1971, s. 1 and Schedule 1 (https://www.legislation.gov.uk/ukpga/1971/80/schedule/1, retrieved on December 30, 2026;
			// no outstanding effects), with a paragraph for each of England and Wales (para. 1), Scotland (para. 2, with St Andrew's Day from the
			// St Andrew's Day Bank Holiday (Scotland) Act 2007) and Northern Ireland (para. 3); the other days (e.g. New Year's Day and the Early May bank holiday
			// in England, Wales and Northern Ireland, and 12 July in Northern Ireland), the days in place of those on a weekend, and the one-off days
			// are appointed by royal proclamations under s. 1(2) and s. 1(3), published in The Gazette (e.g. https://www.thegazette.co.uk/notice/4918073 for 2026);
			// Good Friday and Christmas Day are holidays by common law in England, Wales and Northern Ireland, and are on the lists of the bank holidays too
			//
			// the lists of each year: https://www.gov.uk/bank-holidays, whose data (https://www.gov.uk/bank-holidays.json) has every year from 2012
			// in one or another of its captures by the UK Government Web Archive (all checked against the lists here on December 30, 2026):
			// - 2012 to 2020 as published on January 3, 2019 (https://webarchive.nationalarchives.gov.uk/ukgwa/20190103081956/https://www.gov.uk/bank-holidays.json),
			//   before the 75th anniversary of VE Day was announced
			// - 2016 to 2022 as published on December 31, 2020 (https://webarchive.nationalarchives.gov.uk/ukgwa/20201231172226/https://www.gov.uk/bank-holidays.json)
			// - 2017 to 2023 as published on October 31, 2022 (https://webarchive.nationalarchives.gov.uk/ukgwa/20221031171608/https://www.gov.uk/bank-holidays.json),
			//   before the coronation of King Charles III was announced
			// - 2019 to 2028 as published on January 5, 2026 (https://webarchive.nationalarchives.gov.uk/ukgwa/20260105201444/https://www.gov.uk/bank-holidays.json),
			//   before the World Cup bank holiday in Scotland was announced
			// - 2021 to 2029 as published on December 30, 2026 (https://www.gov.uk/bank-holidays.json, retrieved then)


			// Europe/London: the bank holidays in England
			namespace London
			{

				// each announcement makes a new version of the calendar, numbered in the order of the announcements (0 is before any of them, see static_data.h):
				// 1 - Millennium Eve (_1999) - announced on 3 June 1998 - https://hansard.parliament.uk/Commons/1998-06-03/debates/a62c58b8-642b-4c7a-8727-93fee4d70e00/MillenniumBankHoliday
				// 2 - Queen's Golden Jubilee (_2002) - announced on 23 November 2000 - https://api.parliament.uk/historic-hansard/written-answers/2000/nov/23/her-majesty-the-queen (HC Deb 23 November 2000 vol 357 cc294-5W)
				// 3 - Queen's Diamond Jubilee (_2012) - announced on 5 January 2010 - https://hansard.parliament.uk/Commons/2010-01-05/debates/10010528000003/Queen%E2%80%99SDiamondJubilee (a statement to the House of Commons; the same day in the House of Lords)
				// 4 - Royal wedding (_2011b) - announced on 23 November 2010 - https://www.gov.uk/government/news/pm-welcomes-announcement-of-date-for-royal-wedding
				// 5 - 75th anniversary of VE Day (_2020) - announced on 7 June 2019 - https://www.gov.uk/government/news/2020-may-bank-holiday-will-be-moved-to-mark-75th-anniversary-of-ve-day
				// 6 - Queen’s Platinum Jubilee (_2022a) - announced on 12 November 2020 - https://www.gov.uk/government/news/extra-bank-holiday-to-mark-the-queens-platinum-jubilee-in-2022
				// 7 - State Funeral of Queen Elizabeth II (_2022b) - announced on 10 September 2022 - https://www.gov.uk/government/news/bank-holiday-announced-for-her-majesty-queen-elizabeth-iis-state-funeral-on-monday-19-september
				// 8 - coronation of King Charles III (_2023) - announced on 6 November 2022 - https://www.gov.uk/government/news/bank-holiday-proclaimed-in-honour-of-the-coronation-of-his-majesty-king-charles-iii
				//
				// the known schedule of a version ends with the year when the next version came (or with the furthest year announced), and the later years are generated (see static_data.h);
				// a year which has different lists in the known schedules of different versions has a list for each of them (a, then b)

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

				const auto _1999 = schedule::dates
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

				const auto _2002 = schedule::dates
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

				const auto _2012 = schedule::dates
				{
					// from https://www.gov.uk/bank-holidays (for this and the later years: see the lists of each year at the top of namespace UK)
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

				const auto _2020 = schedule::dates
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

				const auto _2022b = schedule::dates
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

				const auto _2023 = schedule::dates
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


				static auto _make_known_schedule_0() -> schedule // before Millennium Eve
				{
					return make_known_schedule({
						_1997, _1998,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Millennium Eve
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Queen's Golden Jubilee
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after Queen's Diamond Jubilee
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011a, _2012,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after Royal wedding
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after 75th anniversary of VE Day
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after Queen’s Platinum Jubilee
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after State Funeral of Queen Elizabeth II
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b,
					});
				}

				static auto _make_known_schedule_8() -> schedule // after coronation of King Charles III
				{
					return make_known_schedule({
						_1997, _1998, _1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				// 0 - the rules before any of the announcements, used by all the versions so far (0 to 8), as all the announcements were one-offs
				// (a new rule would make a new generated schedule, with the number of its announcement)
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					constexpr auto EarlyMayBankHoliday = weekday_indexed_holiday{ May / Monday[1] };
					constexpr auto SpringBankHoliday = weekday_last_holiday{ May / Monday[last] };
					constexpr auto SummerBankHoliday = weekday_last_holiday{ August / Monday[last] };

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
						period,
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


			auto make_London_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_0() +
					London::_make_generated_schedule_0(years_period{ 1999y, Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_1() +
					London::_make_generated_schedule_0(years_period{ 2001y, Epoch.get_until().year() })
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_2() +
					London::_make_generated_schedule_0(years_period{ 2011y, Epoch.get_until().year() })
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_3() +
					London::_make_generated_schedule_0(years_period{ 2013y, Epoch.get_until().year() })
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_4() +
					London::_make_generated_schedule_0(years_period{ 2020y, Epoch.get_until().year() })
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_5() +
					London::_make_generated_schedule_0(years_period{ 2021y, Epoch.get_until().year() })
				};

				auto cal6 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_6() +
					London::_make_generated_schedule_0(years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal7 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_7() +
					London::_make_generated_schedule_0(years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal8 = calendar{
					SaturdaySundayWeekend,
					London::_make_known_schedule_8() +
					London::_make_generated_schedule_0(years_period{ 2030y, Epoch.get_until().year() })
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



			// Europe/Cardiff: the bank holidays in Wales, which are the same as in England: the Act has one paragraph for England and Wales (Schedule 1, para. 1),
			// the proclamations appoint their days for England and Wales together, and https://www.gov.uk/bank-holidays has one list for England and Wales
			auto make_Cardiff_calendar_versions() -> calendar_versions
			{
				return make_London_calendar_versions();
			}



			// Europe/Edinburgh: the bank holidays in Scotland
			namespace Edinburgh
			{

				// the announcements (numbered in their order, as for England above, which has the sources unless given here; Queen's Diamond Jubilee in 2012 is already in 0):
				// 1 - 75th anniversary of VE Day (_2020b) - announced on 7 June 2019
				// 2 - Queen’s Platinum Jubilee (_2022b) - announced on 12 November 2020
				// 3 - State Funeral of Queen Elizabeth II (_2022c) - announced on 10 September 2022
				// 4 - coronation of King Charles III (_2023b) - announced on 6 November 2022
				// 5 - World Cup bank holiday (_2026b) - announced on 5 February 2026 - https://www.gov.scot/news/world-cup-bank-holiday-confirmed/

				const auto _2012 = schedule::dates
				{
					// from https://www.gov.uk/bank-holidays (for this and the later years: see the lists of each year at the top of namespace UK)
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
					// as published before the announcement (on January 3, 2019, see the lists of each year at the top of namespace UK), the same as the rules give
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
					// (no list for 2022 is known from before it: its last capture before then, on October 30, 2020, went only to 2021:
					// https://webarchive.nationalarchives.gov.uk/ukgwa/20201030155014/https://www.gov.uk/bank-holidays.json)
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
					// as published before the announcement (on October 31, 2022, see the lists of each year at the top of namespace UK), the same as the rules give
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
					// as published before the announcement (on January 5, 2026, see the lists of each year at the top of namespace UK)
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


				static auto _make_known_schedule_0() -> schedule // before 75th anniversary of VE Day
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after 75th anniversary of VE Day
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Queen’s Platinum Jubilee
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after State Funeral of Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023a, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after coronation of King Charles III
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026a, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after World Cup bank holiday
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026b, _2027, _2028, _2029,
					});
				}

				// 0 - the rules before any of the announcements, used by all the versions so far (0 to 5), as all the announcements were one-offs
				// (a new rule would make a new generated schedule, with the number of its announcement)
				static auto _make_generated_schedule_0() -> schedule
				{
					constexpr auto SecondJanuary = offset_holiday{ &NewYearsDay, days{ 1 } };
					constexpr auto EarlyMayBankHoliday = weekday_indexed_holiday{ May / Monday[1] };
					constexpr auto SpringBankHoliday = weekday_last_holiday{ May / Monday[last] };
					constexpr auto SummerBankHoliday = weekday_indexed_holiday{ August / Monday[1] };
					constexpr auto StAndrewsDay = named_holiday{ November / 30d };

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


			auto make_Edinburgh_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Edinburgh::_make_known_schedule_0() +
					Edinburgh::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Edinburgh::_make_known_schedule_1() +
					Edinburgh::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Edinburgh::_make_known_schedule_2() +
					Edinburgh::_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Edinburgh::_make_known_schedule_3() +
					Edinburgh::_make_generated_schedule_0()
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					Edinburgh::_make_known_schedule_4() +
					Edinburgh::_make_generated_schedule_0()
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					Edinburgh::_make_known_schedule_5() +
					Edinburgh::_make_generated_schedule_0()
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



			// Europe/Belfast: the bank holidays in Northern Ireland
			namespace Belfast
			{

				// the announcements (numbered in their order, as for England above, which has the sources; Queen's Diamond Jubilee in 2012 is already in 0):
				// 1 - 75th anniversary of VE Day (_2020b) - announced on 7 June 2019
				// 2 - Queen’s Platinum Jubilee (_2022b) - announced on 12 November 2020
				// 3 - State Funeral of Queen Elizabeth II (_2022c) - announced on 10 September 2022
				// 4 - coronation of King Charles III (_2023b) - announced on 6 November 2022

				const auto _2012 = schedule::dates
				{
					// from https://www.gov.uk/bank-holidays (for this and the later years: see the lists of each year at the top of namespace UK)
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
					// as published before the announcement (on January 3, 2019, see the lists of each year at the top of namespace UK), the same as the rules give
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
					// (no list for 2022 is known from before it: its last capture before then, on October 30, 2020, went only to 2021:
					// https://webarchive.nationalarchives.gov.uk/ukgwa/20201030155014/https://www.gov.uk/bank-holidays.json)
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
					// as published before the announcement (on October 31, 2022, see the lists of each year at the top of namespace UK), the same as the rules give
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


				static auto _make_known_schedule_0() -> schedule // before 75th anniversary of VE Day
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020a, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after 75th anniversary of VE Day
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Queen’s Platinum Jubilee
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after State Funeral of Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023a, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after coronation of King Charles III
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022c, _2023b, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}

				// 0 - the rules before any of the announcements, used by all the versions so far (0 to 4), as all the announcements were one-offs
				// (a new rule would make a new generated schedule, with the number of its announcement)
				static auto _make_generated_schedule_0() -> schedule
				{
					constexpr auto StPatricsDay = named_holiday{ March / 17d };
					constexpr auto EarlyMayBankHoliday = weekday_indexed_holiday{ May / Monday[1] };
					constexpr auto SpringBankHoliday = weekday_last_holiday{ May / Monday[last] };
					constexpr auto OrangemensDay = named_holiday{ July / 12d };
					constexpr auto SummerBankHoliday = weekday_last_holiday{ August / Monday[last] };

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


			auto make_Belfast_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Belfast::_make_known_schedule_0() +
					Belfast::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Belfast::_make_known_schedule_1() +
					Belfast::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Belfast::_make_known_schedule_2() +
					Belfast::_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Belfast::_make_known_schedule_3() +
					Belfast::_make_generated_schedule_0()
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					Belfast::_make_known_schedule_4() +
					Belfast::_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2019y / June / 7d, std::move(cal1) },
					{ 2020y / November / 12d, std::move(cal2) },
					{ 2022y / September / 10d, std::move(cal3) },
					{ 2022y / November / 6d, std::move(cal4) },
				};
			}

		}

	}

}
