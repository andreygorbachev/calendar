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
#include <weekend.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		namespace Japan
		{

			const auto _NewYearsDay2 = named_holiday{ January / 2d };
			const auto _NewYearsDay3 = named_holiday{ January / 3d };
			const auto _ComingOfAgeDay = weekday_indexed_holiday{ January / Monday[2] };
			const auto _NationalFoundationDay = named_holiday{ February / 11d };
			const auto _EmperorNaruhitoBirthday = named_holiday{ February / 23d };
			const auto _ShowaDay = named_holiday{ April / 29d }; // established in 2007
			const auto _ConstitutionDay = named_holiday{ May / 3d };
			const auto _GreeneryDay = named_holiday{ May / 4d }; // In 2007, Greenery Day was moved to May 4, and April 29 took the name "Shōwa Day"
			const auto _ChildrensDay = named_holiday{ May / 5d };
			const auto _MarineDay = weekday_indexed_holiday{ July / Monday[3] }; // established in 1995 (first observed in 1996) 
			const auto _MountainDay = named_holiday{ August / 11d }; // established in 2014 (and first observed in 2016)
			const auto _RespectForTheAgedDay = weekday_indexed_holiday{ September / Monday[3] };
			const auto _SportsDay = weekday_indexed_holiday{ October / Monday[2] }; // formerly Health and Sports Day
			const auto _CultureDay = named_holiday{ November / 3d };
			const auto _LaborThanksgivingDay = named_holiday{ November / 23d };
			const auto _EmperorAkihitoBirthday = named_holiday{ December / 23d };



			// should we include day of the week into comments?

			const auto _2011 = schedule::dates
			{
				2011y / January / 1d, // New Year's Day
				2011y / January / 2d, // Bank Holidays
				2011y / January / 3d,
				2011y / January / 10d, // Coming-of-Age Day
				2011y / February / 11d, // National Foundation Day
				2011y / March / 21d, // Vernal Equinox Day
				2011y / April / 29d, // Showa Day
				2011y / May / 3d, // Constitution Day
				2011y / May / 4d, // Greenery Day
				2011y / May / 5d, // Children's Day
				2011y / July / 18d, // Marine Day
				2011y / September / 19d, // Respect-for-the-Aged Day
				2011y / September / 23d, // Autumnal Equinox Day
				2011y / October / 10d, // Health-Sports Day
				2011y / November / 3d, // Culture Day
				2011y / November / 23d, // Labor Thanksgiving Day
				2011y / December / 23d, // The Emperor's Birthday
				2011y / December / 31d, // Bank Holiday
			};

			const auto _2012 = schedule::dates
			{
				2012y / January / 1d, // New Year's Day
				2012y / January / 2d, // New Year's Day Observed
				2012y / January / 3d, // Bank Holiday
				2012y / January / 9d, // Coming-of-Age Day
				2012y / February / 11d, // National Foundation Day
				2012y / March / 20d, // Vernal Equinox Day
				2012y / April / 29d, // Showa Day
				2012y / April / 30d, // Showa Day Observed
				2012y / May / 3d, // Constitution Day
				2012y / May / 4d, // Greenery Day
				2012y / May / 5d, // Children's Day
				2012y / July / 16d, // Marine Day
				2012y / September / 17d, // Respect-for-the-Aged Day
				2012y / September / 22d, // Autumnal Equinox Day
				2012y / October / 8d, // Health-Sports Day
				2012y / November / 3d, // Culture Day
				2012y / November / 23d, // Labor Thanksgiving Day
				2012y / December / 23d, // The Emperor's Birthday
				2012y / December / 24d, // The Emperor's Birthday Observed
				2012y / December / 31d, // Bank Holiday
			};

			const auto _2013 = schedule::dates
			{
				2013y / January / 1d, // New Year's Day
				2013y / January / 2d, // Bank Holidays
				2013y / January / 3d,
				2013y / January / 14d, // Coming-of-Age Day
				2013y / February / 11d, // National Foundation Day
				2013y / March / 20d, // Vernal Equinox Day
				2013y / April / 29d, // Showa Day
				2013y / May / 3d, // Constitution Day
				2013y / May / 4d, // Greenery Day
				2013y / May / 5d, // Children's Day
				2013y / May / 6d, // Children's Day Observed
				2013y / July / 15d, // Marine Day
				2013y / September / 16d, // Respect-for-the-Aged Day
				2013y / September / 23d, // Autumnal Equinox Day
				2013y / October / 14d, // Health-Sports Day
				2013y / November / 3d, // Culture Day
				2013y / November / 4d, // Culture Day Observed
				2013y / November / 23d, // Labor Thanksgiving Day
				2013y / December / 23d, // The Emperor's Birthday
				2013y / December / 31d, // Bank Holiday
			};

			const auto _2014 = schedule::dates
			{
				2014y / January / 1d, // New Year's Day
				2014y / January / 2d, // Bank Holidays
				2014y / January / 3d,
				2014y / January / 13d, // Coming-of-Age Day
				2014y / February / 11d, // National Foundation Day
				2014y / March / 21d, // Vernal Equinox Day
				2014y / April / 29d, // Showa Day
				2014y / May / 3d, // Constitution Day
				2014y / May / 4d, // Greenery Day
				2014y / May / 5d, // Children's Day
				2014y / May / 6d, // Greenery Day Observed
				2014y / July / 21d, // Marine Day
				2014y / September / 15d, // Respect-for-the-Aged Day
				2014y / September / 23d, // Autumnal Equinox Day
				2014y / October / 13d, // Health-Sports Day
				2014y / November / 3d, // Culture Day
				2014y / November / 23d, // Labor Thanksgiving Day
				2014y / November / 24d, // Labor Thanksgiving Day Observed
				2014y / December / 23d, // The Emperor's Birthday
				2014y / December / 31d, // Bank Holiday
			};

			const auto _2015 = schedule::dates
			{
				2015y / January / 1d, // New Year's Day
				2015y / January / 2d, // Bank Holidays
				2015y / January / 3d,
				2015y / January / 12d, // Coming-of-Age Day
				2015y / February / 11d, // National Foundation Day
				2015y / March / 21d, // Vernal Equinox Day
				2015y / April / 29d, // Showa Day
				2015y / May / 3d, // Constitution Day
				2015y / May / 4d, // Greenery Day
				2015y / May / 5d, // Children's Day
				2015y / May / 6d, // Constitution Day Observed
				2015y / July / 20d, // Marine Day
				2015y / September / 21d, // Respect-for-the-Aged Day
				2015y / September / 22d, // National Holiday
				2015y / September / 23d, // Autumnal Equinox Day
				2015y / October / 12d, // Health-Sports Day
				2015y / November / 3d, // Culture Day
				2015y / November / 23d, // Labor Thanksgiving Day
				2015y / December / 23d, // The Emperor's Birthday
				2015y / December / 31d, // Bank Holiday
			};

			const auto _2016 = schedule::dates
			{
				2016y / January / 1d, // New Year's Day
				2016y / January / 2d, // Bank Holidays
				2016y / January / 3d,
				2016y / January / 11d, // Coming-of-Age Day
				2016y / February / 11d, // National Foundation Day
				2016y / March / 20d, // Vernal Equinox Day
				2016y / March / 21d, // Vernal Equinox Day Observed
				2016y / April / 29d, // Showa Day
				2016y / May / 3d, // Constitution Day
				2016y / May / 4d, // Greenery Day
				2016y / May / 5d, // Children's Day
				2016y / July / 18d, // Marine Day
				2016y / August / 11d, // Mountain Day
				2016y / September / 19d, // Respect-for-the-Aged Day
				2016y / September / 22d, // Autumnal Equinox Day
				2016y / October / 10d, // Health-Sports Day
				2016y / November / 3d, // Culture Day
				2016y / November / 23d, // Labor Thanksgiving Day
				2016y / December / 23d, // The Emperor's Birthday
				2016y / December / 31d, // Bank Holiday
			};

			const auto _2017 = schedule::dates
			{
				2017y / January / 1d, // New Year's Day
				2017y / January / 2d, // Bank Holidays
				2017y / January / 3d,
				2017y / January / 9d, // Coming-of-Age Day
				2017y / February / 11d, // National Foundation Day
				2017y / March / 20d, // Vernal Equinox Day
				2017y / April / 29d, // Showa Day
				2017y / May / 3d, // Constitution Day
				2017y / May / 4d, // Greenery Day
				2017y / May / 5d, // Children's Day
				2017y / July / 17d, // Marine Day
				2017y / August / 11d, // Mountain Day
				2017y / September / 18d, // Respect-for-the-Aged Day
				2017y / September / 23d, // Autumnal Equinox Day
				2017y / October / 9d, // Health-Sports Day
				2017y / November / 3d, // Culture Day
				2017y / November / 23d, // Labor Thanksgiving Day
				2017y / December / 23d, // The Emperor's Birthday
				2017y / December / 31d, // Bank Holiday
			};

			const auto _2018 = schedule::dates
			{
				2018y / January / 1d, // New Year's Day
				2018y / January / 2d, // Bank Holidays
				2018y / January / 3d,
				2018y / January / 8d, // Coming-of-Age Day
				2018y / February / 11d, // National Foundation Day
				2018y / February / 11d, // National Foundation Day Observed
				2018y / March / 21d, // Vernal Equinox Day
				2018y / April / 29d, // Showa Day
				2018y / April / 30d, // Showa Day Observed
				2018y / May / 3d, // Constitution Day
				2018y / May / 4d, // Greenery Day
				2018y / May / 5d, // Children's Day
				2018y / July / 16d, // Marine Day
				2018y / August / 11d, // Mountain Day
				2018y / September / 17d, // Respect-for-the-Aged Day
				2018y / September / 23d, // Autumnal Equinox Day
				2018y / September / 24d, // Autumnal Equinox Day
				2018y / November / 3d, // Culture Day
				2018y / November / 23d, // Labor Thanksgiving Day
				2018y / December / 23d, // The Emperor's Birthday
				2018y / December / 23d, // The Emperor's Birthday Observed
				2018y / December / 31d, // Bank Holiday
			};

			const auto _2019 = schedule::dates
			{
				2019y / January / 1d, // New Year's Day
				2019y / January / 2d, // Bank Holidays
				2019y / January / 3d,
				2019y / January / 14d, // Coming-of-Age Day
				2019y / February / 11d, // National Foundation Day
				2019y / March / 21d, // Vernal Equinox Day
				2019y / April / 29d, // Showa Day
				2019y / May / 3d, // Constitution Day
				2019y / May / 4d, // Greenery Day
				2019y / May / 5d, // Children's Day
				2019y / May / 6d, // Children's Day Observed
				2019y / July / 15d, // Marine Day
				2019y / August / 11d, // Mountain Day
				2019y / August / 12d, // Mountain Day Observed
				2019y / September / 16d, // Respect-for-the-Aged Day
				2019y / September / 23d, // Autumnal Equinox Day
				2019y / November / 3d, // Culture Day
				2019y / November / 4d, // Culture Day Observed
				2019y / November / 23d, // Labor Thanksgiving Day
				2019y / December / 31d, // Bank Holiday
			};

			const auto _2020 = schedule::dates
			{
				2020y / January / 1d,
				2020y / January / 2d,
				2020y / January / 3d,
				2020y / January / 13d,
				2020y / February / 11d,
				2020y / February / 23d,
				2020y / February / 24d,
				2020y / March / 20d,
				2020y / April / 29d,
				2020y / May / 3d,
				2020y / May / 4d,
				2020y / May / 5d,
				2020y / May / 6d,
				2020y / July / 23d,
				2020y / July / 24d,
				2020y / August / 10d,
				2020y / September / 21d,
				2020y / September / 22d,
				2020y / November / 3d,
				2020y / November / 23d,
				2020y / December / 31d,
			};

			const auto _2021 = schedule::dates
			{
				2021y / January / 1d,
				2021y / January / 2d,
				2021y / January / 3d,
				2021y / January / 11d,
				2021y / February / 11d,
				2021y / February / 23d,
				2021y / March / 20d,
				2021y / April / 29d,
				2021y / May / 3d,
				2021y / May / 4d,
				2021y / May / 5d,
				2021y / July / 19d,
				2021y / August / 11d,
				2021y / September / 20d,
				2021y / September / 23d,
				2021y / October / 11d,
				2021y / November / 3d,
				2021y / November / 23d,
				2021y / December / 31d,
			};

			const auto _2022 = schedule::dates
			{
				2022y / January / 1d,
				2022y / January / 2d,
				2022y / January / 3d,
				2022y / January / 10d,
				2022y / February / 11d,
				2022y / February / 23d,
				2022y / March / 21d,
				2022y / April / 29d,
				2022y / May / 3d,
				2022y / May / 4d,
				2022y / May / 5d,
				2022y / July / 18d,
				2022y / August / 11d,
				2022y / September / 19d,
				2022y / September / 23d,
				2022y / October / 10d,
				2022y / November / 3d,
				2022y / November / 23d,
				2022y / December / 31d,
			};

			const auto _2023 = schedule::dates
			{
				2023y / January / 1d,
				2023y / January / 2d,
				2023y / January / 3d,
				2023y / January / 9d,
				2023y / February / 11d,
				2023y / February / 23d,
				2023y / March / 21d,
				2023y / April / 29d,
				2023y / May / 3d,
				2023y / May / 4d,
				2023y / May / 5d,
				2023y / July / 17d,
				2023y / August / 11d,
				2023y / September / 18d,
				2023y / September / 23d,
				2023y / October / 9d,
				2023y / November / 3d,
				2023y / November / 23d,
				2023y / December / 31d,
			};

			const auto _2024 = schedule::dates
			{
				2024y / January / 1d,
				2024y / January / 2d,
				2024y / January / 3d,
				2024y / January / 8d,
				2024y / February / 11d,
				2024y / February / 12d,
				2024y / February / 23d,
				2024y / March / 20d,
				2024y / April / 29d,
				2024y / May / 3d,
				2024y / May / 4d,
				2024y / May / 5d,
				2024y / May / 6d,
				2024y / July / 15d,
				2024y / August / 11d,
				2024y / August / 12d,
				2024y / September / 16d,
				2024y / September / 22d,
				2024y / September / 23d,
				2024y / October / 14d,
				2024y / November / 3d,
				2024y / November / 4d,
				2024y / November / 23d,
				2024y / December / 31d,
			};

			const auto _2025 = schedule::dates
			{
				2025y / January / 1d,
				2025y / January / 2d,
				2025y / January / 3d,
				2025y / January / 13d,
				2025y / February / 11d,
				2025y / February / 23d,
				2025y / February / 24d,
				2025y / March / 20d,
				2025y / April / 29d,
				2025y / May / 3d,
				2025y / May / 4d,
				2025y / May / 5d,
				2025y / May / 6d,
				2025y / July / 21d,
				2025y / August / 11d,
				2025y / September / 15d,
				2025y / September / 23d,
				2025y / October / 13d,
				2025y / November / 3d,
				2025y / November / 23d,
				2025y / November / 24d,
				2025y / December / 31d,
			};

			const auto _2026 = schedule::dates
			{
				2026y / January / 1d,
				2026y / January / 2d,
				2026y / January / 3d,
				2026y / January / 11d,
				2026y / February / 11d,
				2026y / February / 23d,
				2026y / March / 20d,
				2026y / April / 29d,
				2026y / May / 3d,
				2026y / May / 4d,
				2026y / May / 5d,
				2026y / May / 6d,
				2026y / July / 20d,
				2026y / August / 11d,
				2026y / September / 21d,
				2026y / September / 22d,
				2026y / September / 23d,
				2026y / October / 12d,
				2026y / November / 3d,
				2026y / November / 23d,
				2026y / December / 31d,
			};

			const auto _2027 = schedule::dates
			{
				2027y / January / 1d,
				2027y / January / 2d,
				2027y / January / 3d,
				2027y / January / 11d,
				2027y / February / 11d,
				2027y / February / 23d,
				2027y / March / 21d,
				2027y / March / 22d,
				2027y / April / 29d,
				2027y / May / 3d,
				2027y / May / 4d,
				2027y / May / 5d,
				2027y / July / 19d,
				2027y / August / 11d,
				2027y / September / 20d,
				2027y / September / 23d,
				2027y / October / 11d,
				2027y / November / 3d,
				2027y / November / 23d,
				2027y / December / 31d,
			};


			static auto _make_known_schedule_0() -> schedule
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020,
					_2021, _2022, _2023, _2024, _2025, _2026, _2027,
				});
			}

			static auto _make_generated_schedule_0() -> schedule
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_NewYearsDay2,
					&_NewYearsDay3,
					&_ComingOfAgeDay,
					&_NationalFoundationDay,
					&MarchEquinox,
					&_ShowaDay,
					&_ConstitutionDay,
					&_GreeneryDay,
					&_ChildrensDay,
					&_MarineDay,
					&_MountainDay,
					&_RespectForTheAgedDay,
					&SeptemberEquinox,
					&_SportsDay,
					&_CultureDay,
					&_LaborThanksgivingDay,
					&_EmperorAkihitoBirthday,
					&NewYearsEve
				};

				// need to adjust (at least some holidays) Sunday->Monday

				return make_holiday_schedule(
					util::years_period{ 2028y, Epoch.get_until().year() },
					rules
				);
			}

			// not used yet: the rules with the Emperor Naruhito's birthday (23 February, from 2020), for when the generated part is fixed
			static auto _make_generated_schedule_unused() -> schedule
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_NewYearsDay2,
					&_NewYearsDay3,
					&_ComingOfAgeDay,
					&_NationalFoundationDay,
					&_EmperorNaruhitoBirthday,
					&MarchEquinox,
					&_ShowaDay,
					&_ConstitutionDay,
					&_GreeneryDay,
					&_ChildrensDay,
					&_MarineDay,
					&_MountainDay,
					&_RespectForTheAgedDay,
					&SeptemberEquinox,
					&_SportsDay,
					&_CultureDay,
					&_LaborThanksgivingDay,
					& NewYearsEve
				};

				// need to adjust (at least some holidays) Sunday->Monday

				return make_holiday_schedule(
					util::years_period{ 2028y, Epoch.get_until().year() },
					rules
				);
			}


			auto make_Tokyo_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0() +
					_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}