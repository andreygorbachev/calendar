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
#include "victoria_day_holiday.h"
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

		namespace Canada
		{

			// America/Canada (Federal below) follows federal law: the days that are a "holiday" in every federal enactment, as defined in
			// the Interpretation Act, subsection 35(1) (https://laws-lois.justice.gc.ca/eng/acts/I-21/section-35.html) - see Federal for the details
			// (the counterpart of America/USA, which follows 5 U.S.C. 6103 - in both countries federal holidays are not days the whole country must observe:
			// most employers follow provincial law, and federal law sets the holidays of federal enactments, federally regulated employers and the federal public service)
			//
			// NOTE: America/Ontario and America/Quebec are not yet compliant with what the schedule of a calendar of a place should contain (see static_data.h) - to be decided and fixed later:
			// they only have known dates (Ontario to 2027, Quebec to 2026), which look like the closing days of the Bank of Canada / financial markets rather than public holidays by law
			// - the federal-like dates: holidays falling on a weekend are moved to the following Monday (e.g. 3 July 2023 is included, Saturday 1 July 2023 - Canada Day - is not),
			//   except Remembrance Day (Saturday 11 November 2023 is included, with no Monday), while by law (Holidays Act, Interpretation Act) the holiday stays on its day
			//   (Canada Day only moves to 2 July when 1 July is a Sunday), and any day off in lieu is an employment matter; they also have Boxing Day, which is not a federal holiday
			// - Ontario: includes Remembrance Day and the Civic Holiday, which are not public holidays under Ontario law (Employment Standards Act, 2000)
			// - Quebec: Saint-Jean-Baptiste Day is kept on Saturday 24 June 2023 (by law it moves only from a Sunday, to 25 June)
			// to be rebuilt as Federal plus the provincial days of the Interpretation Act, paragraph 35(1)(a) (and a city's civic holiday, paragraph 35(1)(b))


			// from Wikipedia
			const auto _CanadaDay = named_holiday{ July / 1d }; // celebrates the anniversary of Canadian Confederation which occurred on July 1, 1867
			const auto _LabourDay = weekday_indexed_holiday{ September / Monday[1] }; // occurs on the first Monday in September
			const auto _NDTR = named_holiday{ September / 30d }; // National Day for Truth and Reconciliation // day of memorial to recognize the atrocities and multi-generational effects of the Canadian Indian residential school system
			const auto _ThanksgivingDay = weekday_indexed_holiday{ October / Monday[2] }; // held on the second Monday in October
			const auto _RemembranceDay = named_holiday{ November / 11d }; // is observed on 11 November to recall the end of First World War hostilities



			namespace Federal // should it be called National? (like in https://www.bankofcanada.ca/press/upcoming-events/bank-of-canada-holiday-schedule/)
			{

				// from the Interpretation Act, subsection 35(1) (https://laws-lois.justice.gc.ca/eng/acts/I-21/section-35.html, retrieved on December 20, 2026):
				// "holiday" means Sunday; New Year's Day; Good Friday; Easter Monday; Christmas Day; the birthday or the day fixed by proclamation for the celebration
				// of the birthday of the reigning Sovereign; Victoria Day; Canada Day; the first Monday in September, designated Labour Day;
				// National Day for Truth and Reconciliation, which is observed on September 30; Remembrance Day; any day appointed by proclamation
				// to be observed as a day of general prayer or mourning or day of public rejoicing or thanksgiving
				// (plus, in a province or a city, the provincial and civic days of paragraphs (a) and (b) - not included here)
				// the same wording since at least July 2, 2003 (the earliest point-in-time version on Justice Laws, which covers the Epoch from 2012),
				// apart from National Day for Truth and Reconciliation, added by S.C. 2021, c. 11, s. 3 (Bill C-5, royal assent on June 3, 2021, in force on August 3, 2021)
				//
				// - Victoria Day, Canada Day and Remembrance Day are defined in the Holidays Act (https://laws-lois.justice.gc.ca/eng/acts/H-5/FullText.html):
				//   Victoria Day is the Monday immediately preceding May 25; Canada Day is July 1, or July 2 when July 1 is a Sunday; Remembrance Day is November 11
				//   (S.C. 2018, c. 3 made Remembrance Day a "legal holiday" rather than "a holiday" from March 1, 2018 - no change to the dates)
				// - the Sovereign's birthday is celebrated on Victoria Day: proclamation of January 31, 1957 (Elizabeth II),
				//   and Proclamation Fixing Victoria Day as the Day for the Celebration in Canada of the Birthday of the Sovereign, SI/2023-15 (Charles III, May 9, 2023)
				// - Thanksgiving Day is a day of thanksgiving appointed by proclamation: the proclamation of January 31, 1957 fixed it permanently on the second Monday of October
				//   (Canadian Heritage, https://bac-lac.wayback.archive-it.org/web/20070220190228/http:/www.pch.gc.ca/progs/cpsc-ccsp/jfa-ha/action_e.cfm)
				// - Sunday is a weekend day anyway
				// - holidays are not moved from a weekend (apart from Canada Day by the Holidays Act): a day off in lieu is an employment matter
				// - Boxing Day is not a federal holiday by this definition (it is a general holiday under the Canada Labour Code - see below)
				// - no day has been appointed by proclamation since 2012 that we know of: the proclamation for the National Day of Mourning for Queen Elizabeth II
				//   (SI/2022-43) only requests "that the people of Canada set aside September 19, 2022" - the Prime Minister designated the day a holiday for the federal public service,
				//   noting that statutory holidays can only be granted through legislation, and an arbitrator found it was not a holiday
				//   (Construction Labour Relations Association of British Columbia v United Association of Plumbers and Pipefitters, Local 170, 2023 CanLII 3049 (BC LA)), so it is not included
				//
				// to be added later (as separate calendars): the general holidays of the Canada Labour Code (federally regulated employers, e.g. banks) -
				// as Federal, but with Boxing Day and without Easter Monday, and the holidays of the federal public service (collective agreements), the closest counterpart of America/USA

				static auto _make_generated_schedule(util::years_period period, bool with_NDTR) -> schedule
				{
					// holidays which are not moved (Sunday is a holiday anyway, Saturday is not a holiday, but the holiday is not moved)
					auto rules_not_moved = annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay
					};
					if (with_NDTR)
						rules_not_moved.push_back(&_NDTR);

					const auto s1 = make_holiday_schedule(period, rules_not_moved);

					// Canada Day moves from a Sunday to July 2 (Holidays Act, section 2), but not from a Saturday
					const auto rules_moved_from_Sunday = annual_holiday_storage{
						&_CanadaDay
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_moved_from_Sunday)
					};
					cal2.substitute(SundayFollowing);

					return s1 | cal2.get_schedule();
				}

			}



			namespace Ontario // should it be Toronto? (capital, ISDA business centre, tzdata zone)
			{

				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{
					// 2023 to 2026 from https://www.canada.ca/en/revenue-agency/services/tax/public-holidays.html and the Bank of Canada (these were the America/Canada dates before it followed federal law):
					// weekend holidays moved to the following Monday (apart from Remembrance Day 2023), with Easter Monday and Boxing Day;
					// 2027 by the same rules (from the same calendar's generated part)
					2023y / January / 2d, // New Year
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 22d, // Victoria Day
					2023y / July / 3d, // Canada Day
					2023y / August / 7d, // Civic Holiday
					2023y / September / 4d, // Labour Day
					2023y / October / 2d, // National Day for Truth and Reconciliation
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 11d, // Remembrance Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day

					2024y / January / 1d, // New Year
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					2024y / August / 5d, // Civic Holiday
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // National Day for Truth and Reconciliation
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day

					2025y / January / 1d, // New Year // Nationwide statutory holiday
					2025y / April / 18d, // Good Friday // Nationwide statutory holiday
					2025y / April / 21d, // Easter Monday // Federal statutory holiday, also observed in some provinces // this one is not 100% clear to me from https://en.wikipedia.org/wiki/Public_holidays_in_Canada
					2025y / May / 19d, // Victoria Day // Federal statutory holiday, also observed in some provinces
					2025y / July / 1d, // Canada Day // Nationwide statutory holiday
					2025y / August / 4d, // Civic Holiday
					2025y / September / 1d, // Labour Day // Nationwide statutory holiday
					2025y / September / 30d, // National Day for Truth and Reconciliation // Federal statutory holiday, also observed in some provinces
					2025y / October / 13d, // Thanksgiving Day // Federal statutory holiday, also observed in some provinces
					2025y / November / 11d, // Remembrance Day // Federal statutory holiday, also observed in some provinces
					2025y / December / 25d, // Christmas Day // Nationwide statutory holiday
					2025y / December / 26d, // Boxing Day // Federal statutory holiday, also observed in some provinces

					2026y / January / 1d, // New Year
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					2026y / August / 3d, // Civic Holiday
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // National Day for Truth and Reconciliation
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (observed) // https://www.bankofcanada.ca/2026/12/boxing-day-2/

					2027y / January / 1d, // New Year
					2027y / March / 26d, // Good Friday
					2027y / March / 29d, // Easter Monday
					2027y / May / 24d, // Victoria Day
					2027y / July / 1d, // Canada Day
					2027y / August / 2d, // Civic Holiday // https://www.bankofcanada.ca/2027/08/civic-holiday/
					2027y / September / 6d, // Labour Day
					2027y / September / 30d, // National Day for Truth and Reconciliation
					2027y / October / 11d, // Thanksgiving Day
					2027y / November / 11d, // Remembrance Day
					2027y / December / 27d, // Christmas Day (observed)
					2027y / December / 28d, // Boxing Day (observed)
					};

					return schedule{
//						days_period{ Epoch.get_from(), 2030y / LastDayOfDecember },
						days_period{ 2023y / FirstDayOfJanuary, 2027y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				// no generated part yet

			}


			namespace Quebec // should it be Montreal (ISDA business centre, tzdata link) or Quebec City (capital)?
			{

				static auto _make_known_schedule_part0() -> schedule
				{
					auto holidays = schedule::dates{
					// 2023 to 2026 from https://www.canada.ca/en/revenue-agency/services/tax/public-holidays.html and the Bank of Canada (these were the America/Canada dates before it followed federal law):
					// weekend holidays moved to the following Monday (apart from Remembrance Day 2023), with Easter Monday and Boxing Day
					2023y / January / 2d, // New Year
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / May / 22d, // Victoria Day
					2023y / June / 24d, // Saint-Jean-Baptiste Day // not clear if this should move from Saturday to Monday?
					2023y / July / 3d, // Canada Day
					2023y / September / 4d, // Labour Day
					2023y / October / 2d, // National Day for Truth and Reconciliation
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 11d, // Remembrance Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day

					2024y / January / 1d, // New Year
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / May / 20d, // Victoria Day
					2024y / June / 24d, // Saint-Jean-Baptiste Day
					2024y / July / 1d, // Canada Day
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // National Day for Truth and Reconciliation
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day

					2025y / January / 1d, // New Year // Nationwide statutory holiday
					2025y / April / 18d, // Good Friday // Nationwide statutory holiday
					2025y / April / 21d, // Easter Monday // Federal statutory holiday, also observed in some provinces // this one is not 100% clear to me from https://en.wikipedia.org/wiki/Public_holidays_in_Canada
					2025y / May / 19d, // Victoria Day // Federal statutory holiday, also observed in some provinces
					2025y / June / 24d, // Saint-Jean-Baptiste Day
					2025y / July / 1d, // Canada Day // Nationwide statutory holiday
					2025y / September / 1d, // Labour Day // Nationwide statutory holiday
					2025y / September / 30d, // National Day for Truth and Reconciliation // Federal statutory holiday, also observed in some provinces
					2025y / October / 13d, // Thanksgiving Day // Federal statutory holiday, also observed in some provinces
					2025y / November / 11d, // Remembrance Day // Federal statutory holiday, also observed in some provinces
					2025y / December / 25d, // Christmas Day // Nationwide statutory holiday
					2025y / December / 26d, // Boxing Day // Federal statutory holiday, also observed in some provinces

					2026y / January / 1d, // New Year
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / May / 18d, // Victoria Day
					2026y / June / 24d, // Saint-Jean-Baptiste Day
					2026y / July / 1d, // Canada Day
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // National Day for Truth and Reconciliation
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (observed) // https://www.bankofcanada.ca/2026/12/boxing-day-2/
					};

					return schedule{
//						days_period{ Epoch.get_from(), 2030y / LastDayOfDecember },
						days_period{ 2023y / FirstDayOfJanuary, 2026y / LastDayOfDecember },
						std::move(holidays)
					};
				}

				// no generated part yet

			}




			auto make_Federal_calendar_versions() -> _calendar_versions
			{
				const auto before_NDTR = util::years_period{ Epoch.get_from().year(), 2020y };
				const auto after_NDTR = util::years_period{ 2021y, Epoch.get_until().year() };
				const auto all_years = util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() };

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_generated_schedule(all_years, false)
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_generated_schedule(before_NDTR, false) +
					Federal::_make_generated_schedule(after_NDTR, true)
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 3d, std::move(cal1) }, // Bill C-5 (National Day for Truth and Reconciliation) received royal assent on June 3, 2021 (S.C. 2021, c. 11, in force on August 3, 2021)
				};
			}


			// see the NOTE above
			auto make_Ontario_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Ontario::_make_known_schedule_part0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// see the NOTE above
			auto make_Quebec_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Quebec::_make_known_schedule_part0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
