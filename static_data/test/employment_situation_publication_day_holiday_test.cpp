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

#include <employment_situation_publication_day_holiday.h>

#include <period.h>
#include <schedule.h>
#include <annual_holiday_interface.h>
#include <business_day_adjusters.h>
#include <static_data.h>

#include <gtest/gtest.h>

#include <chrono>

using namespace std::chrono;


namespace gregorian
{

	namespace static_data
	{

		TEST(_employment_situation_publication_day_holiday, make_holiday)
		{
			// from  https://www.bls.gov/schedule/news_release/empsit.htm

			const auto period = util::years_period{ 2026y, 2026y };

			const auto schedule = make_holiday_schedule(
				period,
				_EmploymentSituationRules
			);

			const auto jobs_report_schedule = adjust(
				schedule.get_dates(),
				Preceding,
				locate_calendar("America/USA", 2026y / FirstDayOfJanuary)
			);

			const auto expected = schedule::dates{
				2026y / January / 9d, // case when the January's release falls on 1st, 2nd or 3rd
				2026y / February / 6d,
				2026y / March / 6d,
				2026y / April / 3d,
				2026y / May / 8d,
				2026y / June / 5d,
				2026y / July / 2d,
				2026y / August / 7d,
				2026y / September / 4d,
				2026y / October / 2d,
				2026y / November / 6d,
				2026y / December / 4d
			}; // or should we test these separately? (at the moment we have to do adjust on all the dates, so maybe that adjustment should be done in the _make_holiday method, but then we have to pass the calendar to this class, which is not good)

			EXPECT_EQ(expected, jobs_report_schedule);
		}

	}

	namespace static_data
	{

		// Employment Situation release dates, as published by BLS:
		// actual release dates from https://www.bls.gov/bls/news-release/empsit.htm (archived news releases, from 1994),
		// corrected with https://www.bls.gov/bls/histreleasedates.pdf where the archive file name is not the release date (June 1997, December 1999);
		// where a release did not happen as scheduled we use the originally scheduled date (with the actual date in the comment),
		// as the rules only describe the schedule
		// (years before 2012 are commented out as they are not supported just yet)
		const auto _EmploymentSituationReleaseDates = schedule::dates{
			// 1994 (not supported yet: before Epoch; the January 1994 release, for December 1993, is not in the archive)
			//1994y / February / 4d,
			//1994y / March / 4d,
			//1994y / April / 1d,
			//1994y / May / 6d,
			//1994y / June / 3d,
			//1994y / July / 8d,
			//1994y / August / 5d,
			//1994y / September / 2d,
			//1994y / October / 7d,
			//1994y / November / 4d,
			//1994y / December / 2d,

			// 1995 (not supported yet: before Epoch)
			//1995y / January / 6d,
			//1995y / February / 3d,
			//1995y / March / 10d,
			//1995y / April / 7d,
			//1995y / May / 5d,
			//1995y / June / 2d,
			//1995y / July / 7d,
			//1995y / August / 4d,
			//1995y / September / 1d,
			//1995y / October / 6d,
			//1995y / November / 3d,
			//1995y / December / 8d,

			// 1996 (not supported yet: before Epoch)
			//1996y / January / 5d, // originally scheduled, actual: January 19, 1996 (government shutdown)
			//1996y / February / 2d,
			//1996y / March / 8d,
			//1996y / April / 5d,
			//1996y / May / 3d,
			//1996y / June / 7d,
			//1996y / July / 5d,
			//1996y / August / 2d,
			//1996y / September / 6d,
			//1996y / October / 4d,
			//1996y / November / 1d,
			//1996y / December / 6d,

			// 1997 (not supported yet: before Epoch)
			//1997y / January / 10d,
			//1997y / February / 7d,
			//1997y / March / 7d,
			//1997y / April / 4d,
			//1997y / May / 2d,
			//1997y / June / 6d,
			//1997y / July / 3d,
			//1997y / August / 1d,
			//1997y / September / 5d,
			//1997y / October / 3d,
			//1997y / November / 7d,
			//1997y / December / 5d,

			// 1998 (not supported yet: before Epoch)
			//1998y / January / 9d,
			//1998y / February / 6d,
			//1998y / March / 6d,
			//1998y / April / 3d,
			//1998y / May / 8d,
			//1998y / June / 5d,
			//1998y / July / 2d,
			//1998y / August / 7d,
			//1998y / September / 4d,
			//1998y / October / 2d,
			//1998y / November / 6d, // originally scheduled, actual: Thursday, November 5, 1998 (some estimates were published on the Internet prematurely)
			//1998y / December / 4d,

			// 1999 (not supported yet: before Epoch)
			//1999y / January / 8d,
			//1999y / February / 5d,
			//1999y / March / 5d,
			//1999y / April / 2d,
			//1999y / May / 7d,
			//1999y / June / 4d,
			//1999y / July / 2d,
			//1999y / August / 6d,
			//1999y / September / 3d,
			//1999y / October / 8d,
			//1999y / November / 5d,
			//1999y / December / 3d,

			// 2000 (not supported yet: before Epoch)
			//2000y / January / 7d,
			//2000y / February / 4d,
			//2000y / March / 3d,
			//2000y / April / 7d,
			//2000y / May / 5d,
			//2000y / June / 2d,
			//2000y / July / 7d,
			//2000y / August / 4d,
			//2000y / September / 1d,
			//2000y / October / 6d,
			//2000y / November / 3d,
			//2000y / December / 8d,

			// 2001 (not supported yet: before Epoch)
			//2001y / January / 5d,
			//2001y / February / 2d,
			//2001y / March / 9d,
			//2001y / April / 6d,
			//2001y / May / 4d,
			//2001y / June / 1d,
			//2001y / July / 6d,
			//2001y / August / 3d,
			//2001y / September / 7d,
			//2001y / October / 5d,
			//2001y / November / 2d,
			//2001y / December / 7d,

			// 2002 (not supported yet: before Epoch)
			//2002y / January / 4d,
			//2002y / February / 1d,
			//2002y / March / 8d,
			//2002y / April / 5d,
			//2002y / May / 3d,
			//2002y / June / 7d,
			//2002y / July / 5d,
			//2002y / August / 2d,
			//2002y / September / 6d,
			//2002y / October / 4d,
			//2002y / November / 1d,
			//2002y / December / 6d,

			// 2003 (not supported yet: before Epoch)
			//2003y / January / 10d,
			//2003y / February / 7d,
			//2003y / March / 7d,
			//2003y / April / 4d,
			//2003y / May / 2d,
			//2003y / June / 6d,
			//2003y / July / 3d,
			//2003y / August / 1d,
			//2003y / September / 5d,
			//2003y / October / 3d,
			//2003y / November / 7d,
			//2003y / December / 5d,

			// 2004 (not supported yet: before Epoch)
			//2004y / January / 9d,
			//2004y / February / 6d,
			//2004y / March / 5d,
			//2004y / April / 2d,
			//2004y / May / 7d,
			//2004y / June / 4d,
			//2004y / July / 2d,
			//2004y / August / 6d,
			//2004y / September / 3d,
			//2004y / October / 8d,
			//2004y / November / 5d,
			//2004y / December / 3d,

			// 2005 (not supported yet: before Epoch)
			//2005y / January / 7d,
			//2005y / February / 4d,
			//2005y / March / 4d,
			//2005y / April / 1d,
			//2005y / May / 6d,
			//2005y / June / 3d,
			//2005y / July / 8d,
			//2005y / August / 5d,
			//2005y / September / 2d,
			//2005y / October / 7d,
			//2005y / November / 4d,
			//2005y / December / 2d,

			// 2006 (not supported yet: before Epoch)
			//2006y / January / 6d,
			//2006y / February / 3d,
			//2006y / March / 10d,
			//2006y / April / 7d,
			//2006y / May / 5d,
			//2006y / June / 2d,
			//2006y / July / 7d,
			//2006y / August / 4d,
			//2006y / September / 1d,
			//2006y / October / 6d,
			//2006y / November / 3d,
			//2006y / December / 8d,

			// 2007 (not supported yet: before Epoch)
			//2007y / January / 5d,
			//2007y / February / 2d,
			//2007y / March / 9d,
			//2007y / April / 6d,
			//2007y / May / 4d,
			//2007y / June / 1d,
			//2007y / July / 6d,
			//2007y / August / 3d,
			//2007y / September / 7d,
			//2007y / October / 5d,
			//2007y / November / 2d,
			//2007y / December / 7d,

			// 2008 (not supported yet: before Epoch)
			//2008y / January / 4d,
			//2008y / February / 1d,
			//2008y / March / 7d,
			//2008y / April / 4d,
			//2008y / May / 2d,
			//2008y / June / 6d,
			//2008y / July / 3d,
			//2008y / August / 1d,
			//2008y / September / 5d,
			//2008y / October / 3d,
			//2008y / November / 7d,
			//2008y / December / 5d,

			// 2009 (not supported yet: before Epoch)
			//2009y / January / 9d,
			//2009y / February / 6d,
			//2009y / March / 6d,
			//2009y / April / 3d,
			//2009y / May / 8d,
			//2009y / June / 5d,
			//2009y / July / 2d,
			//2009y / August / 7d,
			//2009y / September / 4d,
			//2009y / October / 2d,
			//2009y / November / 6d,
			//2009y / December / 4d,

			// 2010 (not supported yet: before Epoch)
			//2010y / January / 8d,
			//2010y / February / 5d,
			//2010y / March / 5d,
			//2010y / April / 2d,
			//2010y / May / 7d,
			//2010y / June / 4d,
			//2010y / July / 2d,
			//2010y / August / 6d,
			//2010y / September / 3d,
			//2010y / October / 8d,
			//2010y / November / 5d,
			//2010y / December / 3d,

			// 2011 (not supported yet: before Epoch)
			//2011y / January / 7d,
			//2011y / February / 4d,
			//2011y / March / 4d,
			//2011y / April / 1d,
			//2011y / May / 6d,
			//2011y / June / 3d,
			//2011y / July / 8d,
			//2011y / August / 5d,
			//2011y / September / 2d,
			//2011y / October / 7d,
			//2011y / November / 4d,
			//2011y / December / 2d,

			// 2012
			2012y / January / 6d,
			2012y / February / 3d,
			2012y / March / 9d,
			2012y / April / 6d,
			2012y / May / 4d,
			2012y / June / 1d,
			2012y / July / 6d,
			2012y / August / 3d,
			2012y / September / 7d,
			2012y / October / 5d,
			2012y / November / 2d,
			2012y / December / 7d,

			// 2013
			2013y / January / 4d,
			2013y / February / 1d,
			2013y / March / 8d,
			2013y / April / 5d,
			2013y / May / 3d,
			2013y / June / 7d,
			2013y / July / 5d,
			2013y / August / 2d,
			2013y / September / 6d,
			2013y / October / 4d, // originally scheduled, actual: October 22, 2013 (government shutdown)
			2013y / November / 1d, // originally scheduled, actual: November 8, 2013 (government shutdown)
			2013y / December / 6d,

			// 2014
			2014y / January / 10d,
			2014y / February / 7d,
			2014y / March / 7d,
			2014y / April / 4d,
			2014y / May / 2d,
			2014y / June / 6d,
			2014y / July / 3d,
			2014y / August / 1d,
			2014y / September / 5d,
			2014y / October / 3d,
			2014y / November / 7d,
			2014y / December / 5d,

			// 2015
			2015y / January / 9d,
			2015y / February / 6d,
			2015y / March / 6d,
			2015y / April / 3d,
			2015y / May / 8d,
			2015y / June / 5d,
			2015y / July / 2d,
			2015y / August / 7d,
			2015y / September / 4d,
			2015y / October / 2d,
			2015y / November / 6d,
			2015y / December / 4d,

			// 2016
			2016y / January / 8d,
			2016y / February / 5d,
			2016y / March / 4d,
			2016y / April / 1d,
			2016y / May / 6d,
			2016y / June / 3d,
			2016y / July / 8d,
			2016y / August / 5d,
			2016y / September / 2d,
			2016y / October / 7d,
			2016y / November / 4d,
			2016y / December / 2d,

			// 2017
			2017y / January / 6d,
			2017y / February / 3d,
			2017y / March / 10d,
			2017y / April / 7d,
			2017y / May / 5d,
			2017y / June / 2d,
			2017y / July / 7d,
			2017y / August / 4d,
			2017y / September / 1d,
			2017y / October / 6d,
			2017y / November / 3d,
			2017y / December / 8d,

			// 2018
			2018y / January / 5d,
			2018y / February / 2d,
			2018y / March / 9d,
			2018y / April / 6d,
			2018y / May / 4d,
			2018y / June / 1d,
			2018y / July / 6d,
			2018y / August / 3d,
			2018y / September / 7d,
			2018y / October / 5d,
			2018y / November / 2d,
			2018y / December / 7d,

			// 2019
			2019y / January / 4d,
			2019y / February / 1d,
			2019y / March / 8d,
			2019y / April / 5d,
			2019y / May / 3d,
			2019y / June / 7d,
			2019y / July / 5d,
			2019y / August / 2d,
			2019y / September / 6d,
			2019y / October / 4d,
			2019y / November / 1d,
			2019y / December / 6d,

			// 2020
			2020y / January / 10d,
			2020y / February / 7d,
			2020y / March / 6d,
			2020y / April / 3d,
			2020y / May / 8d,
			2020y / June / 5d,
			2020y / July / 2d,
			2020y / August / 7d,
			2020y / September / 4d,
			2020y / October / 2d,
			2020y / November / 6d,
			2020y / December / 4d,

			// 2021
			2021y / January / 8d,
			2021y / February / 5d,
			2021y / March / 5d,
			2021y / April / 2d,
			2021y / May / 7d,
			2021y / June / 4d,
			2021y / July / 2d,
			2021y / August / 6d,
			2021y / September / 3d,
			2021y / October / 8d,
			2021y / November / 5d,
			2021y / December / 3d,

			// 2022
			2022y / January / 7d,
			2022y / February / 4d,
			2022y / March / 4d,
			2022y / April / 1d,
			2022y / May / 6d,
			2022y / June / 3d,
			2022y / July / 8d,
			2022y / August / 5d,
			2022y / September / 2d,
			2022y / October / 7d,
			2022y / November / 4d,
			2022y / December / 2d,

			// 2023
			2023y / January / 6d,
			2023y / February / 3d,
			2023y / March / 10d,
			2023y / April / 7d,
			2023y / May / 5d,
			2023y / June / 2d,
			2023y / July / 7d,
			2023y / August / 4d,
			2023y / September / 1d,
			2023y / October / 6d,
			2023y / November / 3d,
			2023y / December / 8d,

			// 2024
			2024y / January / 5d,
			2024y / February / 2d,
			2024y / March / 8d,
			2024y / April / 5d,
			2024y / May / 3d,
			2024y / June / 7d,
			2024y / July / 5d,
			2024y / August / 2d,
			2024y / September / 6d,
			2024y / October / 4d,
			2024y / November / 1d,
			2024y / December / 6d,

			// 2025
			2025y / January / 10d,
			2025y / February / 7d,
			2025y / March / 7d,
			2025y / April / 4d,
			2025y / May / 2d,
			2025y / June / 6d,
			2025y / July / 3d,
			2025y / August / 1d,
			2025y / September / 5d,
			2025y / October / 3d, // originally scheduled, actual: November 20, 2025 (government shutdown)
			2025y / November / 7d, // originally scheduled, actual: canceled (government shutdown)
			2025y / December / 5d, // originally scheduled, actual: December 16, 2025 (government shutdown)

			// 2026
			2026y / January / 9d,
			2026y / February / 6d, // originally scheduled, actual: February 11, 2026 (government shutdown)
			2026y / March / 6d,
			2026y / April / 3d,
			2026y / May / 8d,
			2026y / June / 5d,
			2026y / July / 2d,
			2026y / August / 7d,
			2026y / September / 4d,
			2026y / October / 2d,
			2026y / November / 6d,
			2026y / December / 4d,

			// 2027 (as scheduled)
			2027y / January / 8d,
			2027y / February / 5d,
			2027y / March / 5d,
			2027y / April / 2d,
			2027y / May / 7d,
			2027y / June / 4d,
			2027y / July / 2d,
			2027y / August / 6d,
			2027y / September / 3d,
			2027y / October / 8d,
			2027y / November / 5d,
			2027y / December / 3d,

		};


		TEST(_employment_situation_publication_day_holiday, make_holiday_schedule)
		{
			const auto& federal = locate_calendar("America/USA", 2026y / FirstDayOfJanuary);

			for (auto y = 2012y; y <= 2027y; ++y)
			{
				SCOPED_TRACE(static_cast<int>(y));

				const auto generated = adjust(
					make_holiday_schedule(util::years_period{ y, y }, _EmploymentSituationRules).get_dates(),
					Preceding,
					federal
				);

				auto expected = schedule::dates{};
				for (const auto& d : _EmploymentSituationReleaseDates)
					if (d.year() == y)
						expected.insert(d);

				EXPECT_EQ(expected, generated);
			}
		}

	}


	// we also need to test the case when the 12th falls on Sunday and there are 30 days or less in the month, so the release date will be the second Friday of the month, and the case when the third Friday after the December reference period falls on January 1–3, so the release date will be the second Friday of the month, and the case when the normal release day Friday happens to be a federal holiday, such as July 4th, so the release date will be the Thursday immediately preceding the holiday

}
