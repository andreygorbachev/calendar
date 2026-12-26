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

		namespace Canada
		{

			// America/Canada (Federal below) follows federal law: the days that are a "holiday" in every federal enactment, as defined in
			// the Interpretation Act, subsection 35(1) (https://laws-lois.justice.gc.ca/eng/acts/I-21/section-35.html) - see Federal for the details
			// (the counterpart of America/USA, which follows 5 U.S.C. 6103 - in both countries federal holidays are not days the whole country must observe:
			// most employers follow provincial law, and federal law sets the holidays of federal enactments, federally regulated employers and the federal public service)
			//
			// America/Toronto (Toronto below) follows Ontario law: the "holiday" of the Legislation Act, 2006 (see Toronto)
			// America/Montreal (Montreal below) follows Quebec law: the "holiday" of the Interpretation Act (CQLR, c. I-16) (see Montreal)
			// (a province is named by its city, as Australia/Sydney is for New South Wales and America/New_York for the State of New York, consistent with tzdata;
			// Toronto and Montreal have no holidays of their own by law - see Toronto and Montreal)


			// Victoria Day - the Holidays Act, section 4 (https://laws-lois.justice.gc.ca/eng/acts/H-5/FullText.html): "The first Monday immediately preceding May 25",
			// so when May 25 is a Monday the holiday is May 18 (e.g. 2020 and 2026 - also the CORRA publication days and the Bank of Canada holiday schedule),
			// not May 25 (as GitHub Copilot's first version of the earlier _victoria_day_holiday class had it); so the last Monday on or before May 24
			constexpr auto _May24 = named_holiday{ May / 24d };
			constexpr auto _VictoriaDay = weekday_on_or_before_holiday{ &_May24, Monday };

			// from Wikipedia
			constexpr auto _CanadaDay = named_holiday{ July / 1d }; // celebrates the anniversary of Canadian Confederation which occurred on July 1, 1867
			constexpr auto _LabourDay = weekday_indexed_holiday{ September / Monday[1] }; // occurs on the first Monday in September
			constexpr auto _NDTR = named_holiday{ September / 30d }; // National Day for Truth and Reconciliation // day of memorial to recognize the atrocities and multi-generational effects of the Canadian Indian residential school system
			constexpr auto _ThanksgivingDay = weekday_indexed_holiday{ October / Monday[2] }; // held on the second Monday in October
			constexpr auto _RemembranceDay = named_holiday{ November / 11d }; // is observed on 11 November to recall the end of First World War hostilities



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

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - National Day for Truth and Reconciliation, a new rule from 2021 - the law was passed on June 3, 2021 (see make_Canada_calendar_versions)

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

				static auto _make_generated_schedule_0() -> schedule // before National Day for Truth and Reconciliation
				{
					return _make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() }, false);
				}

				static auto _make_generated_schedule_1() -> schedule // after National Day for Truth and Reconciliation
				{
					// there are no known dates, so the previous rules are used for the years before the new one
					return
						_make_generated_schedule(util::years_period{ Epoch.get_from().year(), 2020y }, false) +
						_make_generated_schedule(util::years_period{ 2021y, Epoch.get_until().year() }, true);
				}

			}



			namespace Toronto // Ontario (the province, named by its capital and largest city, a tzdata zone)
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
				// - not holidays in Ontario law: National Day for Truth and Reconciliation (a federal holiday only) and the Civic Holiday (the first Monday in August)
				// - Toronto adds no holidays of its own by law: the Civic Holiday (Simcoe Day) goes back to a City Council resolution of 1861 (the first Monday in August from 1875,
				//   named Simcoe Day in 1969), but no current by-law or resolution appointing it as a civic holiday was found; the Mayor's yearly proclamations of "Simcoe Day"
				//   on behalf of City Council (e.g. August 3, 2026, https://www.toronto.ca/city-government/awards-tributes/tributes/proclamations-congratulatory-scrolls-and-letters-of-greeting/proclamations/)
				//   are commemorative (with no proclamation in 2024), and the day is not a holiday of the holiday shopping by-law (Toronto Municipal Code, Chapter 510);
				//   the City's "Designated & Statutory Holidays" (https://www.toronto.ca/home/contact-us/statutory-holidays) are for the Toronto Public Service (an employer's list)
				//
				// to be added later (as separate calendars): the public holidays of the Employment Standards Act, 2000 (no Easter Monday, no Remembrance Day),
				// and the holidays of the Retail Business Holidays Act (shops)

				constexpr auto _FamilyDay = weekday_indexed_holiday{ February / Monday[3] };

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


			namespace Montreal // Quebec (the province, named by its largest city; America/Montreal is a link to America/Toronto in tzdata (backward), Quebec City is the capital, not a tzdata name)
			{

				// from the Interpretation Act (CQLR, c. I-16), section 61, paragraph 23 (https://www.legisquebec.gouv.qc.ca/en/document/cs/I-16, retrieved on December 20, 2026,
				// updated to October 15, 2026) - "holiday" (« jour de fête » and « jour férié ») in every Quebec Act (the provincial counterpart of the federal Interpretation Act, see Federal above):
				// (a) Sundays; (b) 1 January; (c) Good Friday; (d) Easter Monday; (e) 24 June, the National Holiday; (f) 1 July, the anniversary of Confederation, or 2 July when 1 July is a Sunday;
				// (g) the first Monday of September, Labour Day; (g.1) the second Monday of October; (h) 25 December;
				// (i) the day fixed by proclamation of the Governor General for the celebration of the birthday of the Sovereign (Victoria Day - see Federal above);
				// (j) any other day fixed by proclamation or order of the Government as a public holiday or as a day of thanksgiving
				// section 61 was last amended in 2004 (2004, c. 12, s. 24), so a single version covers the Epoch
				//
				// - no other holidays are moved: 24 June on a Sunday stays (the National Holiday Act, CQLR c. F-1.1, section 2, gives employees 25 June then,
				//   "for the purposes of sections 4 to 6" - an employment rule, not a holiday of this definition), 1 January and 25 December on a weekend stay
				// - not holidays in Quebec law: Boxing Day, Remembrance Day, National Day for Truth and Reconciliation (federal holidays only), the Civic Holiday
				// - Montreal adds no holidays of its own by law (the Interpretation Act has no municipal days)
				// - no day has been fixed by proclamation or order of the Government as a public holiday since 2012 that we know of (searched, not a full sweep of the Gazette officielle du Québec):
				//   September 19, 2022 was proclaimed a "Jour de deuil" (day of mourning) for Queen Elizabeth II, not a public holiday (the Premier: a day of commemoration, not a holiday)
				//
				// to be added later (as separate calendars): the statutory holidays of the Act respecting labour standards and the National Holiday Act (employees),
				// e.g. National Patriots' Day (the Monday preceding May 25, the same day as Victoria Day), 25 June when 24 June is a Sunday, and Good Friday or Easter Monday at the employer's option

				constexpr auto _NationalHoliday = named_holiday{ June / 24d }; // la fête nationale (St. John the Baptist Day)

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					// holidays which are not moved (Sunday is a holiday anyway, Saturday is not a holiday, but the holiday is not moved)
					const auto rules_not_moved = annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // the Sovereign's birthday
						&_NationalHoliday,
						&_LabourDay,
						&_ThanksgivingDay,
						&ChristmasDay
					};

					const auto s1 = make_holiday_schedule(period, rules_not_moved);

					// Canada Day moves from a Sunday to July 2, but not from a Saturday
					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &_CanadaDay })
					};
					cal2.substitute(SundayFollowing);

					return s1 | cal2.get_schedule();
				}

			}


			auto make_Canada_calendar_versions() -> _calendar_versions // should it be called National? (like in https://www.bankofcanada.ca/press/upcoming-events/bank-of-canada-holiday-schedule/)
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Federal::_make_generated_schedule_1()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / June / 3d, std::move(cal1) }, // the day the law was passed: Bill C-5 (National Day for Truth and Reconciliation) passed the Senate on June 3, 2021, the last of the two Houses (royal assent the same day, S.C. 2021, c. 11, in force on August 3, 2021)
				};
			}


			// Ontario law (see Toronto above), from 2012
			auto make_Toronto_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Toronto::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// Quebec law (see Montreal above), from 2012
			auto make_Montreal_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Montreal::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
