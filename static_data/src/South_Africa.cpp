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
#include <weekend.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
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

		using _registry::make_known_schedule;


		namespace South_Africa
		{

			// the public holidays are national, the same in all the provinces, so there is one calendar for the whole country (Africa/Johannesburg in tzdata);
			// section 2A of the Public Holidays Act also allows a holiday for a part of the country, but no such holiday was found - if there is one, this calendar should follow Gauteng

			// the Public Holidays Act (Act 36 of 1994), section 2(1): "The days mentioned in Schedule 1 shall be public holidays, and whenever any public holiday
			// falls on a Sunday, the following Monday shall be a public holiday" (https://www.gov.za/sites/default/files/gcis_document/201409/act36of1994.pdf), so:
			// - a holiday falling on a Sunday remains a public holiday, and the Monday is one as well (https://www.gov.za/about-sa/public-holidays, retrieved on 27 December 2026,
			//   lists both, e.g. 9 and 10 August 2026)
			// - if that Monday is already a public holiday no other day is added: when 25 December is a Sunday the Monday is the Day of Goodwill, and 27 December
			//   is a public holiday only if it is declared (as it was in 2011, 2016 and 2022)
			// - a holiday falling on a Saturday is not moved, and no other day is added

			constexpr auto _HumanRightsDay = named_holiday{ March / 21d };
			constexpr auto _FreedomDay = named_holiday{ April / 27d };
			constexpr auto _WorkersDay = named_holiday{ May / 1d };
			constexpr auto _YouthDay = named_holiday{ June / 16d };
			constexpr auto _NationalWomensDay = named_holiday{ August / 9d };
			constexpr auto _HeritageDay = named_holiday{ September / 24d };
			constexpr auto _DayOfReconciliation = named_holiday{ December / 16d };

			// the announcements (numbered in their order, 0 is before any of them, see static_data.h),
			// all are one-off holidays declared by the President under section 2A of the Public Holidays Act:
			// 1 - National and Provincial Elections (_2014b) - declared on 21 February 2014 - https://www.gov.za/news/media-statements/president-jacob-zuma-signs-election-date-proclamation-21-feb-2014
			//     (Proclamation 13 of 2014, Government Gazette 37376, 25 February 2014 - https://www.gov.za/sites/default/files/gcis_document/201409/37376proc13.pdf)
			// 2 - Local Government Elections (_2016b) - declared on 24 June 2016 - https://www.gov.za/speeches/president-jacob-zuma-declares-3-august-2016-public-holiday-24-jun-2016-0000
			//     (Proclamation 45 of 2016, Government Gazette 40125, 8 July 2016 - https://www.gov.za/sites/default/files/gcis_document/201607/40125proc-45.pdf)
			//     to be checked: a media release of the Reserve Bank which already says that it was declared has the date of 17 June 2016
			//     (https://www.resbank.co.za/en/home/publications/publication-detail-pages/media-releases/2016/7346), but no earlier announcement was found
			// 3 - 27 December 2016, in lieu of Christmas Day (_2016c) - declared on 19 September 2016 - https://www.gov.za/speeches/president-jacob-zuma-declares-27-december-2016-public-holiday-19-sep-2016-0000
			//     (Proclamation 58 of 2016, Government Gazette 40346, 14 October 2016 - https://www.gov.za/sites/default/files/gcis_document/201610/40346proc58.pdf)
			// 4 - National and Provincial Elections (_2019b) - declared on 26 February 2019 - https://www.gov.za/speeches/president-ramaphosa-signs-proclamation-election-date-26-feb-2019-0000
			//     (Proclamation 9 of 2019, Government Gazette 42250, 26 February 2019 - https://www.gov.za/sites/default/files/gcis_document/201902/42250proc9.pdf)
			// 5 - Local Government Elections (_2021b) - declared on 11 October 2021 - https://www.timeslive.co.za/politics/2021-10-11-voting-day-on-november-1-will-be-a-public-holiday/
			//     (the statement on the website of the Presidency has the date of the next day - https://presidency.gov.za/node/993;
			//     Proclamation 38 of 2021, Government Gazette 45354, 22 October 2021 - https://www.acts.co.za/public-holidays-act-1994/pn38_proclamation_notice_38_of.php)
			// 6 - 27 December 2022, in lieu of Christmas Day (_2022b) - announced on 8 December 2022 - https://www.gov.za/speeches/president-cyril-ramaphosa-declares-27-december-public-holiday-8-dec-2022-0000
			//     (Proclamation 108 of 2022, Government Gazette 47753 - https://www.gov.za/sites/default/files/gcis_document/202212/47753proc108.pdf)
			// 7 - Rugby World Cup Win (_2023b) - announced on 30 October 2023, in the President's address to the nation - https://www.sanews.gov.za/node/66156
			//     (Proclamation 143 of 2023, Government Gazette 49773, 28 November 2023 - https://www.gov.za/sites/default/files/gcis_document/202311/49773pr143.pdf)
			// 8 - National Elections (_2024b) - declared on 23 February 2024 - https://www.gov.za/news/media-statements/president-cyril-ramaphosa-proclaims-election-date-and-public-holiday-23-feb
			//     (Proclamation 157 of 2024, Government Gazette 50165, 23 February 2024; the date of the elections was announced on 20 February 2024, but not the public holiday)
			// 9 - Local Government Elections (_2026b) - declared on 8 September 2026 - https://www.gov.za/sites/default/files/gcis_document/202609/55352-rg12046pr346.pdf
			//     (Proclamation 346 of 2026, Government Gazette 55352, 8 September 2026; Presidency statement on 15 September)

			// the known dates are from the lists of public holidays in the school calendars, which the Department of Basic Education publishes in the Government Gazette
			// for each year, 1 to 2 years ahead (so without the holidays declared later; the lists also have school holidays, which are left out here);
			// the lists sometimes leave out the Monday after a Sunday holiday (2017 and 2021), which is a public holiday by the Act - these days are added, with a comment
			// (from 28 April 2022, when ZARONIA started, its history has the same holidays on a weekday)

			const auto _2012 = schedule::dates
			{
				// from https://www.gov.za/about-sa/2012-school-calendar (from the calendar published on 26 March 2010, Government Gazette 33058)
				2012y / January / 1d, // New Year's Day
				2012y / January / 2d, // New Year's Day (Observed)
				2012y / March / 21d, // Human Rights Day
				2012y / April / 6d, // Good Friday
				2012y / April / 9d, // Family Day
				2012y / April / 27d, // Freedom Day
				2012y / May / 1d, // Workers' Day
				2012y / June / 16d, // Youth Day
				2012y / August / 9d, // National Women's Day
				2012y / September / 24d, // Heritage Day
				2012y / December / 16d, // Day of Reconciliation
				2012y / December / 17d, // Day of Reconciliation (Observed)
				2012y / December / 25d, // Christmas Day
				2012y / December / 26d, // Day of Goodwill
			};

			const auto _2013 = schedule::dates
			{
				// from https://www.gov.za/about-sa/2013-school-calendar (published on 20 January 2012, Government Gazette 34951 -
				// https://www.gov.za/documents/notices/national-education-policy-act-2013-school-calendar-public-schools-20-jan-2012)
				2013y / January / 1d, // New Year's Day
				2013y / March / 21d, // Human Rights Day
				2013y / March / 29d, // Good Friday
				2013y / April / 1d, // Family Day
				2013y / April / 27d, // Freedom Day
				2013y / May / 1d, // Workers' Day
				2013y / June / 16d, // Youth Day
				2013y / June / 17d, // Youth Day (Observed)
				2013y / August / 9d, // National Women's Day
				2013y / September / 24d, // Heritage Day
				2013y / December / 16d, // Day of Reconciliation
				2013y / December / 25d, // Christmas Day
				2013y / December / 26d, // Day of Goodwill
			};

			const auto _2014a = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/201409/35929gon9890.pdf (Government Gazette 35929, 3 December 2012), without the holiday announced later
				2014y / January / 1d, // New Year's Day
				2014y / March / 21d, // Human Rights Day
				2014y / April / 18d, // Good Friday
				2014y / April / 21d, // Family Day
				2014y / April / 27d, // Freedom Day
				2014y / April / 28d, // Freedom Day (Observed)
				2014y / May / 1d, // Workers' Day
				2014y / June / 16d, // Youth Day
				2014y / August / 9d, // National Women's Day
				2014y / September / 24d, // Heritage Day
				2014y / December / 16d, // Day of Reconciliation
				2014y / December / 25d, // Christmas Day
				2014y / December / 26d, // Day of Goodwill
			};

			const auto _2014b = schedule::dates
			{
				// as _2014a, with National and Provincial Elections
				2014y / January / 1d, // New Year's Day
				2014y / March / 21d, // Human Rights Day
				2014y / April / 18d, // Good Friday
				2014y / April / 21d, // Family Day
				2014y / April / 27d, // Freedom Day
				2014y / April / 28d, // Freedom Day (Observed)
				2014y / May / 1d, // Workers' Day
				2014y / May / 7d, // National and Provincial Elections
				2014y / June / 16d, // Youth Day
				2014y / August / 9d, // National Women's Day
				2014y / September / 24d, // Heritage Day
				2014y / December / 16d, // Day of Reconciliation
				2014y / December / 25d, // Christmas Day
				2014y / December / 26d, // Day of Goodwill
			};

			const auto _2015 = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/201409/36841gen941.pdf (Government Gazette 36841, 13 September 2013)
				2015y / January / 1d, // New Year's Day
				2015y / March / 21d, // Human Rights Day
				2015y / April / 3d, // Good Friday
				2015y / April / 6d, // Family Day
				2015y / April / 27d, // Freedom Day
				2015y / May / 1d, // Workers' Day
				2015y / June / 16d, // Youth Day
				2015y / August / 9d, // National Women's Day
				2015y / August / 10d, // National Women's Day (Observed)
				2015y / September / 24d, // Heritage Day
				2015y / December / 16d, // Day of Reconciliation
				2015y / December / 25d, // Christmas Day
				2015y / December / 26d, // Day of Goodwill
			};

			const auto _2016a = schedule::dates
			{
				// from https://www.education.gov.za/Portals/0/Documents/Publications/2016%20School%20Calendar.pdf (Government Gazette 38146, 4 November 2014), without the holidays announced later
				2016y / January / 1d, // New Year's Day
				2016y / March / 21d, // Human Rights Day
				2016y / March / 25d, // Good Friday
				2016y / March / 28d, // Family Day
				2016y / April / 27d, // Freedom Day
				2016y / May / 1d, // Workers' Day
				2016y / May / 2d, // Workers' Day (Observed)
				2016y / June / 16d, // Youth Day
				2016y / August / 9d, // National Women's Day
				2016y / September / 24d, // Heritage Day
				2016y / December / 16d, // Day of Reconciliation
				2016y / December / 25d, // Christmas Day
				2016y / December / 26d, // Day of Goodwill
			};

			const auto _2016b = schedule::dates
			{
				// as _2016a, with the Local Government Elections, but without the holiday announced later
				2016y / January / 1d, // New Year's Day
				2016y / March / 21d, // Human Rights Day
				2016y / March / 25d, // Good Friday
				2016y / March / 28d, // Family Day
				2016y / April / 27d, // Freedom Day
				2016y / May / 1d, // Workers' Day
				2016y / May / 2d, // Workers' Day (Observed)
				2016y / June / 16d, // Youth Day
				2016y / August / 3d, // Local Government Elections
				2016y / August / 9d, // National Women's Day
				2016y / September / 24d, // Heritage Day
				2016y / December / 16d, // Day of Reconciliation
				2016y / December / 25d, // Christmas Day
				2016y / December / 26d, // Day of Goodwill
			};

			const auto _2016c = schedule::dates
			{
				// as _2016b, with 27 December
				2016y / January / 1d, // New Year's Day
				2016y / March / 21d, // Human Rights Day
				2016y / March / 25d, // Good Friday
				2016y / March / 28d, // Family Day
				2016y / April / 27d, // Freedom Day
				2016y / May / 1d, // Workers' Day
				2016y / May / 2d, // Workers' Day (Observed)
				2016y / June / 16d, // Youth Day
				2016y / August / 3d, // Local Government Elections
				2016y / August / 9d, // National Women's Day
				2016y / September / 24d, // Heritage Day
				2016y / December / 16d, // Day of Reconciliation
				2016y / December / 25d, // Christmas Day
				2016y / December / 26d, // Day of Goodwill
				2016y / December / 27d, // Public holiday in lieu of Christmas Day
			};

			const auto _2017 = schedule::dates
			{
				// from https://www.education.gov.za/Portals/0/Documents/Publications/2017%20School%20Calendar.pdf (Government Gazette 39353, 30 October 2015)
				2017y / January / 1d, // New Year's Day
				2017y / January / 2d, // New Year's Day (Observed) // not in the list, but a public holiday by section 2(1) of the Act (also in https://www.resbank.co.za/en/home/publications/publication-detail-pages/media-releases/2016/7597)
				2017y / March / 21d, // Human Rights Day
				2017y / April / 14d, // Good Friday
				2017y / April / 17d, // Family Day
				2017y / April / 27d, // Freedom Day
				2017y / May / 1d, // Workers' Day
				2017y / June / 16d, // Youth Day
				2017y / August / 9d, // National Women's Day
				2017y / September / 24d, // Heritage Day
				2017y / September / 25d, // Heritage Day (Observed) // not in the list, but a public holiday by section 2(1) of the Act
				2017y / December / 16d, // Day of Reconciliation
				2017y / December / 25d, // Christmas Day
				2017y / December / 26d, // Day of Goodwill
			};

			const auto _2018 = schedule::dates
			{
				// from https://www.education.gov.za/Portals/0/Documents/Publications/2018%20School%20Calendar.pdf (Government Gazette 40457, 30 November 2016)
				2018y / January / 1d, // New Year's Day
				2018y / March / 21d, // Human Rights Day
				2018y / March / 30d, // Good Friday
				2018y / April / 2d, // Family Day
				2018y / April / 27d, // Freedom Day
				2018y / May / 1d, // Workers' Day
				2018y / June / 16d, // Youth Day
				2018y / August / 9d, // National Women's Day
				2018y / September / 24d, // Heritage Day
				2018y / December / 16d, // Day of Reconciliation
				2018y / December / 17d, // Day of Reconciliation (Observed)
				2018y / December / 25d, // Christmas Day
				2018y / December / 26d, // Day of Goodwill
			};

			const auto _2019a = schedule::dates
			{
				// from https://www.education.gov.za/Portals/0/Documents/Publications/2019%20School%20Calendar.pdf (Government Gazette 41219, 1 November 2017), without the holiday announced later
				2019y / January / 1d, // New Year's Day
				2019y / March / 21d, // Human Rights Day
				2019y / April / 19d, // Good Friday
				2019y / April / 22d, // Family Day
				2019y / April / 27d, // Freedom Day
				2019y / May / 1d, // Workers' Day
				2019y / June / 16d, // Youth Day
				2019y / June / 17d, // Youth Day (Observed)
				2019y / August / 9d, // National Women's Day
				2019y / September / 24d, // Heritage Day
				2019y / December / 16d, // Day of Reconciliation
				2019y / December / 25d, // Christmas Day
				2019y / December / 26d, // Day of Goodwill
			};

			const auto _2019b = schedule::dates
			{
				// as _2019a, with National and Provincial Elections
				2019y / January / 1d, // New Year's Day
				2019y / March / 21d, // Human Rights Day
				2019y / April / 19d, // Good Friday
				2019y / April / 22d, // Family Day
				2019y / April / 27d, // Freedom Day
				2019y / May / 1d, // Workers' Day
				2019y / May / 8d, // National and Provincial Elections
				2019y / June / 16d, // Youth Day
				2019y / June / 17d, // Youth Day (Observed)
				2019y / August / 9d, // National Women's Day
				2019y / September / 24d, // Heritage Day
				2019y / December / 16d, // Day of Reconciliation
				2019y / December / 25d, // Christmas Day
				2019y / December / 26d, // Day of Goodwill
			};

			const auto _2020 = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/201901/42155gon6.pdf (Government Gazette 42155, 11 January 2019)
				2020y / January / 1d, // New Year's Day
				2020y / March / 21d, // Human Rights Day
				2020y / April / 10d, // Good Friday
				2020y / April / 13d, // Family Day
				2020y / April / 27d, // Freedom Day
				2020y / May / 1d, // Workers' Day
				2020y / June / 16d, // Youth Day
				2020y / August / 9d, // National Women's Day
				2020y / August / 10d, // National Women's Day (Observed)
				2020y / September / 24d, // Heritage Day
				2020y / December / 16d, // Day of Reconciliation
				2020y / December / 25d, // Christmas Day
				2020y / December / 26d, // Day of Goodwill
			};

			const auto _2021a = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/201910/42809gon1394.pdf (Government Gazette 42809, 30 October 2019), without the holiday announced later
				2021y / January / 1d, // New Year's Day
				2021y / March / 21d, // Human Rights Day
				2021y / March / 22d, // Human Rights Day (Observed)
				2021y / April / 2d, // Good Friday
				2021y / April / 5d, // Family Day
				2021y / April / 27d, // Freedom Day
				2021y / May / 1d, // Workers' Day
				2021y / June / 16d, // Youth Day
				2021y / August / 9d, // National Women's Day
				2021y / September / 24d, // Heritage Day
				2021y / December / 16d, // Day of Reconciliation
				2021y / December / 25d, // Christmas Day
				2021y / December / 26d, // Day of Goodwill
				2021y / December / 27d, // Day of Goodwill (Observed) // not in the list, but a public holiday by section 2(1) of the Act
			};

			const auto _2021b = schedule::dates
			{
				// as _2021a, with Local Government Elections
				2021y / January / 1d, // New Year's Day
				2021y / March / 21d, // Human Rights Day
				2021y / March / 22d, // Human Rights Day (Observed)
				2021y / April / 2d, // Good Friday
				2021y / April / 5d, // Family Day
				2021y / April / 27d, // Freedom Day
				2021y / May / 1d, // Workers' Day
				2021y / June / 16d, // Youth Day
				2021y / August / 9d, // National Women's Day
				2021y / September / 24d, // Heritage Day
				2021y / November / 1d, // Local Government Elections
				2021y / December / 16d, // Day of Reconciliation
				2021y / December / 25d, // Christmas Day
				2021y / December / 26d, // Day of Goodwill
				2021y / December / 27d, // Day of Goodwill (Observed) // not in the list, but a public holiday by section 2(1) of the Act
			};

			const auto _2022a = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/202105/44632gon450.pdf (Government Gazette 44632, 28 May 2021), without the holiday announced later
				2022y / January / 1d, // New Year's Day
				2022y / March / 21d, // Human Rights Day
				2022y / April / 15d, // Good Friday
				2022y / April / 18d, // Family Day
				2022y / April / 27d, // Freedom Day
				2022y / May / 1d, // Workers' Day
				2022y / May / 2d, // Workers' Day (Observed)
				2022y / June / 16d, // Youth Day
				2022y / August / 9d, // National Women's Day
				2022y / September / 24d, // Heritage Day
				2022y / December / 16d, // Day of Reconciliation
				2022y / December / 25d, // Christmas Day
				2022y / December / 26d, // Day of Goodwill
			};

			const auto _2022b = schedule::dates
			{
				// as _2022a, with 27 December
				2022y / January / 1d, // New Year's Day
				2022y / March / 21d, // Human Rights Day
				2022y / April / 15d, // Good Friday
				2022y / April / 18d, // Family Day
				2022y / April / 27d, // Freedom Day
				2022y / May / 1d, // Workers' Day
				2022y / May / 2d, // Workers' Day (Observed)
				2022y / June / 16d, // Youth Day
				2022y / August / 9d, // National Women's Day
				2022y / September / 24d, // Heritage Day
				2022y / December / 16d, // Day of Reconciliation
				2022y / December / 25d, // Christmas Day
				2022y / December / 26d, // Day of Goodwill
				2022y / December / 27d, // Public holiday in lieu of Christmas Day
			};

			const auto _2023a = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/202203/46061gon1911.pdf (Government Gazette 46061, 18 March 2022), without the holiday announced later
				2023y / January / 1d, // New Year's Day
				2023y / January / 2d, // New Year's Day (Observed)
				2023y / March / 21d, // Human Rights Day
				2023y / April / 7d, // Good Friday
				2023y / April / 10d, // Family Day
				2023y / April / 27d, // Freedom Day
				2023y / May / 1d, // Workers' Day
				2023y / June / 16d, // Youth Day
				2023y / August / 9d, // National Women's Day
				2023y / September / 24d, // Heritage Day
				2023y / September / 25d, // Heritage Day (Observed)
				2023y / December / 16d, // Day of Reconciliation
				2023y / December / 25d, // Christmas Day
				2023y / December / 26d, // Day of Goodwill
			};

			const auto _2023b = schedule::dates
			{
				// as _2023a, with Special Public Holiday (Rugby World Cup Win)
				2023y / January / 1d, // New Year's Day
				2023y / January / 2d, // New Year's Day (Observed)
				2023y / March / 21d, // Human Rights Day
				2023y / April / 7d, // Good Friday
				2023y / April / 10d, // Family Day
				2023y / April / 27d, // Freedom Day
				2023y / May / 1d, // Workers' Day
				2023y / June / 16d, // Youth Day
				2023y / August / 9d, // National Women's Day
				2023y / September / 24d, // Heritage Day
				2023y / September / 25d, // Heritage Day (Observed)
				2023y / December / 15d, // Special Public Holiday (Rugby World Cup Win)
				2023y / December / 16d, // Day of Reconciliation
				2023y / December / 25d, // Christmas Day
				2023y / December / 26d, // Day of Goodwill
			};

			const auto _2024a = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/202208/47192gon2339.pdf (Government Gazette 47192, 4 August 2022), without the holiday announced later
				2024y / January / 1d, // New Year's Day
				2024y / March / 21d, // Human Rights Day
				2024y / March / 29d, // Good Friday
				2024y / April / 1d, // Family Day
				2024y / April / 27d, // Freedom Day
				2024y / May / 1d, // Workers' Day
				2024y / June / 16d, // Youth Day
				2024y / June / 17d, // Youth Day (Observed)
				2024y / August / 9d, // National Women's Day
				2024y / September / 24d, // Heritage Day
				2024y / December / 16d, // Day of Reconciliation
				2024y / December / 25d, // Christmas Day
				2024y / December / 26d, // Day of Goodwill
			};

			const auto _2024b = schedule::dates
			{
				// as _2024a, with National Elections
				2024y / January / 1d, // New Year's Day
				2024y / March / 21d, // Human Rights Day
				2024y / March / 29d, // Good Friday
				2024y / April / 1d, // Family Day
				2024y / April / 27d, // Freedom Day
				2024y / May / 1d, // Workers' Day
				2024y / May / 29d, // National Elections
				2024y / June / 16d, // Youth Day
				2024y / June / 17d, // Youth Day (Observed)
				2024y / August / 9d, // National Women's Day
				2024y / September / 24d, // Heritage Day
				2024y / December / 16d, // Day of Reconciliation
				2024y / December / 25d, // Christmas Day
				2024y / December / 26d, // Day of Goodwill
			};

			const auto _2025 = schedule::dates
			{
				// from https://www.gov.za/sites/default/files/gcis_document/202302/47972gon2991.pdf (Government Gazette 47972, 31 January 2023)
				2025y / January / 1d, // New Year's Day
				2025y / March / 21d, // Human Rights Day
				2025y / April / 18d, // Good Friday
				2025y / April / 21d, // Family Day
				2025y / April / 27d, // Freedom Day
				2025y / April / 28d, // Freedom Day (Observed)
				2025y / May / 1d, // Workers' Day
				2025y / June / 16d, // Youth Day
				2025y / August / 9d, // National Women's Day
				2025y / September / 24d, // Heritage Day
				2025y / December / 16d, // Day of Reconciliation
				2025y / December / 25d, // Christmas Day
				2025y / December / 26d, // Day of Goodwill
			};

			const auto _2026a = schedule::dates
			{
				// from https://www.gov.za/about-sa/public-holidays (retrieved on 27 December 2026), without the holiday announced later
				2026y / January / 1d, // New Year's Day
				2026y / March / 21d, // Human Rights Day
				2026y / April / 3d, // Good Friday
				2026y / April / 6d, // Family Day
				2026y / April / 27d, // Freedom Day
				2026y / May / 1d, // Workers' Day
				2026y / June / 16d, // Youth Day
				2026y / August / 9d, // National Women's Day
				2026y / August / 10d, // National Women's Day (Observed)
				2026y / September / 24d, // Heritage Day
				2026y / December / 16d, // Day of Reconciliation
				2026y / December / 25d, // Christmas Day
				2026y / December / 26d, // Day of Goodwill
			};

			const auto _2026b = schedule::dates
			{
				// from https://www.gov.za/about-sa/public-holidays (retrieved on 27 December 2026)
				2026y / January / 1d, // New Year's Day
				2026y / March / 21d, // Human Rights Day
				2026y / April / 3d, // Good Friday
				2026y / April / 6d, // Family Day
				2026y / April / 27d, // Freedom Day
				2026y / May / 1d, // Workers' Day
				2026y / June / 16d, // Youth Day
				2026y / August / 9d, // National Women's Day
				2026y / August / 10d, // National Women's Day (Observed)
				2026y / September / 24d, // Heritage Day
				2026y / November / 4d, // Local Government Elections // https://www.gov.za/documents/notices/public-holidays-act-declaration-fourth-day-november-2026-public-holiday
				2026y / December / 16d, // Day of Reconciliation
				2026y / December / 25d, // Christmas Day
				2026y / December / 26d, // Day of Goodwill
			};


			static auto _make_known_schedule_0() -> schedule // before the announcements
			{
				return make_known_schedule({
					_2012, _2013, _2014a,
				});
			}

			static auto _make_known_schedule_1() -> schedule // after National and Provincial Elections 2014
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016a,
				});
			}

			static auto _make_known_schedule_2() -> schedule // after Local Government Elections 2016
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016b,
				});
			}

			static auto _make_known_schedule_3() -> schedule // after 27 December 2016
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019a,
				});
			}

			static auto _make_known_schedule_4() -> schedule // after National and Provincial Elections 2019
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019b,
					_2020, _2021a,
				});
			}

			static auto _make_known_schedule_5() -> schedule // after Local Government Elections 2021
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019b,
					_2020, _2021b, _2022a,
				});
			}

			static auto _make_known_schedule_6() -> schedule // after 27 December 2022
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019b,
					_2020, _2021b, _2022b, _2023a,
				});
			}

			static auto _make_known_schedule_7() -> schedule // after Rugby World Cup Win
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019b,
					_2020, _2021b, _2022b, _2023b, _2024a,
				});
			}

			static auto _make_known_schedule_8() -> schedule // after National Elections 2024
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019b,
					_2020, _2021b, _2022b, _2023b, _2024b, _2025, _2026a,
				});
			}

			static auto _make_known_schedule_9() -> schedule // after Local Government Elections 2026
			{
				return make_known_schedule({
					_2012, _2013, _2014b, _2015, _2016c, _2017, _2018, _2019b,
					_2020, _2021b, _2022b, _2023b, _2024b, _2025, _2026b,
				});
			}

			// 0 - the rules before any of the announcements, used by all the versions so far (0 to 9), as all the announcements were one-offs
			// (a new rule would make a new generated schedule, with the number of its announcement)
			static auto _make_generated_schedule_0(const years_period& period) -> schedule
			{
				// a holiday on a Sunday remains a holiday and the Monday is added, so add_substitutes (not substitute)
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_HumanRightsDay,
					&GoodFriday,
					&EasterMonday, // Family Day
					&_FreedomDay,
					&_WorkersDay,
					&_YouthDay,
					&_NationalWomensDay,
					&_HeritageDay,
					&_DayOfReconciliation,
					&ChristmasDay
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					make_holiday_schedule(period, rules)
				};
				cal1.add_substitutes(SundayFollowing);

				// the Day of Goodwill is on its own, so that Christmas Day on a Sunday only adds the Monday (which is the Day of Goodwill anyway), not the Tuesday
				auto cal2 = calendar{
					SaturdaySundayWeekend,
					make_holiday_schedule(period, annual_holiday_storage{ &BoxingDay })
				};
				cal2.add_substitutes(SundayFollowing);

				return cal1.get_schedule() | cal2.get_schedule();
			}


			// from the Public Holidays Act, 1994 (Act 36 of 1994) - https://www.gov.za/documents/public-holidays-act
			// and the days declared by the President under its section 2A (added by Act 48 of 1995 - https://www.gov.za/documents/public-holidays-amendment-act),
			// see above for each of them
			// (the dates are also listed, for convenience, on https://www.gov.za/about-sa/public-holidays)
			auto make_Johannesburg_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0() +
					_make_generated_schedule_0(years_period{ 2015y, Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_1() +
					_make_generated_schedule_0(years_period{ 2017y, Epoch.get_until().year() })
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_2() +
					_make_generated_schedule_0(years_period{ 2017y, Epoch.get_until().year() })
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_3() +
					_make_generated_schedule_0(years_period{ 2020y, Epoch.get_until().year() })
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_4() +
					_make_generated_schedule_0(years_period{ 2022y, Epoch.get_until().year() })
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_5() +
					_make_generated_schedule_0(years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal6 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_6() +
					_make_generated_schedule_0(years_period{ 2024y, Epoch.get_until().year() })
				};

				auto cal7 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_7() +
					_make_generated_schedule_0(years_period{ 2025y, Epoch.get_until().year() })
				};

				auto cal8 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_8() +
					_make_generated_schedule_0(years_period{ 2027y, Epoch.get_until().year() })
				};

				auto cal9 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_9() +
					_make_generated_schedule_0(years_period{ 2027y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2014y / February / 21d, std::move(cal1) },
					{ 2016y / June / 24d, std::move(cal2) },
					{ 2016y / September / 19d, std::move(cal3) },
					{ 2019y / February / 26d, std::move(cal4) },
					{ 2021y / October / 11d, std::move(cal5) },
					{ 2022y / December / 8d, std::move(cal6) },
					{ 2023y / October / 30d, std::move(cal7) },
					{ 2024y / February / 23d, std::move(cal8) },
					{ 2026y / September / 8d, std::move(cal9) },
				};
			}

		}

	}

}
