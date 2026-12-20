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
			// America/Ontario (Ontario below) follows Ontario law: the "holiday" of the Legislation Act, 2006 (see Ontario)
			//
			// NOTE: America/Quebec is not yet compliant with what the schedule of a calendar of a place should contain (see static_data.h) - to be decided and fixed later:
			// it only has known dates (to 2026), which look like the closing days of the Bank of Canada / financial markets rather than public holidays by law
			// - holidays falling on a weekend are moved to the following Monday (e.g. 3 July 2023 is included, Saturday 1 July 2023 - Canada Day - is not),
			//   except Remembrance Day (Saturday 11 November 2023 is included, with no Monday), while by law (Holidays Act, Interpretation Act) the holiday stays on its day
			//   (Canada Day only moves to 2 July when 1 July is a Sunday), and any day off in lieu is an employment matter; it also has Boxing Day, which is not a federal holiday
			// - Saint-Jean-Baptiste Day is kept on Saturday 24 June 2023 (by law it moves only from a Sunday, to 25 June)
			// to be rebuilt from Quebec law, as Ontario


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
				// apart from National Day for Truth and Reconciliation, added by S.C. 2021, c. 11, s. 3 (Bill C-5, passed by Parliament on June 3, 2021 - third reading in the Senate, after the House of Commons on May 28, 2021 - royal assent the same day, in force on August 3, 2021,
				// https://www.parl.ca/legisinfo/en/bill/43-2/C-5)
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
				// - no day has been appointed by proclamation to be observed as a day of general prayer or mourning or day of public rejoicing or thanksgiving since 2012:
				//   checked (December 20, 2026) against all the proclamations on Justice Laws (https://laws-lois.justice.gc.ca/eng/regulations/P.html) - the one-off days in the Epoch are
				//   SI/2014-27 (declaring May 9, 2014 a "National Day of Honour", Afghanistan), SI/2021-8 (declaring March 11, 2021 a "National Day of Observance", COVID-19),
				//   SI/2021-18 (requesting that the people of Canada set aside April 17, 2021 to honour the memory of Prince Philip) and
				//   SI/2022-43 (requesting that the people of Canada set aside September 19, 2022 to honour the memory of Queen Elizabeth II) - none of them a day of that kind;
				//   for September 19, 2022 the Prime Minister designated the day a holiday for the federal public service, noting that statutory holidays can only be granted through legislation,
				//   and an arbitrator found it was not a holiday (Construction Labour Relations Association of British Columbia v United Association of Plumbers and Pipefitters, Local 170,
				//   2023 CanLII 3049 (BC LA)); the other proclamations of days are yearly observances (e.g. National Indigenous Peoples Day), not holidays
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



			namespace Ontario // the province (named by its capital as Australia/Sydney is, consistent with tzdata, would be America/Toronto, which is left for the city - see makers.cpp)
			{

				// from the Legislation Act, 2006, section 88 (https://www.ontario.ca/laws/statute/06l21, retrieved on December 20, 2026) - the "holiday" of every Ontario Act and regulation
				// (the provincial counterpart of the Interpretation Act, see Federal above):
				// Sunday; New Year's Day; Family Day; Good Friday; Easter Monday; Victoria Day; Canada Day; Labour Day; Thanksgiving Day; Remembrance Day; Christmas Day; Boxing Day;
				// any day fixed as a holiday by proclamation of the Governor General or Lieutenant Governor;
				// when New Year's Day falls on a Sunday, the following Monday is also a holiday; when July 1 is a Sunday, Canada Day falls on July 2 (as in the Holidays Act);
				// when Christmas Day falls on a Saturday, the following Monday is also a holiday, and when it falls on a Sunday, the following Tuesday is also a holiday
				// the same in every version on e-Laws from December 15, 2009 (Family Day added by S.O. 2009, c. 33, Sched. 2, s. 43 (32)), so a single version covers the Epoch
				//
				// - Family Day is the third Monday in February: prescribed as a public holiday by O. Reg. 547/07 under the Employment Standards Act, 2000 (October 12, 2007),
				//   declared a holiday by the proclamation of October 12, 2007 (Ontario Gazette, October 27, 2007), and in the Employment Standards Act, 2000, subsection 1 (1),
				//   the definition of "public holiday", from January 1, 2018 (S.O. 2017, c. 22, Sched. 1, s. 1 (6)); the proclamation was amended on April 30, 2026
				//   (Order in Council 653/2026, Ontario Gazette, October 3, 2026) to declare it a holiday under the Legislation Act, 2006 only (no longer naming the Retail Business Holidays Act)
				// - Victoria Day, Canada Day and Remembrance Day as in the Holidays Act, and Thanksgiving Day as proclaimed in 1957 (see Federal above)
				// - no other holidays are moved: e.g. Boxing Day on a Saturday has no following Monday, Remembrance Day on a Saturday has no Monday
				// - no day has been fixed as a holiday by proclamation since 2012: checked (December 20, 2026) against all the Ontario Gazette issues of 2012 to 2016
				//   (https://www.ontario.ca/search/ontario-gazette) and the Orders in Council from July 1, 2016 (https://www.ontario.ca/search/orders-in-council,
				//   searched for "holiday" and "mourning") - September 19, 2022 was proclaimed "a Day of Mourning throughout the province of Ontario"
				//   (Order in Council 1221/2022, https://www.ontario.ca/orders-in-council/oc-12212022), "in lieu of a provincial holiday" (the Premier's statement), so it is not included;
				//   the Workers Day of Mourning Act, 2016 (April 28) is a day of mourning, not a holiday
				// - not holidays in Ontario law: National Day for Truth and Reconciliation (a federal holiday only) and the Civic Holiday (the first Monday in August, a civic holiday of a city -
				//   to be added for Toronto)
				//
				// to be added later (as separate calendars): the public holidays of the Employment Standards Act, 2000 (no Easter Monday, no Remembrance Day),
				// and the holidays of the Retail Business Holidays Act (shops)

				const auto _FamilyDay = weekday_indexed_holiday{ February / Monday[3] };

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					// holidays which are not moved (Sunday is a holiday anyway, Saturday is not a holiday, but the holiday is not moved)
					const auto rules_not_moved = annual_holiday_storage{
						&NewYearsDay,
						&_FamilyDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay,
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
						&BoxingDay
					};

					const auto s1 = make_holiday_schedule(period, rules_not_moved);

					// New Year's Day on a Sunday: the following Monday is also a holiday (New Year's Day itself is kept in s1)
					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &NewYearsDay })
					};
					cal2.substitute(SundayFollowing);

					// Canada Day moves from a Sunday to July 2, but not from a Saturday
					auto cal3 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &_CanadaDay })
					};
					cal3.substitute(SundayFollowing);

					// Christmas Day on a Saturday or a Sunday: the following business day, with Boxing Day as a holiday, is also a holiday
					// (the Monday after a Saturday, the Tuesday after a Sunday, as Boxing Day is the Monday), Christmas Day itself is kept in s1;
					// Boxing Day is not moved, so it is not substituted
					const auto cal4 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &ChristmasDay, &BoxingDay })
					};
					auto christmas_additional = schedule::dates{};
					for (auto y = period.get_from(); y <= period.get_until(); ++y)
					{
						const auto christmas = ChristmasDay.make_holiday(y);
						if (cal4.get_weekend().is_weekend(christmas))
							christmas_additional.insert(Following.adjust(christmas, cal4));
					}
					const auto s4 = schedule{ s1.get_period(), std::move(christmas_additional) };

					return s1 | cal2.get_schedule() | cal3.get_schedule() | s4;
				}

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
					{ 2021y / June / 3d, std::move(cal1) }, // the day the law was passed: Bill C-5 (National Day for Truth and Reconciliation) passed the Senate on June 3, 2021, the last of the two Houses (royal assent the same day, S.C. 2021, c. 11, in force on August 3, 2021)
				};
			}


			// Ontario law (see Ontario above), from 2012
			auto make_Ontario_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Ontario::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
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
