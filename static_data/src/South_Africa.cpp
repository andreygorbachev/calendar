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

			// ToDo: this calendar starts in 2022, it should go back at least to the beginning of Epoch (with the one-off holidays declared in these years)

			constexpr auto _HumanRightsDay = named_holiday{ March / 21d };
			constexpr auto _FreedomDay = named_holiday{ April / 27d };
			constexpr auto _WorkersDay = named_holiday{ May / 1d };
			constexpr auto _YouthDay = named_holiday{ June / 16d };
			constexpr auto _NationalWomensDay = named_holiday{ August / 9d };
			constexpr auto _HeritageDay = named_holiday{ September / 24d };
			constexpr auto _DayOfReconciliation = named_holiday{ December / 16d };

			// the announcements (numbered in their order, 0 is before any of them, see static_data.h),
			// all are one-off holidays declared by the President under section 2A of the Public Holidays Act:
			// 1 - 27 December 2022, in lieu of Christmas Day (_2022b) - announced on 8 December 2022 - https://www.gov.za/speeches/president-cyril-ramaphosa-declares-27-december-public-holiday-8-dec-2022-0000
			//     (Proclamation 108 of 2022, Government Gazette 47753 - https://www.gov.za/sites/default/files/gcis_document/202212/47753proc108.pdf)
			// 2 - Rugby World Cup Win (_2023b) - announced on 30 October 2023, in the President's address to the nation - https://www.sanews.gov.za/node/66156
			//     (Proclamation 143 of 2023, Government Gazette 49773, 28 November 2023 - https://www.gov.za/sites/default/files/gcis_document/202311/49773pr143.pdf)
			// 3 - National Elections (_2024b) - declared on 23 February 2024 - https://www.gov.za/news/media-statements/president-cyril-ramaphosa-proclaims-election-date-and-public-holiday-23-feb
			//     (Proclamation 157 of 2024, Government Gazette 50165, 23 February 2024; the date of the elections was announced on 20 February 2024, but not the public holiday)
			// 4 - Local Government Elections (_2026b) - declared on 8 September 2026 - https://www.gov.za/sites/default/files/gcis_document/202609/55352-rg12046pr346.pdf
			//     (Proclamation 346 of 2026, Government Gazette 55352, 8 September 2026; Presidency statement on 15 September)

			const auto _2022a = schedule::dates
			{
				// the holidays on a weekday are implied from ZARONIA history, which starts on 2022-04-28, the earlier holidays and the ones on a weekend are from the Act,
				// without the holiday announced later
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
				// the holidays on a weekday are implied from ZARONIA history, which starts on 2022-04-28, the earlier holidays and the ones on a weekend are from the Act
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
				// the holidays on a weekday are implied from ZARONIA history, the ones on a weekend are from the Act, without the holiday announced later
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
				// the holidays on a weekday are implied from ZARONIA history, the ones on a weekend are from the Act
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
				// the holidays on a weekday are implied from ZARONIA history, the ones on a weekend are from the Act, without the holiday announced later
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
				// the holidays on a weekday are implied from ZARONIA history, the ones on a weekend are from the Act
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
				// the holidays on a weekday are implied from ZARONIA history, the ones on a weekend are from the Act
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
					_2022a, _2023a, _2024a, _2025, _2026a,
				});
			}

			static auto _make_known_schedule_1() -> schedule // after 27 December 2022
			{
				return make_known_schedule({
					_2022b, _2023a, _2024a, _2025, _2026a,
				});
			}

			static auto _make_known_schedule_2() -> schedule // after Rugby World Cup Win
			{
				return make_known_schedule({
					_2022b, _2023b, _2024a, _2025, _2026a,
				});
			}

			static auto _make_known_schedule_3() -> schedule // after National Elections
			{
				return make_known_schedule({
					_2022b, _2023b, _2024b, _2025, _2026a,
				});
			}

			static auto _make_known_schedule_4() -> schedule // after Local Government Elections
			{
				return make_known_schedule({
					_2022b, _2023b, _2024b, _2025, _2026b,
				});
			}

			// 0 - the rules before any of the announcements, used by all the versions so far (0 to 4), as all the announcements were one-offs
			// (a new rule would make a new generated schedule, with the number of its announcement)
			static auto _make_generated_schedule_0() -> schedule
			{
				const auto period = util::years_period{ 2027y, Epoch.get_until().year() };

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
					_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_1() +
					_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_2() +
					_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_3() +
					_make_generated_schedule_0()
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_4() +
					_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2022y / December / 8d, std::move(cal1) },
					{ 2023y / October / 30d, std::move(cal2) },
					{ 2024y / February / 23d, std::move(cal3) },
					{ 2026y / September / 8d, std::move(cal4) },
				};
			}

		}

	}

}
