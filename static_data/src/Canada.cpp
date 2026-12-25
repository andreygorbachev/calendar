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
			const auto _May24 = named_holiday{ May / 24d };
			const auto _VictoriaDay = weekday_on_or_before_holiday{ &_May24, Monday };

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

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - National Day for Truth and Reconciliation, a new rule from 2021 - the law was passed on June 3, 2021 (see make_Federal_calendar_versions)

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

				const auto _NationalHoliday = named_holiday{ June / 24d }; // la fête nationale (St. John the Baptist Day)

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



			// America/IIAC (IIAC below): the domestic bond and money market closures recommended each year by the Debt Markets Committee of the
			// Investment Industry Association of Canada (IIAC), the "Schedule of Recommended Closings of the Domestic Bond and Money Markets"
			// (the Canadian counterpart of the SIFMA recommendations, see America/SIFMA); from 2026 it is published by the Canadian Forum for Financial Markets (CFFiM),
			// which took over the IIAC website (https://iiac.ca/market-closure-schedule/ now shows the CFFiM page, https://cffim-fcmfi.ca/market-closure-schedule/)
			// these are the Toronto banking days: CORRA is published each day that "Schedule I banks under the Bank Act (Canada) are open for business in Toronto"
			// (https://www.bankofcanada.ca/rates/interest-rates/corra/), and the Bank of Canada notices of its holiday schedule refer to the IIAC recommendations
			// (and to Payments Canada); the weekdays without CORRA since June 12, 2020 (when the Bank of Canada took over CORRA) are exactly the days below
			// unlike the Ontario law (America/Toronto) there is no Easter Monday, there is a Civic Holiday (the first Monday in August) and
			// the National Day for Truth and Reconciliation (from 2021), and a holiday on a weekend moves to the following business day
			// (so Christmas Day and Boxing Day on a weekend move to the Monday and the Tuesday)
			// FpML business center CATO (Toronto)? - a financial calendar, so this might move to fin-calendar
			// early closes (1:00 pm ET, from 2025 1:30 pm ET) are not holidays and are not kept here

			namespace IIAC
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - National Day for Truth and Reconciliation, a new rule from 2021 (_2021b and the later years) - announced on 25 June 2021 (see make_IIAC_calendar_versions for the source)

				// Holiday Schedule 2012 member advisory (http://www.iiac.ca/welcome-to-iiac/resources/holiday-schedule/ as captured by the Wayback Machine on
				// August 31, 2012, https://web.archive.org/web/20120831113118/http://www.iiac.ca/welcome-to-iiac/resources/holiday-schedule/;
				// the page captured on December 22, 2011 already links to the 2012 advisory)
				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year's Day (in lieu of January 1st)
					2012y / February / 20d, // Family Day
					2012y / April / 6d, // Good Friday
					2012y / May / 21d, // Victoria Day
					2012y / July / 2d, // Canada Day (in lieu of July 1st)
					2012y / August / 6d, // Civic Holiday
					2012y / September / 3d, // Labour Day
					2012y / October / 8d, // Thanksgiving Day
					2012y / November / 12d, // Remembrance Day (in lieu of November 11th)
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20130508103014/http://www.iiac.ca/welcome-to-iiac/resources/holiday-schedule/
				// (also https://web.archive.org/web/20131221052045/http://iiac.ca/market-closure-schedule/)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / February / 18d, // Family Day
					2013y / March / 29d, // Good Friday
					2013y / May / 20d, // Victoria Day
					2013y / July / 1d, // Canada Day
					2013y / August / 5d, // Civic Holiday
					2013y / September / 2d, // Labour Day
					2013y / October / 14d, // Thanksgiving Day
					2013y / November / 11d, // Remembrance Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20141029175840/http://iiac.ca/market-closure-schedule/
				// (member advisory http://iiac.ca/wp-content/uploads/Holiday-Schedule-for-2014.pdf)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / February / 17d, // Family Day
					2014y / April / 18d, // Good Friday
					2014y / May / 19d, // Victoria Day
					2014y / July / 1d, // Canada Day
					2014y / August / 4d, // Civic Holiday
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving Day
					2014y / November / 11d, // Remembrance Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20150615034156/http://iiac.ca/market-closure-schedule/
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 16d, // Family Day
					2015y / April / 3d, // Good Friday
					2015y / May / 18d, // Victoria Day
					2015y / July / 1d, // Canada Day
					2015y / August / 3d, // Civic Holiday
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving Day
					2015y / November / 11d, // Remembrance Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (in lieu of Saturday, December 26)
				};

				// https://web.archive.org/web/20161020075040/http://iiac.ca/market-closure-schedule/
				// (member advisory http://iiac.ca/wp-content/uploads/IIAC-Debt-Market-Holiday-Schedule-for-2016.pdf)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 15d, // Family Day
					2016y / March / 25d, // Good Friday
					2016y / May / 23d, // Victoria Day
					2016y / July / 1d, // Canada Day
					2016y / August / 1d, // Civic Holiday
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving Day
					2016y / November / 11d, // Remembrance Day
					2016y / December / 26d, // Christmas Day (in lieu of Sunday, December 25)
					2016y / December / 27d, // Boxing Day (in lieu of Monday, December 26)
				};

				// https://web.archive.org/web/20170617163909/http://iiac.ca/market-closure-schedule/
				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day (in lieu of Sunday, January 1)
					2017y / February / 20d, // Family Day
					2017y / April / 14d, // Good Friday
					2017y / May / 22d, // Victoria Day
					2017y / July / 3d, // Canada Day (in lieu of Saturday, July 1)
					2017y / August / 7d, // Civic Holiday
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving Day
					2017y / November / 13d, // Remembrance Day (in lieu of Saturday, November 11)
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20180905060025/https://iiac.ca/market-closure-schedule/
				// (member advisory https://iiac.ca/wp-content/uploads/IIAC-Debt-Markets-Holiday-Schedule-for-2018.pdf)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 19d, // Family Day
					2018y / March / 30d, // Good Friday
					2018y / May / 21d, // Victoria Day
					2018y / July / 2d, // Canada Day (in lieu of Sunday, July 1)
					2018y / August / 6d, // Civic Holiday
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving Day
					2018y / November / 12d, // Remembrance Day (in lieu of Sunday, November 11)
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20190823010627/https://iiac.ca/market-closure-schedule/
				// (member advisory https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2019-Final.pdf)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Family Day
					2019y / April / 19d, // Good Friday
					2019y / May / 20d, // Victoria Day
					2019y / July / 1d, // Canada Day
					2019y / August / 5d, // Civic Holiday
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving Day
					2019y / November / 11d, // Remembrance Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20201024180011/https://iiac.ca/market-closure-schedule/
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Family Day
					2020y / April / 10d, // Good Friday
					2020y / May / 18d, // Victoria Day
					2020y / July / 1d, // Canada Day
					2020y / August / 3d, // Civic Holiday
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving Day
					2020y / November / 11d, // Remembrance Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (in lieu of the 26th of December)
				};

				// the 2021 schedule before the National Day for Truth and Reconciliation was added
				// (member advisory https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2021-docx.pdf)
				const auto _2021a = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Family Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					2021y / August / 2d, // Civic Holiday
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day
					2021y / December / 27d, // Christmas Day (in lieu of Saturday, December 25)
					2021y / December / 28d, // Boxing Day (in lieu of Sunday, December 26)
				};

				// the revised 2021 schedule (https://web.archive.org/web/20211027103332/https://iiac.ca/market-closure-schedule/)
				const auto _2021b = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Family Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					2021y / August / 2d, // Civic Holiday
					2021y / September / 6d, // Labour Day
					2021y / September / 30d, // National Day for Truth and Reconciliation
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day
					2021y / December / 27d, // Christmas Day (in lieu of Saturday, December 25)
					2021y / December / 28d, // Boxing Day (in lieu of Sunday, December 26)
				};

				// https://web.archive.org/web/20220927051818/https://iiac.ca/market-closure-schedule/
				// (member advisory https://iiac.ca/wp-content/uploads/IIAC-Debt-Holiday-Schedule-for-2022.pdf)
				const auto _2022 = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (in lieu of Saturday, January 1)
					2022y / February / 21d, // Family Day
					2022y / April / 15d, // Good Friday
					2022y / May / 23d, // Victoria Day
					2022y / July / 1d, // Canada Day
					2022y / August / 1d, // Civic Holiday
					2022y / September / 5d, // Labour Day
					2022y / September / 30d, // National Day for Truth and Reconciliation
					2022y / October / 10d, // Thanksgiving Day
					2022y / November / 11d, // Remembrance Day
					2022y / December / 26d, // Christmas Day (in lieu of Sunday, December 25)
					2022y / December / 27d, // Boxing Day (in lieu of Monday, December 26)
				};

				// member advisory https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2023.pdf
				// (https://web.archive.org/web/20221109173423/https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2023.pdf)
				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day (in lieu of January 1st)
					2023y / February / 20d, // Family Day
					2023y / April / 7d, // Good Friday
					2023y / May / 22d, // Victoria Day
					2023y / July / 3d, // Canada Day (Saturday, July 1)
					2023y / August / 7d, // Civic Holiday
					2023y / September / 4d, // Labour Day
					2023y / October / 2d, // National Day for Truth and Reconciliation (Saturday, September 30)
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 13d, // Remembrance Day (Saturday, November 11)
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// member advisory https://api.tmxwebstore.com/commerce/product/docs/view/649/debt-holiday-schedule-for-2024.pdf
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Family Day
					2024y / March / 29d, // Good Friday
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					2024y / August / 5d, // Civic Holiday
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // National Day for Truth and Reconciliation
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// https://iiac.ca/wp-content/uploads/2024/11/Debt-Holiday-Schedule-for-2025.pdf
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Family Day
					2025y / April / 18d, // Good Friday
					2025y / May / 19d, // Victoria Day
					2025y / July / 1d, // Canada Day
					2025y / August / 4d, // Civic Holiday
					2025y / September / 1d, // Labour Day
					2025y / September / 30d, // National Day for Truth and Reconciliation
					2025y / October / 13d, // Thanksgiving Day
					2025y / November / 11d, // Remembrance Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// published by CFFiM: https://cffim-fcmfi.ca/wp-content/uploads/2025/11/2026-Schedule-of-Recommended-Domestic-Bond-and-Money-Market-Closures.pdf
				// (also https://api.tmxwebstore.com/commerce/product/docs/view/738/debt-holiday-schedule-for-2026.pdf, retrieved on December 20, 2026)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Family Day
					2026y / April / 3d, // Good Friday
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					2026y / August / 3d, // Civic Holiday
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // National Day for Truth and Reconciliation
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (Saturday, December 26)
				};

				// no 2027 schedule has been published yet (checked on December 20, 2026)


				static auto _make_known_schedule_0() -> schedule // before National Day for Truth and Reconciliation
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021a,
					}); // 2022 to 2026 are not here, as their lists are by the new rule
				}

				static auto _make_known_schedule_1() -> schedule // after National Day for Truth and Reconciliation
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021b, _2022, _2023, _2024, _2025, _2026,
					});
				}

				// the same rule gives every published year from 2012 to 2026
				static auto _make_generated_schedule(util::years_period period, bool with_NDTR) -> schedule
				{
					const auto FamilyDay = weekday_indexed_holiday{ February / Monday[3] }; // as in Ontario
					const auto CivicHoliday = weekday_indexed_holiday{ August / Monday[1] }; // not a holiday by law in Ontario

					auto rules = annual_holiday_storage{
						&NewYearsDay,
						&FamilyDay,
						&GoodFriday,
						&_VictoriaDay,
						&_CanadaDay,
						&CivicHoliday,
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
						&BoxingDay
					}; // no Easter Monday
					if (with_NDTR)
						rules.push_back(&_NDTR);

					const auto s = make_holiday_schedule(period, rules);

					// a holiday on a weekend moves to the following business day
					// (e.g. Remembrance Day on Monday, November 13, 2017, Christmas Day and Boxing Day on December 27 and 28, 2021)
					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Following);

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_0() -> schedule // before National Day for Truth and Reconciliation
				{
					return _make_generated_schedule(util::years_period{ 2022y, Epoch.get_until().year() }, false);
				}

				static auto _make_generated_schedule_1() -> schedule // after National Day for Truth and Reconciliation
				{
					return _make_generated_schedule(util::years_period{ 2027y, Epoch.get_until().year() }, true);
				}

			}



			auto make_Federal_calendar_versions() -> _calendar_versions // should it be called National? (like in https://www.bankofcanada.ca/press/upcoming-events/bank-of-canada-holiday-schedule/)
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



			// the IIAC (from 2026 CFFiM) recommended closings of the domestic bond and money markets (see IIAC above), from 2012 - might move to fin-calendar
			auto make_IIAC_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					IIAC::_make_known_schedule_0() +
					IIAC::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					IIAC::_make_known_schedule_1() +
					IIAC::_make_generated_schedule_1()
				};

				// we do not know when each annual schedule was first published (each one seems to come out in November of the year before),
				// but as long as it is the same as the generated one this does not need a separate version
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },

					{ 2021y / June / 25d, std::move(cal1) },
					// IIAC member advisory "Recommended Close of the Domestic Bond & Money Markets September 30, 2021 - 'National Day for Truth and Reconciliation'", June 25, 2021
					// (https://iiac.ca/wp-content/uploads/IIAC-Member-Advisory-September-30th-Holiday-Final.pdf,
					// https://web.archive.org/web/20210703142756/https://iiac.ca/wp-content/uploads/IIAC-Member-Advisory-September-30th-Holiday-Final.pdf)
				};
			}

		}

	}

}
