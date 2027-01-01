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

		namespace Canada
		{

			// America/Canada (Federal below) follows federal law: the days that are a "holiday" in every federal enactment, as defined in
			// the Interpretation Act, subsection 35(1) (https://laws-lois.justice.gc.ca/eng/acts/I-21/section-35.html) - see Federal for the details
			// (the counterpart of America/USA, which follows 5 U.S.C. 6103 - in both countries federal holidays are not days the whole country must observe:
			// most employers follow provincial law, and federal law sets the holidays of federal enactments, federally regulated employers and the federal public service)
			//
			// America/Toronto (Toronto below) follows Ontario law: the "holiday" of the Legislation Act, 2006 (see Toronto)
			// America/Montreal (Montreal below) follows Quebec law: the "holiday" of the Interpretation Act (CQLR, c. I-16) (see Montreal)
			// America/Vancouver (Vancouver below) follows British Columbia law: the "holiday" of the Interpretation Act (RSBC 1996, c. 238) (see Vancouver)
			// America/Edmonton (Edmonton below) follows Alberta law: the "holiday" of the Interpretation Act (RSA 2000, c. I-8) (see Edmonton)
			// America/Winnipeg (Winnipeg below) follows Manitoba law: the "holiday" of the Interpretation Act (C.C.S.M. c. I80) (see Winnipeg)
			// America/Moncton (Moncton below) follows New Brunswick law: the "holiday" of the Interpretation Act (RSNB 1973, c. I-13) (see Moncton)
			// America/Regina (Regina below) follows Saskatchewan law: the "holiday" of The Interpretation Act, 1995 (SS 1995, c. I-11.2) (see Regina)
			// America/Halifax (Halifax below) follows Nova Scotia law: the "holiday" of the Interpretation Act (R.S.N.S. 1989, c. 235) (see Halifax)
			// America/Charlottetown (Charlottetown below) follows Prince Edward Island law: the "holiday" of the Interpretation Act (RSPEI 1988, c. I-8.1) (see Charlottetown)
			// America/St_Johns (St_Johns below) follows Newfoundland and Labrador law: the "holiday" of the Interpretation Act (RSNL 1990, c. I-19), with the St. John's Regatta (see St_Johns)
			//
			// to be added later: the three territories - Yukon (America/Whitehorse), the Northwest Territories (America/Yellowknife - now a link to America/Edmonton in tzdata,
			// but the name of the place) and Nunavut (America/Iqaluit), each by the "holiday" of its Interpretation Act
			// (a province is named by its city, as Australia/Sydney is for New South Wales and America/New_York for the State of New York, consistent with tzdata;
			// tzdata names a zone by its most populous location, not its capital - "Use the most populous among locations in a region" (https://data.iana.org/time-zones/theory.html) -
			// so e.g. Vancouver rather than Victoria; when a province has no tzdata name of its own we can use a name beyond tzdata, as for Australia/Canberra;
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
				// there is no known part: the Ontario Government names the public holidays of the Employment Standards Act, 2000, but does not publish their dates
				// (https://www.ontario.ca/document/your-guide-employment-standards-act-0/public-holidays, and the Ministry of Labour's earlier page
				// http://www.labour.gov.on.ca/english/es/pubs/guide/publicholidays.php from the Wayback Machine, 2009 to 2017), unlike British Columbia (see Vancouver below);
				// the dated lists found are employers' lists (e.g. the City of Toronto's, above), so they are not used; if dates published by the Ontario Government are found,
				// a known part could be added here, as for Vancouver - contributions welcome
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
				// there is no known part: no dated list of these holidays published by the Government of Quebec was found - the dated lists found are employers' lists
				// (e.g. for the public service, https://www.quebec.ca/gouvernement/travailler-gouvernement/remuneration-avantages-sociaux/conditions-travail/jours-feries,
				// or the office closures of Revenu Quebec, https://www.revenuquebec.ca/fr/nous-joindre/liste-des-jours-feries/), so they are not used; the page of the CNESST
				// on the statutory holidays of the labour standards (https://www.cnesst.gouv.qc.ca/fr/conditions-travail/conges/jours-feries-chomes-payes) could not be read
				// (it turns away automated browsers, and the Wayback Machine has no captures of it) - if it, or another Government source, gives the dates,
				// a known part could be added here, as for Vancouver - contributions welcome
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


			namespace Vancouver // British Columbia (the province, named by its largest city, a tzdata zone - Victoria is the capital, not a tzdata name)
			{

				// from the Interpretation Act (RSBC 1996, c. 238), section 29 (https://www.bclaws.gov.bc.ca/civix/document/id/complete/statreg/96238_01, current to December 15, 2026) -
				// "holiday" in every British Columbia enactment (the provincial counterpart of the federal Interpretation Act, see Federal above):
				// (a) Sunday, Christmas Day, Good Friday and Easter Monday, (b) Canada Day, Victoria Day, British Columbia Day, Labour Day, National Day for Truth and Reconciliation,
				// Remembrance Day, Family Day and New Year's Day, (c) December 26, and (d) a day set by the Parliament of Canada or by the Legislature, or appointed by proclamation
				// of the Governor General or the Lieutenant Governor, to be observed as a day of general prayer or mourning, a day of public rejoicing or thanksgiving,
				// a day for celebrating the birthday of the reigning Sovereign, or as a public holiday
				// the same as in the consolidation current to May 14, 2001 (https://free.bcpublications.ca/civix/document/id/consol5/consol5/96238_01), apart from
				// Family Day (added by the Family Day Act, SBC 2012, c. 24, section 4) and National Day for Truth and Reconciliation (added by the National Day for Truth and Reconciliation Act,
				// SBC 2023, c. 4, section 4)
				//
				// - British Columbia Day is the first Monday of August (the British Columbia Day Act, RSBC 1996, c. 34: "The first Monday of August is a legal holiday")
				// - Family Day is the day in February prescribed by regulation under the Family Day Act (assented to May 31, 2012): the second Monday of February in the Family Day Regulation,
				//   B.C. Reg. 149/2012 (deposited June 25, 2012), so the first one was on February 11, 2013; the third Monday of February from 2019, announced on February 9, 2018
				//   (https://news.gov.bc.ca/releases/2018PREM0018-000188), by B.C. Reg. 75/2018 (April 16, 2018, https://www.bclaws.gov.bc.ca/civix/document/id/complete/statreg/149_2012)
				// - National Day for Truth and Reconciliation is September 30 ("observed on September 30, is a public holiday", SBC 2023, c. 4, section 1 - passed on February 16, 2023,
				//   Royal Assent on March 9, 2023, so from 2023)
				// - Victoria Day, Canada Day and Remembrance Day as in the Holidays Act (see Federal above): the Act does not define them, so Canada Day is July 2 when July 1 is a Sunday
				// - Thanksgiving Day is a "day of public rejoicing or thanksgiving" appointed by proclamation of the Governor General (paragraph (d)), as proclaimed in 1957 (see Federal above),
				//   and the Sovereign's birthday is celebrated on Victoria Day (also paragraph (d))
				// - no other holidays are moved: e.g. Christmas Day, December 26 and New Year's Day on a weekend stay (a day off in lieu is an employment matter)
				// - September 19, 2022 (the funeral of Queen Elizabeth II) was not a holiday of this definition: see Federal above (and the arbitration award there, which is from British Columbia);
				//   the Province gave its public service the day off as an employer
				// - Vancouver adds no holidays of its own by law (the Interpretation Act has no municipal days)
				//
				// the known part is from the lists of the statutory holidays of the Employment Standards Act (RSBC 1996, c. 113), which the Government publishes for each year
				// (https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays, earlier on the pages of the
				// Employment Standards Branch, from the Wayback Machine): they are the days of this calendar except Easter Monday and December 26 ("Easter Sunday, Easter Monday
				// and Boxing Day are not statutory holidays"), so those two are added to each year, from the Interpretation Act, with a comment;
				// where a list was corrected later, the corrected one is used: the list of December 2019 had Monday, February 11 for Family Day 2019 (it is February 18, as in later lists),
				// and the list for 2023 as of January 1, 2027 has Monday, February 21 for Family Day and Friday, April 14 for Good Friday (they are February 20 and April 7,
				// as in the list of December 2023, which is used) - apparently mistakes
				//
				// to be added later (as a separate calendar): the statutory holidays of the Employment Standards Act themselves (without Easter Monday and December 26)

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Family Day (the second Monday of February, from 2013) - the Family Day Act was assented to on May 31, 2012
				// 2 - Family Day moved to the third Monday of February from 2019 - announced on February 9, 2018
				// 3 - National Day for Truth and Reconciliation (from 2023) - the Act was passed on February 16, 2023
				//
				// the known part of each version has the years up to the first one which its announcement changed (with the lists as they are now),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version

				// from https://web.archive.org/web/20121222084800/http://www.labour.gov.bc.ca/esb/facshts/stats.htm (2011 - 2014) (Employment Standards Branch)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2012y / May / 21d, // Victoria Day
					2012y / July / 2d, // Canada Day (July 1 is a Sunday)
					2012y / August / 6d, // B.C. Day
					2012y / September / 3d, // Labour Day
					2012y / October / 8d, // Thanksgiving Day
					2012y / November / 11d, // Remembrance Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20141219231802/http://www.labour.gov.bc.ca/esb/facshts/stats.htm (2013 - 2016) (Employment Standards Branch)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / February / 11d, // Family Day
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2013y / May / 20d, // Victoria Day
					2013y / July / 1d, // Canada Day
					2013y / August / 5d, // B.C. Day
					2013y / September / 2d, // Labour Day
					2013y / October / 14d, // Thanksgiving Day
					2013y / November / 11d, // Remembrance Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20141219231802/http://www.labour.gov.bc.ca/esb/facshts/stats.htm (2013 - 2016) (Employment Standards Branch)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / February / 10d, // Family Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2014y / May / 19d, // Victoria Day
					2014y / July / 1d, // Canada Day
					2014y / August / 4d, // B.C. Day
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving Day
					2014y / November / 11d, // Remembrance Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20160124202800/http://www.labour.gov.bc.ca/esb/facshts/stats.htm (2015 - 2018) (Employment Standards Branch)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 9d, // Family Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2015y / May / 18d, // Victoria Day
					2015y / July / 1d, // Canada Day
					2015y / August / 3d, // B.C. Day
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving Day
					2015y / November / 11d, // Remembrance Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20160124202800/http://www.labour.gov.bc.ca/esb/facshts/stats.htm (2015 - 2018) (Employment Standards Branch)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 8d, // Family Day
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2016y / May / 23d, // Victoria Day
					2016y / July / 1d, // Canada Day
					2016y / August / 1d, // B.C. Day
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving Day
					2016y / November / 11d, // Remembrance Day
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20191210031725/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / February / 13d, // Family Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2017y / May / 22d, // Victoria Day
					2017y / July / 1d, // Canada Day
					2017y / August / 7d, // B.C. Day
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving Day
					2017y / November / 11d, // Remembrance Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20201212221147/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 12d, // Family Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2018y / May / 21d, // Victoria Day
					2018y / July / 2d, // Canada Day (July 1 is a Sunday)
					2018y / August / 6d, // B.C. Day
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving Day
					2018y / November / 11d, // Remembrance Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20211228095530/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Family Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2019y / May / 20d, // Victoria Day
					2019y / July / 1d, // Canada Day
					2019y / August / 5d, // B.C. Day
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving Day
					2019y / November / 11d, // Remembrance Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20231223054905/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Family Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2020y / May / 18d, // Victoria Day
					2020y / July / 1d, // Canada Day
					2020y / August / 3d, // B.C. Day
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving Day
					2020y / November / 11d, // Remembrance Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20231223054905/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Family Day
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					2021y / August / 2d, // B.C. Day
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20231223054905/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / February / 21d, // Family Day
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2022y / May / 23d, // Victoria Day
					2022y / July / 1d, // Canada Day
					2022y / August / 1d, // B.C. Day
					2022y / September / 5d, // Labour Day
					2022y / October / 10d, // Thanksgiving Day
					2022y / November / 11d, // Remembrance Day
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20231223054905/https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (Employment Standards Branch)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / February / 20d, // Family Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2023y / May / 22d, // Victoria Day
					2023y / July / 1d, // Canada Day
					2023y / August / 7d, // B.C. Day
					2023y / September / 4d, // Labour Day
					2023y / September / 30d, // National Day for Truth and Reconciliation
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 11d, // Remembrance Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (as of January 1, 2027) (Employment Standards Branch)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Family Day
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					2024y / August / 5d, // B.C. Day
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // National Day for Truth and Reconciliation
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (as of January 1, 2027) (Employment Standards Branch)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Family Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2025y / May / 19d, // Victoria Day
					2025y / July / 1d, // Canada Day
					2025y / August / 4d, // B.C. Day
					2025y / September / 1d, // Labour Day
					2025y / September / 30d, // National Day for Truth and Reconciliation
					2025y / October / 13d, // Thanksgiving Day
					2025y / November / 11d, // Remembrance Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (as of January 1, 2027) (Employment Standards Branch)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Family Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					2026y / August / 3d, // B.C. Day
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // National Day for Truth and Reconciliation
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				// from https://www2.gov.bc.ca/gov/content/employment-business/employment-standards-advice/employment-standards/statutory-holidays (as of January 1, 2027) (Employment Standards Branch)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / February / 15d, // Family Day
					2027y / March / 26d, // Good Friday
					2027y / March / 29d, // Easter Monday - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
					2027y / May / 24d, // Victoria Day
					2027y / July / 1d, // Canada Day
					2027y / August / 2d, // B.C. Day
					2027y / September / 6d, // Labour Day
					2027y / September / 30d, // National Day for Truth and Reconciliation
					2027y / October / 11d, // Thanksgiving Day
					2027y / November / 11d, // Remembrance Day
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // December 26 - not in the list (not a statutory holiday of the Employment Standards Act), but a holiday of the Interpretation Act
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2012,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Family Day
				{
					return make_known_schedule({
						_2012, _2013,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Family Day moved to the third Monday of February
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after National Day for Truth and Reconciliation
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027,
					});
				}

				constexpr auto _BritishColumbiaDay = weekday_indexed_holiday{ August / Monday[1] };
				constexpr auto _FamilyDay2 = weekday_indexed_holiday{ February / Monday[2] }; // 2013 to 2018
				constexpr auto _FamilyDay3 = weekday_indexed_holiday{ February / Monday[3] }; // from 2019
				constexpr auto _December26 = named_holiday{ December / 26d };

				// the days which all the rules have
				static auto _make_common_schedule(util::years_period period) -> schedule
				{
					// holidays which are not moved (Sunday is a holiday anyway, Saturday is not a holiday, but the holiday is not moved)
					const auto rules_not_moved = annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_BritishColumbiaDay,
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
						&_December26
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

				// 0 - before Family Day
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					return _make_common_schedule(period);
				}

				// 1 - with Family Day on the second Monday of February
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &_FamilyDay2 });
				}

				// 2 - with Family Day on the third Monday of February
				static auto _make_generated_schedule_2(util::years_period period) -> schedule
				{
					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &_FamilyDay3 });
				}

				// 3 - as 2, with National Day for Truth and Reconciliation
				static auto _make_generated_schedule_3(util::years_period period) -> schedule
				{
					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &_FamilyDay3, &_NDTR });
				}

			}


			namespace Edmonton // Alberta (the province, named by its capital, a tzdata zone - Calgary is now a little larger, but tzdata keeps its older names:
			                   // "Do not change established names if they only marginally violate the above guidelines", https://data.iana.org/time-zones/theory.html)
			{

				// from the Interpretation Act (RSA 2000, c. I-8), clause 28(1)(x) - "holiday" in every Alberta enactment (the provincial counterpart of the federal Interpretation Act,
				// see Federal above), as quoted by the Office of the Information and Privacy Commissioner of Alberta (https://oipc.ab.ca/resource/practice-note-business-day-atia-popa/)
				// (the official consolidation, https://kings-printer.alberta.ca, turns away automated browsers):
				// (i) every Sunday, (ii) New Year's Day, Alberta Family Day, Good Friday, Easter Monday, Victoria Day, Canada Day, Labour Day, Remembrance Day and Christmas Day,
				// (iii) the birthday or the day fixed by proclamation for the celebration of the birthday of the reigning sovereign, (iv) December 26, or when that date falls
				// on a Sunday or a Monday, then December 27, (v) any day appointed by proclamation of the Governor General in Council or by proclamation of the Lieutenant Governor
				// in Council for a public holiday or for a day of fast or thanksgiving or as a day of mourning, and (vi) with reference to any particular part of Alberta,
				// the day in each year that may by proclamation of the Lieutenant Governor in Council be appointed as a public holiday for that part of Alberta for the planting
				// of forest or other trees
				// the same in the consolidation current as of May 14, 2014 (so a single version covers the Epoch)
				//
				// - Alberta Family Day is the third Monday in February (the Family Day Act), Victoria Day, Canada Day and Remembrance Day as in the Holidays Act (see Federal above):
				//   Canada Day is July 2 when July 1 is a Sunday (as in the lists below)
				// - Thanksgiving Day is a day of thanksgiving appointed by proclamation of the Governor General in Council (subclause (v)), as proclaimed in 1957 (see Federal above),
				//   and the Sovereign's birthday is celebrated on Victoria Day (subclause (iii))
				// - December 26 moves to December 27 when it is a Sunday or a Monday (so December 26 itself is not a holiday then); no other holidays are moved
				// - not holidays of the Interpretation Act: Heritage Day (the first Monday in August) and National Day for Truth and Reconciliation (a federal holiday only)
				// - no day has been appointed by proclamation as a public holiday, a day of thanksgiving or a day of mourning since 2012 that we know of (September 19, 2022 was not one),
				//   and no day for the planting of trees (which would be for a part of Alberta only)
				// - Edmonton adds no holidays of its own by law (the Interpretation Act has no municipal days)
				//
				// the known part is from the lists of the general holidays of the Employment Standards Code, which the Government publishes for a few years at a time
				// (https://www.alberta.ca/alberta-general-holidays, earlier on the pages of Alberta Work, from the Wayback Machine; no dated list was found for 2012 and 2013,
				// so those years are generated by the rules): the general holidays are the days of this calendar except Easter Monday and December 26 (27),
				// which the lists give as optional holidays, with Heritage Day and National Day for Truth and Reconciliation (from 2022) - so the optional holidays which are
				// holidays of the Interpretation Act are kept, with a comment, and the others are commented out; Boxing Day is listed as December 26 in every year,
				// so when it is a Sunday or a Monday it is commented out and December 27 is added
				// (the list of March 2017 had July 1 for Canada Day 2018, a Sunday - later lists have July 2, which is used; the list as of January 1, 2027 defines Labour Day
				// as "September 1", but its dates are the first Mondays in September)
				//
				// to be added later (as a separate calendar): the general holidays of the Employment Standards Code themselves

				// from https://web.archive.org/web/20140219154438/http://work.alberta.ca/employment-standards/general-holidays.html (Alberta Employment Standards)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / February / 17d, // Alberta Family Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2014y / May / 19d, // Victoria Day
					2014y / July / 1d, // Canada Day
					//2014y / August / 4d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving Day
					2014y / November / 11d, // Remembrance Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20150214081116/http://work.alberta.ca/employment-standards/general-holidays.html (Alberta Employment Standards)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 16d, // Alberta Family Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2015y / May / 18d, // Victoria Day
					2015y / July / 1d, // Canada Day
					//2015y / August / 3d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving Day
					2015y / November / 11d, // Remembrance Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20160131070358/http://work.alberta.ca/employment-standards/general-holidays.html (Alberta Employment Standards)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 15d, // Alberta Family Day
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2016y / May / 23d, // Victoria Day
					2016y / July / 1d, // Canada Day
					//2016y / August / 1d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving Day
					2016y / November / 11d, // Remembrance Day
					2016y / December / 25d, // Christmas Day
					//2016y / December / 26d, // Boxing Day - an optional holiday in the list, but December 26 is a Monday, so the holiday of the Interpretation Act is December 27
					2016y / December / 27d, // December 27 - not in the list, the holiday of the Interpretation Act when December 26 is a Sunday or a Monday
				};

				// from https://web.archive.org/web/20171115192552/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / February / 20d, // Alberta Family Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2017y / May / 22d, // Victoria Day
					2017y / July / 1d, // Canada Day
					//2017y / August / 7d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving Day
					2017y / November / 11d, // Remembrance Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20190115185424/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 19d, // Alberta Family Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2018y / May / 21d, // Victoria Day
					2018y / July / 2d, // Canada Day (July 1 is a Sunday)
					//2018y / August / 6d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving Day
					2018y / November / 11d, // Remembrance Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20190115185424/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Alberta Family Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2019y / May / 20d, // Victoria Day
					2019y / July / 1d, // Canada Day
					//2019y / August / 5d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving Day
					2019y / November / 11d, // Remembrance Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20210101081550/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Alberta Family Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2020y / May / 18d, // Victoria Day
					2020y / July / 1d, // Canada Day
					//2020y / August / 3d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving Day
					2020y / November / 11d, // Remembrance Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20210101081550/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Alberta Family Day
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					//2021y / August / 2d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day
					2021y / December / 25d, // Christmas Day
					//2021y / December / 26d, // Boxing Day - an optional holiday in the list, but December 26 is a Sunday, so the holiday of the Interpretation Act is December 27
					2021y / December / 27d, // December 27 - not in the list, the holiday of the Interpretation Act when December 26 is a Sunday or a Monday
				};

				// from https://web.archive.org/web/20230101225314/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / February / 21d, // Alberta Family Day
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2022y / May / 23d, // Victoria Day
					2022y / July / 1d, // Canada Day
					//2022y / August / 1d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2022y / September / 5d, // Labour Day
					//2022y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2022y / October / 10d, // Thanksgiving Day
					2022y / November / 11d, // Remembrance Day
					2022y / December / 25d, // Christmas Day
					//2022y / December / 26d, // Boxing Day - an optional holiday in the list, but December 26 is a Monday, so the holiday of the Interpretation Act is December 27
					2022y / December / 27d, // December 27 - not in the list, the holiday of the Interpretation Act when December 26 is a Sunday or a Monday
				};

				// from https://web.archive.org/web/20230101225314/https://www.alberta.ca/alberta-general-holidays.aspx (Alberta Employment Standards)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / February / 20d, // Alberta Family Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2023y / May / 22d, // Victoria Day
					2023y / July / 1d, // Canada Day
					//2023y / August / 7d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2023y / September / 4d, // Labour Day
					//2023y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 11d, // Remembrance Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20250101182032/https://www.alberta.ca/alberta-general-holidays (Alberta Employment Standards)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Alberta Family Day
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					//2024y / August / 5d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2024y / September / 2d, // Labour Day
					//2024y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20250101182032/https://www.alberta.ca/alberta-general-holidays (Alberta Employment Standards)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Alberta Family Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2025y / May / 19d, // Victoria Day
					2025y / July / 1d, // Canada Day
					//2025y / August / 4d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2025y / September / 1d, // Labour Day
					//2025y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2025y / October / 13d, // Thanksgiving Day
					2025y / November / 11d, // Remembrance Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://www.alberta.ca/alberta-general-holidays (as of January 1, 2027) (Alberta Employment Standards)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Alberta Family Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					//2026y / August / 3d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2026y / September / 7d, // Labour Day
					//2026y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				// from https://www.alberta.ca/alberta-general-holidays (as of January 1, 2027) (Alberta Employment Standards)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / February / 15d, // Alberta Family Day
					2027y / March / 26d, // Good Friday
					2027y / March / 29d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2027y / May / 24d, // Victoria Day
					2027y / July / 1d, // Canada Day
					//2027y / August / 2d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2027y / September / 6d, // Labour Day
					//2027y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2027y / October / 11d, // Thanksgiving Day
					2027y / November / 11d, // Remembrance Day
					2027y / December / 25d, // Christmas Day
					//2027y / December / 26d, // Boxing Day - an optional holiday in the list, but December 26 is a Sunday, so the holiday of the Interpretation Act is December 27
					2027y / December / 27d, // December 27 - not in the list, the holiday of the Interpretation Act when December 26 is a Sunday or a Monday
				};

				// from https://www.alberta.ca/alberta-general-holidays (as of January 1, 2027) (Alberta Employment Standards)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / February / 21d, // Alberta Family Day
					2028y / April / 14d, // Good Friday
					2028y / April / 17d, // Easter Monday - an optional holiday in the list, a holiday of the Interpretation Act
					2028y / May / 22d, // Victoria Day
					2028y / July / 1d, // Canada Day
					//2028y / August / 7d, // Heritage Day - an optional holiday in the list, not a holiday of the Interpretation Act
					2028y / September / 4d, // Labour Day
					//2028y / September / 30d, // National Day for Truth and Reconciliation - an optional holiday in the list, not a holiday of the Interpretation Act
					2028y / October / 9d, // Thanksgiving Day
					2028y / November / 11d, // Remembrance Day
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day (December 26) - an optional holiday in the list, a holiday of the Interpretation Act
				};

				static auto _make_known_schedule() -> schedule
				{
					return make_known_schedule({
						_2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027, _2028,
					});
				}


				constexpr auto _AlbertaFamilyDay = weekday_indexed_holiday{ February / Monday[3] };

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					// holidays which are not moved (Sunday is a holiday anyway, Saturday is not a holiday, but the holiday is not moved)
					const auto rules_not_moved = annual_holiday_storage{
						&NewYearsDay,
						&_AlbertaFamilyDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay
					};

					const auto s1 = make_holiday_schedule(period, rules_not_moved);

					// Canada Day moves from a Sunday to July 2, but not from a Saturday
					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &_CanadaDay })
					};
					cal2.substitute(SundayFollowing);

					// December 26, or December 27 when December 26 is a Sunday or a Monday
					auto december = schedule::dates{};
					for (auto y = period.get_from(); y <= period.get_until(); ++y)
					{
						const auto d26 = y / December / 26d;
						const auto wd = weekday{ sys_days{ d26 } };
						december.insert(wd == Sunday || wd == Monday ? y / December / 27d : d26);
					}
					const auto s3 = schedule{ s1.get_period(), std::move(december) };

					return s1 | cal2.get_schedule() | s3;
				}

			}


			namespace Winnipeg // Manitoba (the province, named by its capital and largest city, a tzdata zone)
			{

				// from the Interpretation Act (C.C.S.M. c. I80), section 23 (https://web2.gov.mb.ca/laws/statutes/ccsm/_pdf.php?cap=i80, current from June 4, 2024) -
				// "holiday" in every Manitoba Act and regulation ("holiday" means a holiday as described in section 23):
				// 23(1) 1 Sundays, 2 New Year's Day, 2.1 the third Monday in February, to be known as "Louis Riel Day", 3 Good Friday, 4 Victoria Day, 5 July 1, 6 Labour Day,
				// 6.1 Orange Shirt Day (National Day for Truth and Reconciliation), 7 Thanksgiving Day, 8 Remembrance Day, 9 Christmas Day, 10 the day after Christmas Day,
				// known as "Boxing Day", 11 any day declared a holiday by a proclamation of the Governor General or Lieutenant Governor
				// 23(2) "When a holiday other than Sunday or Remembrance Day falls on a Sunday, the next day is a holiday." "When Christmas Day falls on a Sunday,
				// December 27th is a holiday."
				// the history of section 23 (S.M. 2007, c. 18, s. 2 - Louis Riel Day, before the Epoch; S.M. 2019, c. 11, s. 14 - item 5 replaced with "July 1", the same date;
				// S.M. 2023, c. 50, s. 2 - Orange Shirt Day, assented to December 7, 2023, from 2024)
				//
				// - Easter Monday is not a holiday in Manitoba law (unlike the other provinces so far)
				// - Victoria Day as in the Holidays Act (see Federal above), Thanksgiving Day as proclaimed in 1957 (see Federal above)
				// - a holiday on a Sunday adds the next day (a holiday anyway, or the next one after it - e.g. Christmas Day on a Sunday gives Boxing Day on the Monday
				//   and December 27), but not for Remembrance Day; a holiday on a Saturday is not moved
				// - no day has been declared a holiday by proclamation since 2012 that we know of (September 19, 2022 was not one)
				// - Winnipeg adds no holidays of its own by law (the Interpretation Act has no municipal days)
				//
				// the known part is from the lists of the general holidays of the Employment Standards Code, which the Government publishes for three years at a time
				// (https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html, earlier versions from the Wayback Machine; no dated list
				// was found for 2012, so that year is generated by the rules): the general holidays are the days of this calendar except Remembrance Day, Boxing Day
				// and the days added for a holiday on a Sunday ("Are Easter Sunday, Terry Fox Day, Remembrance Day and Boxing Day general holidays?" - no), so those are added
				// to each year, from the Interpretation Act, with a comment
				// (the list of January 2016 had July 1 for Canada Day 2018, a Sunday - later lists have July 2, which is used)
				//
				// to be added later (as a separate calendar): the general holidays of the Employment Standards Code themselves

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Orange Shirt Day (from 2024) - the Act was assented to on December 7, 2023
				//
				// the known part of each version has the years up to the first one which its announcement changed (with the lists as they are now),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version

				// from https://web.archive.org/web/20150102074724/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / February / 18d, // Louis Riel Day
					2013y / March / 29d, // Good Friday
					2013y / May / 20d, // Victoria Day
					2013y / July / 1d, // Canada Day (July 1)
					2013y / September / 2d, // Labour Day
					2013y / October / 14d, // Thanksgiving Day
					2013y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20150102074724/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / February / 17d, // Louis Riel Day
					2014y / April / 18d, // Good Friday
					2014y / May / 19d, // Victoria Day
					2014y / July / 1d, // Canada Day (July 1)
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving Day
					2014y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20150102074724/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 16d, // Louis Riel Day
					2015y / April / 3d, // Good Friday
					2015y / May / 18d, // Victoria Day
					2015y / July / 1d, // Canada Day (July 1)
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving Day
					2015y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20160125020308/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 15d, // Louis Riel Day
					2016y / March / 25d, // Good Friday
					2016y / May / 23d, // Victoria Day
					2016y / July / 1d, // Canada Day (July 1)
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving Day
					2016y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
					2016y / December / 27d, // not in the list - Christmas Day is a Sunday, so December 27 is a holiday (subsection 23(2) of the Interpretation Act)
				};

				// from https://web.archive.org/web/20170502062753/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // not in the list - January 1 is a Sunday, so the next day is a holiday (subsection 23(2) of the Interpretation Act)
					2017y / February / 20d, // Louis Riel Day
					2017y / April / 14d, // Good Friday
					2017y / May / 22d, // Victoria Day
					2017y / July / 1d, // Canada Day (July 1)
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving Day
					2017y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20190528122843/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 19d, // Louis Riel Day
					2018y / March / 30d, // Good Friday
					2018y / May / 21d, // Victoria Day
					2018y / July / 1d, // July 1 - a Sunday, not in the list, but a holiday of the Interpretation Act
					2018y / July / 2d, // Canada Day in the list (July 1 is a Sunday, so the next day is a holiday by subsection 23(2) of the Interpretation Act)
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving Day
					2018y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20200205195959/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Louis Riel Day
					2019y / April / 19d, // Good Friday
					2019y / May / 20d, // Victoria Day
					2019y / July / 1d, // Canada Day (July 1)
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving Day
					2019y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20220121081932/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Louis Riel Day
					2020y / April / 10d, // Good Friday
					2020y / May / 18d, // Victoria Day
					2020y / July / 1d, // Canada Day (July 1)
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving Day
					2020y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20220121081932/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Louis Riel Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day (July 1)
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
					2021y / December / 27d, // not in the list - Boxing Day is a Sunday, so the next day is a holiday (subsection 23(2) of the Interpretation Act)
				};

				// from https://web.archive.org/web/20230102143850/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / February / 21d, // Louis Riel Day
					2022y / April / 15d, // Good Friday
					2022y / May / 23d, // Victoria Day
					2022y / July / 1d, // Canada Day (July 1)
					2022y / September / 5d, // Labour Day
					2022y / October / 10d, // Thanksgiving Day
					2022y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
					2022y / December / 27d, // not in the list - Christmas Day is a Sunday, so December 27 is a holiday (subsection 23(2) of the Interpretation Act)
				};

				// from https://web.archive.org/web/20250214173110/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // not in the list - January 1 is a Sunday, so the next day is a holiday (subsection 23(2) of the Interpretation Act)
					2023y / February / 20d, // Louis Riel Day
					2023y / April / 7d, // Good Friday
					2023y / May / 22d, // Victoria Day
					2023y / July / 1d, // Canada Day (July 1)
					2023y / September / 4d, // Labour Day
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20250214173110/https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (Manitoba Employment Standards)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Louis Riel Day
					2024y / March / 29d, // Good Friday
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day (July 1)
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // Orange Shirt Day (National Day for Truth and Reconciliation)
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (as of January 1, 2027) (Manitoba Employment Standards)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Louis Riel Day
					2025y / April / 18d, // Good Friday
					2025y / May / 19d, // Victoria Day
					2025y / July / 1d, // Canada Day (July 1)
					2025y / September / 1d, // Labour Day
					2025y / September / 30d, // Orange Shirt Day (National Day for Truth and Reconciliation)
					2025y / October / 13d, // Thanksgiving Day
					2025y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (as of January 1, 2027) (Manitoba Employment Standards)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Louis Riel Day
					2026y / April / 3d, // Good Friday
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day (July 1)
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // Orange Shirt Day (National Day for Truth and Reconciliation)
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
				};

				// from https://www.gov.mb.ca/labour/standards/doc,gen-holidays-after-april-30-07,factsheet.html (as of January 1, 2027) (Manitoba Employment Standards)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / February / 15d, // Louis Riel Day
					2027y / March / 26d, // Good Friday
					2027y / May / 24d, // Victoria Day
					2027y / July / 1d, // Canada Day (July 1)
					2027y / September / 6d, // Labour Day
					2027y / September / 30d, // Orange Shirt Day (National Day for Truth and Reconciliation)
					2027y / October / 11d, // Thanksgiving Day
					2027y / November / 11d, // Remembrance Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act (not moved from a Sunday)
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day - not in the list (not a general holiday of the Employment Standards Code), but a holiday of the Interpretation Act
					2027y / December / 27d, // not in the list - Boxing Day is a Sunday, so the next day is a holiday (subsection 23(2) of the Interpretation Act)
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Orange Shirt Day
				{
					return make_known_schedule({
						_2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027,
					});
				}


				constexpr auto _LouisRielDay = weekday_indexed_holiday{ February / Monday[3] };
				constexpr auto _OrangeShirtDay = named_holiday{ September / 30d }; // National Day for Truth and Reconciliation
				constexpr auto _July1 = named_holiday{ July / 1d };

				// the days which all the rules have, with the holidays which get the next day when they are on a Sunday
				static auto _make_schedule(util::years_period period, annual_holiday_storage rules_with_next_day) -> schedule
				{
					// 23(2): a holiday on a Sunday makes the next day a holiday (the next one which is not a holiday, as for Christmas Day and Boxing Day)
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_next_day)
					};
					cal1.add_substitutes(SundayFollowing);

					// Remembrance Day is not moved
					return cal1.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &_RemembranceDay });
				}

				// 0 - before Orange Shirt Day
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					return _make_schedule(period, annual_holiday_storage{
						&NewYearsDay,
						&_LouisRielDay,
						&GoodFriday,
						&_VictoriaDay,
						&_July1,
						&_LabourDay,
						&_ThanksgivingDay,
						&ChristmasDay,
						&BoxingDay,
					});
				}

				// 1 - with Orange Shirt Day (from 2024)
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					return _make_schedule(period, annual_holiday_storage{
						&NewYearsDay,
						&_LouisRielDay,
						&GoodFriday,
						&_VictoriaDay,
						&_July1,
						&_LabourDay,
						&_OrangeShirtDay,
						&_ThanksgivingDay,
						&ChristmasDay,
						&BoxingDay,
					});
				}

			}


			namespace Moncton // New Brunswick (the province, named by its largest city, a tzdata zone - Fredericton, the capital and the FpML city (CAFR), is not a tzdata name)
			{

				// from the Interpretation Act (RSNB 1973, c. I-13), section 38 - "holiday" in every New Brunswick Act, read from the copies of https://laws.gnb.ca/en/ShowPdf/cs/I-13.pdf
				// on the Wayback Machine of June 10, 2017 and March 7, 2026 (laws.gnb.ca turns away automated browsers):
				// "holiday" includes Sunday, New Year's Day, Family Day as defined in the Employment Standards Act, Good Friday, Easter Monday, Canada Day, Christmas Day,
				// the birthday or the day appointed for the celebration of the birth of the reigning Sovereign, Victoria Day, New Brunswick Day, Labour Day, and any day appointed
				// by any Statute in force in the Province or by Proclamation of the Governor-General or of the Lieutenant-Governor as a general holiday within the Province,
				// and whenever a holiday other than Sunday falls on a Sunday, the expression "holiday" includes the following day
				// the same in both copies, apart from Family Day (added by An Act Respecting Family Day, 2017, c. 38, assented to May 5, 2017 - "the third Monday in February"
				// in the Employment Standards Act, so from 2018)
				//
				// - Remembrance Day is included, as a day appointed by a Statute in force in the Province as a general holiday: the Holidays Act (Canada) makes November 11
				//   a "legal holiday" throughout Canada (a reading of the definition - Remembrance Day is not named in it)
				// - Thanksgiving Day is not included: the proclamation of 1957 (see Federal above) appoints it as a day of thanksgiving, not "as a general holiday within the Province"
				//   (unlike the federal Interpretation Act, which names days of thanksgiving) - a reading of the definition
				// - Boxing Day is not included: nothing appoints it as a general holiday (it is a "prescribed day of rest" of the Days of Rest Act, for the closing of businesses)
				// - (the Provincial Court Act's own "holiday", the Employment Standards Act's public holidays and the Government's statutory holidays for its employees are other lists)
				// - New Brunswick Day is the first Monday in August, Victoria Day as in the Holidays Act (see Federal above)
				// - a holiday on a Sunday adds the following day (e.g. Canada Day on a Sunday gives July 2, Christmas Day on a Sunday gives December 26); a holiday on a Saturday is not moved
				// - no day has been appointed as a general holiday since 2012 that we know of (September 19, 2022 was not one)
				// - Moncton adds no holidays of its own by law
				//
				// there is no known part: the Government's employment standards pages name the public holidays, but do not give their dates (and gnb.ca turns away automated browsers);
				// if dates published by the Government of New Brunswick are found, a known part could be added here, as for Vancouver - contributions welcome
				//
				// to be added later (as separate calendars): the public holidays of the Employment Standards Act and the prescribed days of rest of the Days of Rest Act

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Family Day (from 2018) - An Act Respecting Family Day was assented to on May 5, 2017

				constexpr auto _FamilyDay = weekday_indexed_holiday{ February / Monday[3] };
				constexpr auto _NewBrunswickDay = weekday_indexed_holiday{ August / Monday[1] };
				constexpr auto _July1 = named_holiday{ July / 1d }; // Canada Day

				// a holiday on a Sunday adds the following day (the following one which is not a holiday)
				static auto _make_schedule(util::years_period period, annual_holiday_storage rules) -> schedule
				{
					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules)
					};
					cal.add_substitutes(SundayFollowing);

					return cal.get_schedule();
				}

				// 0 - before Family Day
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					return _make_schedule(period, annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_July1,
						&_NewBrunswickDay,
						&_LabourDay,
						&_RemembranceDay,
						&ChristmasDay,
					});
				}

				// 1 - with Family Day (from 2018)
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					return _make_schedule(period, annual_holiday_storage{
						&NewYearsDay,
						&_FamilyDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_July1,
						&_NewBrunswickDay,
						&_LabourDay,
						&_RemembranceDay,
						&ChristmasDay,
					});
				}

			}

			namespace Regina // Saskatchewan (the province, named by its capital, a tzdata zone - Saskatoon is now larger, but tzdata keeps its established names, see Edmonton above)
			{

				// from The Interpretation Act, 1995 (SS 1995, c. I-11.2), subsection 27(1) - "holiday" in every Saskatchewan enactment, read from the consolidation of
				// December 30, 2010 (https://pubsaskdev.blob.core.windows.net/pubsask-prod/84331/I11-2-2010-12-30.pdf - the later consolidations on publications.saskatchewan.ca
				// could not be read here):
				// "holiday" means: (a) Sunday; (b) New Year's Day, Family Day, Good Friday, Victoria Day, Canada Day, Saskatchewan Day, Labour Day, Thanksgiving Day, Remembrance Day,
				// Christmas Day and Boxing Day, and when one of those dates, other than Remembrance Day or Boxing Day, falls on a Sunday, it includes the following day;
				// (c) any day appointed by an Act of the Parliament of Canada or by proclamation of the Governor General or Lieutenant Governor as a public holiday
				// (Family Day was added by The Labour Standards Consequential Amendments Act, 2006, before the Epoch)
				//
				// - Easter Monday is not a holiday in Saskatchewan law (as in Manitoba)
				// - Family Day is the third Monday in February and Saskatchewan Day the first Monday in August (The Saskatchewan Employment Act, subsection 2-30(1)),
				//   Victoria Day as in the Holidays Act (see Federal above), Thanksgiving Day as proclaimed in 1957 (see Federal above)
				// - a holiday on a Sunday adds the following day (e.g. Canada Day on a Sunday gives July 2, Christmas Day on a Sunday gives December 26 - Boxing Day anyway),
				//   but not for Remembrance Day or Boxing Day; a holiday on a Saturday is not moved
				// - National Day for Truth and Reconciliation is not included: the federal Act of 2021 (see Federal above) made it a "holiday" of federal enactments,
				//   it did not appoint it as a public holiday (and the Government says it is not a public holiday in Saskatchewan) - a reading of (c)
				// - no day has been appointed as a public holiday by proclamation since 2012 that we know of (September 19, 2022 was not one)
				// - Regina adds no holidays of its own by law
				//
				// the known part is from the lists of the public holidays of The Saskatchewan Employment Act, which the Government publishes for the current and the next years
				// (https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays, the earlier versions and
				// the earlier pages of the Ministry of Labour Relations and Workplace Safety from the Wayback Machine): the public holidays are the days of this calendar except
				// Boxing Day ("Easter Monday, Christmas Eve and Boxing Day are not public holidays"), so it is added to each year, from the Interpretation Act, with a comment;
				// for a holiday on a Sunday the lists give the Monday (for an establishment normally closed on Sunday), so the Sunday itself is added with a comment,
				// and the Monday the lists give for Remembrance Day 2018 is commented out
				// (earlier lists had July 1 for Canada Day 2012 - the list of January 2012 - and for Canada Day 2018 - the list of January 2017 - and December 25 for
				// Christmas Day 2016 - the list of January 2014; the later lists, which are used, have July 2, July 2 and December 26)
				//
				// to be added later (as a separate calendar): the public holidays of The Saskatchewan Employment Act themselves

				// the known part has all the years published so far; the later years are generated by the rules

				// from https://web.archive.org/web/20130122132400/https://www.lrws.gov.sk.ca/public-holidays (Saskatchewan Employment Standards)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day
					2012y / January / 2d, // not in the list - New Year's Day is a Sunday, so the following day is a holiday (subsection 27(1) of the Interpretation Act, 1995)
					2012y / February / 20d, // Family Day
					2012y / April / 6d, // Good Friday
					2012y / May / 21d, // Victoria Day
					2012y / July / 1d, // Canada Day - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2012y / July / 2d, // Canada Day in the list (July 1 is a Sunday, so the following day is a holiday by subsection 27(1) of the Interpretation Act, 1995)
					2012y / August / 6d, // Saskatchewan Day
					2012y / September / 3d, // Labour Day
					2012y / October / 8d, // Thanksgiving
					2012y / November / 11d, // Remembrance Day - a Sunday (the Interpretation Act does not add the following day for Remembrance Day)
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20140119180955/https://www.lrws.gov.sk.ca/public-holidays (Saskatchewan Employment Standards)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / February / 18d, // Family Day
					2013y / March / 29d, // Good Friday
					2013y / May / 20d, // Victoria Day
					2013y / July / 1d, // Canada Day
					2013y / August / 5d, // Saskatchewan Day
					2013y / September / 2d, // Labour Day
					2013y / October / 14d, // Thanksgiving
					2013y / November / 11d, // Remembrance Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20140119180955/https://www.lrws.gov.sk.ca/public-holidays (Saskatchewan Employment Standards)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / February / 17d, // Family Day
					2014y / April / 18d, // Good Friday
					2014y / May / 19d, // Victoria Day
					2014y / July / 1d, // Canada Day
					2014y / August / 4d, // Saskatchewan Day
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving
					2014y / November / 11d, // Remembrance Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20140119180955/https://www.lrws.gov.sk.ca/public-holidays (Saskatchewan Employment Standards)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 16d, // Family Day
					2015y / April / 3d, // Good Friday
					2015y / May / 18d, // Victoria Day
					2015y / July / 1d, // Canada Day
					2015y / August / 3d, // Saskatchewan Day
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving
					2015y / November / 11d, // Remembrance Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20170113100239/https://www.saskatchewan.ca/business/employment-standards/vacations-holidays-leaves-and-absences/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 15d, // Family Day
					2016y / March / 25d, // Good Friday
					2016y / May / 23d, // Victoria Day
					2016y / July / 1d, // Canada Day
					2016y / August / 1d, // Saskatchewan Day
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving
					2016y / November / 11d, // Remembrance Day
					2016y / December / 25d, // Christmas Day - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2016y / December / 26d, // Christmas Day in the list (December 25 is a Sunday, so the following day is a holiday by subsection 27(1) of the Interpretation Act, 1995) - also Boxing Day
				};

				// from https://web.archive.org/web/20180218085804/https://www.saskatchewan.ca/business/employment-standards/vacations-holidays-leaves-and-absences/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2017y / January / 2d, // New Year's Day in the list (January 1 is a Sunday, so the following day is a holiday by subsection 27(1) of the Interpretation Act, 1995)
					2017y / February / 20d, // Family Day
					2017y / April / 14d, // Good Friday
					2017y / May / 22d, // Victoria Day
					2017y / July / 1d, // Canada Day
					2017y / August / 7d, // Saskatchewan Day
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving
					2017y / November / 11d, // Remembrance Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20181030062502/https://www.saskatchewan.ca/business/employment-standards/vacations-holidays-leaves-and-absences/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 19d, // Family Day
					2018y / March / 30d, // Good Friday
					2018y / May / 21d, // Victoria Day
					2018y / July / 1d, // Canada Day - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2018y / July / 2d, // Canada Day in the list (July 1 is a Sunday, so the following day is a holiday by subsection 27(1) of the Interpretation Act, 1995)
					2018y / August / 6d, // Saskatchewan Day
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving
					2018y / November / 11d, // Remembrance Day - a Sunday, not in the list, but a holiday of the Interpretation Act (which does not add the following day for Remembrance Day)
					//2018y / November / 12d, // Remembrance Day in the list (the Employment Standards Regulations move it to the Monday for an establishment normally closed on Sunday) - not a holiday of the Interpretation Act
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20181030062502/https://www.saskatchewan.ca/business/employment-standards/vacations-holidays-leaves-and-absences/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Family Day
					2019y / April / 19d, // Good Friday
					2019y / May / 20d, // Victoria Day
					2019y / July / 1d, // Canada Day
					2019y / August / 5d, // Saskatchewan Day
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving
					2019y / November / 11d, // Remembrance Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20210101085248/https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Family Day
					2020y / April / 10d, // Good Friday
					2020y / May / 18d, // Victoria Day
					2020y / July / 1d, // Canada Day
					2020y / August / 3d, // Saskatchewan Day
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving
					2020y / November / 11d, // Remembrance Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20210101085248/https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Family Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					2021y / August / 2d, // Saskatchewan Day
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving
					2021y / November / 11d, // Remembrance Day
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act (a Sunday - the Interpretation Act does not add the following day for Boxing Day)
				};

				// from https://web.archive.org/web/20221201004112/https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / February / 21d, // Family Day
					2022y / April / 15d, // Good Friday
					2022y / May / 23d, // Victoria Day
					2022y / July / 1d, // Canada Day
					2022y / August / 1d, // Saskatchewan Day
					2022y / September / 5d, // Labour Day
					2022y / October / 10d, // Thanksgiving
					2022y / November / 11d, // Remembrance Day
					2022y / December / 25d, // Christmas Day - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2022y / December / 26d, // Christmas Day in the list (December 25 is a Sunday, so the following day is a holiday by subsection 27(1) of the Interpretation Act, 1995) - also Boxing Day
				};

				// from https://web.archive.org/web/20230225144649/https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2023y / January / 2d, // New Year's Day in the list (January 1 is a Sunday, so the following day is a holiday by subsection 27(1) of the Interpretation Act, 1995)
					2023y / February / 20d, // Family Day
					2023y / April / 7d, // Good Friday
					2023y / May / 22d, // Victoria Day
					2023y / July / 1d, // Canada Day
					2023y / August / 7d, // Saskatchewan Day
					2023y / September / 4d, // Labour Day
					2023y / October / 9d, // Thanksgiving
					2023y / November / 11d, // Remembrance Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20250113224417/https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Family Day
					2024y / March / 29d, // Good Friday
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					2024y / August / 5d, // Saskatchewan Day
					2024y / September / 2d, // Labour Day
					2024y / October / 14d, // Thanksgiving
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://web.archive.org/web/20250113224417/https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (Saskatchewan Employment Standards)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Family Day
					2025y / April / 18d, // Good Friday
					2025y / May / 19d, // Victoria Day
					2025y / July / 1d, // Canada Day
					2025y / August / 4d, // Saskatchewan Day
					2025y / September / 1d, // Labour Day
					2025y / October / 13d, // Thanksgiving
					2025y / November / 11d, // Remembrance Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (as of January 1, 2027) (Saskatchewan Employment Standards)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Family Day
					2026y / April / 3d, // Good Friday
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					2026y / August / 3d, // Saskatchewan Day
					2026y / September / 7d, // Labour Day
					2026y / October / 12d, // Thanksgiving
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act
				};

				// from https://www.saskatchewan.ca/business/employment-standards/public-statutory-holidays/list-of-saskatchewan-public-holidays (as of January 1, 2027) (Saskatchewan Employment Standards)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / February / 15d, // Family Day
					2027y / March / 26d, // Good Friday
					2027y / May / 24d, // Victoria Day
					2027y / July / 1d, // Canada Day
					2027y / August / 2d, // Saskatchewan Day
					2027y / September / 6d, // Labour Day
					2027y / October / 11d, // Thanksgiving
					2027y / November / 11d, // Remembrance Day
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day - not in the list (not a public holiday of The Saskatchewan Employment Act), but a holiday of the Interpretation Act (a Sunday - the Interpretation Act does not add the following day for Boxing Day)
				};

				static auto _make_known_schedule() -> schedule
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027,
					});
				}


				constexpr auto _FamilyDay = weekday_indexed_holiday{ February / Monday[3] };
				constexpr auto _SaskatchewanDay = weekday_indexed_holiday{ August / Monday[1] };
				constexpr auto _July1 = named_holiday{ July / 1d }; // Canada Day

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					// a holiday on a Sunday includes the following day (the following one which is not a holiday)
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{
							&NewYearsDay,
							&_FamilyDay,
							&GoodFriday,
							&_VictoriaDay,
							&_July1,
							&_SaskatchewanDay,
							&_LabourDay,
							&_ThanksgivingDay,
							&ChristmasDay,
						})
					};
					cal1.add_substitutes(SundayFollowing);

					// Remembrance Day and Boxing Day are not moved
					return cal1.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &_RemembranceDay, &BoxingDay });
				}

			}


			namespace Halifax // Nova Scotia (the province, named by its capital and largest city, a tzdata zone)
			{

				// from the Interpretation Act (R.S.N.S. 1989, c. 235), clause 7(1)(j) - "holiday" in every Nova Scotia enactment
				// (https://www.nslegislature.ca/sites/default/files/legc/statutes%20HTML/interpretation.htm, as amended to 2025):
				// "holiday" includes Sunday, New Year's Day, Good Friday, Canada Day, Christmas Day, the birthday or the day appointed for the celebration of the birth of
				// the reigning Sovereign, Victoria Day, Labour Day, Remembrance Day, the third Monday in February and any day appointed by any statute in force in the Province
				// or by proclamation of the Governor General or of the Lieutenant Governor as a general holiday or for general fast or thanksgiving, and whenever a holiday
				// other than Remembrance Day falls on a Sunday the expression holiday includes the following day
				// (the third Monday in February was added by the February Holiday Act, S.N.S. 2013, c. 35, s. 3 - Royal Assent on December 12, 2013, "in 2015 and in each
				// subsequent year", named Nova Scotia Heritage Day by N.S. Reg. 9/2015; https://nslegislature.ca/node/95178)
				//
				// - Thanksgiving Day is included, as a day appointed by proclamation of the Governor General for general thanksgiving (the proclamation of 1957, see Federal above) -
				//   a reading of the definition (unlike New Brunswick, where only a day appointed "as a general holiday" counts, see Moncton)
				// - not included: Easter Monday, Natal Day (the first Monday in August, a civic holiday), Boxing Day (a retail closing day only)
				//   and National Day for Truth and Reconciliation (a federal holiday only)
				// - Victoria Day as in the Holidays Act (see Federal above), which is also the day for the celebration of the birth of the Sovereign
				// - a holiday on a Sunday adds the following day (e.g. Canada Day on a Sunday gives July 2, Christmas Day on a Sunday gives December 26), but not for Remembrance Day;
				//   a holiday on a Saturday is not moved
				// - September 19, 2022 (the funeral of Queen Elizabeth II) is not included: the Province made it a holiday for its offices and schools, "not considered a paid general
				//   holiday under the Nova Scotia Labour Standards Code" (CBC), and we found no proclamation of it as a general holiday (none in the Royal Gazette of September 21, 2022)
				// - Halifax adds no holidays of its own by law (Natal Day is by municipal decision)
				//
				// the known part is from the charts of the paid holidays of the Labour Standards Code, which the Government publishes for one or two years at a time
				// (https://novascotia.ca/lae/employmentrights/holidaychart.asp, earlier versions - and gov.ns.ca for 2012 - from the Wayback Machine): the paid holidays are
				// the days of this calendar except Victoria Day, Thanksgiving Day, Remembrance Day ("governed by the Remembrance Day Act") and the days added for a holiday
				// on a Sunday, so those are added to each year, from the Interpretation Act, with a comment
				// (the charts give a holiday on a Sunday on the Sunday itself, apart from Canada Day 2012, which is on July 2; the retail closing day charts on the same page,
				// with Easter Sunday and Boxing Day, are another list)
				//
				// to be added later (as separate calendars): the paid holidays of the Labour Standards Code and the retail closing days

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Nova Scotia Heritage Day (from 2015) - the February Holiday Act was assented to on December 12, 2013
				//
				// the known part of each version has the years up to the first one which its announcement changed (with the charts as they are now),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version

				// from https://web.archive.org/web/20121028045616/https://www.gov.ns.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day
					2012y / January / 2d, // not in the list - New Year's Day is a Sunday, so the following day is a holiday (clause 7(1)(j) of the Interpretation Act)
					2012y / April / 6d, // Good Friday
					2012y / May / 21d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2012y / July / 1d, // Canada Day (July 1) - a Sunday, not in the list (the list has the following day), but a holiday of the Interpretation Act
					2012y / July / 2d, // Canada Day in the list (July 1 is a Sunday, so the following day is a holiday by clause 7(1)(j) of the Interpretation Act)
					2012y / September / 3d, // Labour Day
					2012y / October / 8d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2012y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a Sunday - the Interpretation Act does not add the following day for Remembrance Day)
					2012y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20131224132113/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / March / 29d, // Good Friday
					2013y / May / 20d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2013y / July / 1d, // Canada Day
					2013y / September / 2d, // Labour Day
					2013y / October / 14d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2013y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2013y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20141201081146/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / April / 18d, // Good Friday
					2014y / May / 19d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2014y / July / 1d, // Canada Day
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2014y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2014y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20151215173020/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 16d, // Nova Scotia Heritage Day
					2015y / April / 3d, // Good Friday
					2015y / May / 18d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2015y / July / 1d, // Canada Day
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2015y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2015y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20161104171646/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 15d, // Nova Scotia Heritage Day
					2016y / March / 25d, // Good Friday
					2016y / May / 23d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2016y / July / 1d, // Canada Day
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2016y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // not in the list - Christmas Day is a Sunday, so the following day is a holiday (clause 7(1)(j) of the Interpretation Act)
				};

				// from https://web.archive.org/web/20171105023620/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // not in the list - New Year's Day is a Sunday, so the following day is a holiday (clause 7(1)(j) of the Interpretation Act)
					2017y / February / 20d, // Nova Scotia Heritage Day
					2017y / April / 14d, // Good Friday
					2017y / May / 22d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2017y / July / 1d, // Canada Day
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2017y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2017y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20181208235803/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 19d, // Nova Scotia Heritage Day
					2018y / March / 30d, // Good Friday
					2018y / May / 21d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2018y / July / 1d, // Canada Day
					2018y / July / 2d, // not in the list - Canada Day is a Sunday, so the following day is a holiday (clause 7(1)(j) of the Interpretation Act)
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2018y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a Sunday - the Interpretation Act does not add the following day for Remembrance Day)
					2018y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20191206094615/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Nova Scotia Heritage Day
					2019y / April / 19d, // Good Friday
					2019y / May / 20d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2019y / July / 1d, // Canada Day
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2019y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2019y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20201204032410/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Nova Scotia Heritage Day
					2020y / April / 10d, // Good Friday
					2020y / May / 18d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2020y / July / 1d, // Canada Day
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2020y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2020y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20201204032410/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Nova Scotia Heritage Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2021y / July / 1d, // Canada Day
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2021y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2021y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20221005032619/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / February / 21d, // Nova Scotia Heritage Day
					2022y / April / 15d, // Good Friday
					2022y / May / 23d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2022y / July / 1d, // Canada Day
					2022y / September / 5d, // Labour Day
					2022y / October / 10d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2022y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // not in the list - Christmas Day is a Sunday, so the following day is a holiday (clause 7(1)(j) of the Interpretation Act)
				};

				// from https://web.archive.org/web/20221005032619/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // not in the list - New Year's Day is a Sunday, so the following day is a holiday (clause 7(1)(j) of the Interpretation Act)
					2023y / February / 20d, // Nova Scotia Heritage Day
					2023y / April / 7d, // Good Friday
					2023y / May / 22d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2023y / July / 1d, // Canada Day
					2023y / September / 4d, // Labour Day
					2023y / October / 9d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2023y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2023y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20240619181804/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Nova Scotia Heritage Day
					2024y / March / 29d, // Good Friday
					2024y / May / 20d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2024y / July / 1d, // Canada Day
					2024y / September / 2d, // Labour Day
					2024y / October / 14d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2024y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2024y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20251211034905/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Nova Scotia Heritage Day
					2025y / April / 18d, // Good Friday
					2025y / May / 19d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2025y / July / 1d, // Canada Day
					2025y / September / 1d, // Labour Day
					2025y / October / 13d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2025y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2025y / December / 25d, // Christmas Day
				};

				// from https://web.archive.org/web/20251211034905/https://novascotia.ca/lae/employmentrights/holidaychart.asp (Nova Scotia Labour Standards - paid holidays)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Nova Scotia Heritage Day
					2026y / April / 3d, // Good Friday
					2026y / May / 18d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2026y / July / 1d, // Canada Day
					2026y / September / 7d, // Labour Day
					2026y / October / 12d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2026y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2026y / December / 25d, // Christmas Day
				};

				// from https://novascotia.ca/lae/employmentrights/holidaychart.asp (as of January 1, 2027) (Nova Scotia Labour Standards - paid holidays)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / February / 15d, // Nova Scotia Heritage Day
					2027y / March / 26d, // Good Friday
					2027y / May / 24d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2027y / July / 1d, // Canada Day
					2027y / September / 6d, // Labour Day
					2027y / October / 11d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2027y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2027y / December / 25d, // Christmas Day
				};

				// from https://novascotia.ca/lae/employmentrights/holidaychart.asp (as of January 1, 2027) (Nova Scotia Labour Standards - paid holidays)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / February / 21d, // Nova Scotia Heritage Day
					2028y / April / 14d, // Good Friday
					2028y / May / 22d, // Victoria Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (also the day for the celebration of the birth of the Sovereign)
					2028y / July / 1d, // Canada Day
					2028y / September / 4d, // Labour Day
					2028y / October / 9d, // Thanksgiving Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act (a day appointed by proclamation of the Governor General for general thanksgiving)
					2028y / November / 11d, // Remembrance Day - not in the list (not a paid holiday of the Labour Standards Code), but a holiday of the Interpretation Act
					2028y / December / 25d, // Christmas Day
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2012, _2013, _2014,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Nova Scotia Heritage Day
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027, _2028,
					});
				}


				constexpr auto _HeritageDay = weekday_indexed_holiday{ February / Monday[3] }; // Nova Scotia Heritage Day
				constexpr auto _July1 = named_holiday{ July / 1d }; // Canada Day

				// the days which all the rules have, with the holidays which get the following day when they are on a Sunday
				static auto _make_schedule(util::years_period period, annual_holiday_storage rules_with_following_day) -> schedule
				{
					// a holiday on a Sunday includes the following day (the following one which is not a holiday)
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_following_day)
					};
					cal1.add_substitutes(SundayFollowing);

					// Remembrance Day is not moved
					return cal1.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &_RemembranceDay });
				}

				// 0 - before Nova Scotia Heritage Day
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					return _make_schedule(period, annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_July1,
						&_LabourDay,
						&_ThanksgivingDay,
						&ChristmasDay,
					});
				}

				// 1 - with Nova Scotia Heritage Day (from 2015)
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					return _make_schedule(period, annual_holiday_storage{
						&NewYearsDay,
						&_HeritageDay,
						&GoodFriday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_July1,
						&_LabourDay,
						&_ThanksgivingDay,
						&ChristmasDay,
					});
				}

			}


			namespace Charlottetown // Prince Edward Island (the province, named by its capital and largest city - not a tzdata name: the Island keeps the time of America/Halifax,
			                        // and tzdata does not need a name for every region - "There is no requirement that every country or national capital must have a timezone name"
			                        // (https://data.iana.org/time-zones/theory.html); a name beyond tzdata, as Australia/Canberra)
			{

				// from the Interpretation Act (RSPEI 1988, c. I-8.1), clause 1(w) of its Schedule (S.P.E.I. 2021, c. 10) - "holiday" in every Prince Edward Island enactment
				// (https://www.princeedwardisland.ca/sites/default/files/legislation/i-08-1-interpretation_act.pdf, current to May 16, 2025):
				// "holiday" means (i) Sunday, Christmas Day, Good Friday and Easter Monday, (ii) New Year's Day, Victoria Day, Canada Day, Labour Day, Remembrance Day and Boxing Day,
				// and (iii) a day fixed by the Parliament of Canada or by the Legislature, or appointed by proclamation of the Governor General or the Lieutenant Governor,
				// to be observed (A) as a day of general prayer or mourning, (B) as a day of public rejoicing or thanksgiving, (C) as a day for celebrating the birth of the reigning
				// Sovereign, or (D) as a public holiday
				// the same days in the earlier Interpretation Act (RSPEI 1988, c. I-8, clause 1(w), with Dominion Day for Canada Day - the consolidation current to March 13, 2010,
				// https://web.archive.org/web/20120303193251/http://www.gov.pe.ca/law/statutes/pdf/i-08.pdf), which the Act of 2021 replaced
				// (the same wording as in British Columbia, see Vancouver above)
				//
				// - Islander Day is included, as a day fixed by the Legislature as a public holiday: the Islander Day Act (RSPEI 1988, c. I-10.01) - "the third Monday in February
				//   in each year shall be a public holiday", from 2009, before the Epoch
				// - Thanksgiving Day is a "day of public rejoicing or thanksgiving" appointed by proclamation of the Governor General, as proclaimed in 1957 (see Federal above),
				//   and the Sovereign's birthday is celebrated on Victoria Day (see Federal above)
				// - Victoria Day, Canada Day and Remembrance Day as in the Holidays Act (see Federal above), so Canada Day is July 2 when July 1 is a Sunday
				// - no other holidays are moved: e.g. Christmas Day, Boxing Day and New Year's Day on a weekend stay (a day off in lieu is an employment matter)
				// - National Day for Truth and Reconciliation is not included: since November 17, 2021 it is a "paid holiday" of the Employment Standards Act (clause 1(n)),
				//   which is not a day fixed "to be observed ... as a public holiday", and the federal Act of 2021 (see Federal above) made it a holiday of federal enactments only -
				//   a reading of the definition (unlike British Columbia, whose Act of 2023 made it "a public holiday", see Vancouver above)
				// - September 19, 2022 (the funeral of Queen Elizabeth II) is not included: Cabinet made it a paid holiday of the Employment Standards Act by regulation
				//   (https://www.princeedwardisland.ca/en/news/day-of-mourning-to-be-marked-as-statutory-holiday-on-prince-edward-island), not by proclamation - a reading
				//   of the definition, as for National Day for Truth and Reconciliation; the federal proclamation of that day was not one of this kind (see Federal above)
				// - not included: Natal Day or Gold Cup Parade Day (the first Monday or the third Friday in August, civic holidays)
				// - Charlottetown adds no holidays of its own by law
				//
				// there is no known part: the Government's employment standards pages name the paid holidays, but do not give their dates; if dates published by
				// the Government of Prince Edward Island are found, a known part could be added here, as for Vancouver - contributions welcome
				//
				// to be added later (as a separate calendar): the paid holidays of the Employment Standards Act (with National Day for Truth and Reconciliation and September 19, 2022)

				constexpr auto _IslanderDay = weekday_indexed_holiday{ February / Monday[3] };

				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules_not_moved = annual_holiday_storage{
						&NewYearsDay,
						&_IslanderDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
						&BoxingDay,
					};

					const auto s1 = make_holiday_schedule(period, rules_not_moved);

					// Canada Day moves from a Sunday to July 2, but not from a Saturday (the Holidays Act)
					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &_CanadaDay })
					};
					cal2.substitute(SundayFollowing);

					return s1 | cal2.get_schedule();
				}

			}


			namespace St_Johns // Newfoundland and Labrador (the province, named by its capital and largest city, a tzdata zone - America/St_Johns is the island of Newfoundland;
			                   // most of Labrador keeps the time of America/Goose_Bay or America/Halifax, but the holidays are the same by provincial law)
			{

				// from the Interpretation Act (RSNL 1990, c. I-19), paragraph 27(1)(l) - "holiday" in every Newfoundland and Labrador enactment
				// (https://www.assembly.nl.ca/legislation/sr/statutes/i19.htm, as amended to 2019 c11):
				// "holiday" means (i) every Sunday, (ii) New Year's Day, Good Friday, Victoria Day, Memorial Day or Canada Day, Labour Day, Thanksgiving Day, Remembrance Day,
				// Christmas Day and Boxing Day, (iii) the birthday or the day fixed by proclamation for the celebration of the birth of the reigning Sovereign, (iv) a day appointed
				// by an Act of the Parliament of Canada or by proclamation of the Governor General or of the Lieutenant-Governor for day of a general prayer or mourning or day of
				// public rejoicing or thanksgiving or a public holiday, (v) in a particular municipality, other than the City of St. John's and the Town of Harbour Grace, 1 day
				// in each year, which the council of that municipality may fix as a public holiday, (vi) in the City of St. John's, the day in each year ultimately determined,
				// in the manner prescribed by custom, for the St. John's Annual Regatta, and (vii) in the Town of Harbour Grace, the day ... for the Harbour Grace Annual Regatta
				// 27(1.1) "where a holiday, other than a holiday referenced in subparagraph (1)(l)(i), falls on a Sunday the term "holiday" includes the following day"
				// (both from An Act to Amend the Interpretation Act, SNL 2019, c. 11 - assented to April 2, 2019,
				// https://www.assembly.nl.ca/legislation/sr/annualstatutes/2019/1911.chp.htm)
				//
				// before it (the consolidation on the Wayback Machine, https://web.archive.org/web/20180319004203/http://www.assembly.nl.ca/legislation/sr/statutes/i19.htm,
				// the same as in 2012): "holiday" includes Sunday, New Year's Day, Good Friday, Easter Monday, Victoria Day, the birthday or the day appointed for the celebration
				// of the birth of the reigning Sovereign, Labour Day, Remembrance Day, Armistice Day, Christmas Day, and a day appointed by an Act of the Parliament of Canada
				// or by proclamation of the Governor General or of the Lieutenant-Governor for day of a general prayer or mourning or day of public rejoicing or thanksgiving
				// or a public holiday, and whenever a holiday falls on a Sunday the expression "holiday" includes the following day
				// - so the Act of 2019 removed Easter Monday and added Boxing Day and the Regatta (and named Memorial Day or Canada Day and Thanksgiving Day)
				//
				// - before 2019, Canada Day is included as a day appointed by an Act of the Parliament of Canada as a public holiday (the Holidays Act makes July 1 a "legal holiday",
				//   July 2 when July 1 is a Sunday - see Federal above; as for Remembrance Day in Moncton) and Thanksgiving Day as a day of thanksgiving appointed by proclamation
				//   of the Governor General (as proclaimed in 1957, see Federal above) - a reading of the definition; Armistice Day is Remembrance Day
				// - Victoria Day as in the Holidays Act (see Federal above), which is also the day for the celebration of the birth of the Sovereign;
				//   Memorial Day is July 1 in Newfoundland and Labrador, the same day as Canada Day
				// - a holiday on a Sunday adds the following day (e.g. Canada Day on a Sunday gives July 2, Boxing Day on a Sunday gives December 27), and only the following day:
				//   Christmas Day on a Sunday gives December 26, which is Boxing Day anyway (from 2019); a holiday on a Saturday is not moved
				// - the St. John's Annual Regatta (the Royal St. John's Regatta on Quidi Vidi Lake) is included from 2019, as America/St_Johns is named by the city
				//   (as the Ekka for Australia/Brisbane): the first Wednesday in August, or the next suitable day when the Regatta Committee postpones it for the weather, so the known days
				//   are listed below and the later years are generated on the first Wednesday in August (they can change on the day); before 2019 Regatta Day was a civic holiday of
				//   St. John's, but not a holiday of the Interpretation Act; the municipal days of (v) and the Harbour Grace Regatta of (vii) are not included
				// - not included: National Day for Truth and Reconciliation (a federal holiday only), and the days the Government gives its employees (St. Patrick's Day,
				//   St. George's Day, Discovery Day, Orangemen's Day, in its collective agreements) - they are not in the definition
				// - September 19, 2022 (the funeral of Queen Elizabeth II) is not included: the Government declared it "a day to honour the memory" of the Queen and closed its offices
				//   and schools (https://www.gov.nl.ca/releases/2022/exec/0913n11/), but we found no proclamation of it as a day of mourning or a public holiday
				//   (the federal proclamation of that day was not one of this kind, see Federal above)
				//
				// there is no known part for the provincial days: the Government's calendars are of the holidays of its public service (with the days of its collective agreements),
				// not of the Interpretation Act; if dates published by the Government of Newfoundland and Labrador are found, a known part could be added here, as for Vancouver -
				// contributions welcome
				//
				// to be added later (as separate calendars): the holidays of the Labour Standards Act, of the Shops' Closing Act and of the provincial public service

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - An Act to Amend the Interpretation Act (from 2019: without Easter Monday, with Boxing Day and the Regatta) - assented to April 2, 2019
				//
				// the known part (the Regatta days) has all the years published so far; the later years are generated by the rules of the version

				// the days of the St. John's Annual Regatta (a holiday of the City of St. John's, see above)

				const auto _2019 = schedule::dates
				{
					2019y / August / 7d, // "It's a go for the 201st Royal St. John's Regatta" (VOCM, August 7, 2019, https://vocm.com/?p=9531)
				};

				const auto _2020 = schedule::dates
				{
					2020y / August / 3d, // no Regatta (cancelled for COVID-19): "the holiday ... shall be observed in the year 2020 on Monday, August 3" (the St. John's Regatta Day Holiday,
					                     // 2020 Regulations, NLR 45/20, under the Shops' Closing Act, https://assembly.nl.ca/Legislation/sr/regulations/rc200045.htm) - a reading of (vi)
				};

				const auto _2021 = schedule::dates
				{
					2021y / August / 5d, // postponed from August 4 for high winds, "The 203rd Royal St. John's Regatta is a go today" (VOCM, August 5, 2021, https://vocm.com/?p=140431)
				};

				const auto _2022 = schedule::dates
				{
					2022y / August / 4d, // postponed from August 3 for high winds, the 204th Regatta on Thursday (CBC, https://ca.news.yahoo.com/day-delay-204th-royal-st-080951975.html)
				};

				const auto _2023 = schedule::dates
				{
					2023y / August / 2d, // "It's a go" for the 205th Regatta (NTV, August 2, 2023, https://ntv.ca/?p=205485)
				};

				const auto _2024 = schedule::dates
				{
					2024y / August / 7d, // the 206th Regatta a "go" on August 7, 2024 (CTV, https://prd.ctvnews.ca/canada/article/regatta-a-go-bringing-thousands-to-quidi-vidi-lake-in-st-johns)
				};

				const auto _2025 = schedule::dates
				{
					2025y / July / 30d, // moved to July 30 for the 2025 Canada Games (https://stjohnsregatta.ca/2024/01/15/date-of-2025-royal-st-johns-regatta-rescheduled-to-accommodate-canada-games/),
					                    // the 207th Regatta held that day (https://vocm.com/?p=275690)
				};

				const auto _2026 = schedule::dates
				{
					2026y / August / 5d, // "It's a go! 208th Royal St. John's Regatta is on" (CBC, August 5, 2026, https://ca.news.yahoo.com/208th-royal-st-johns-regatta-082359704.html)
				};

				constexpr auto _July1 = named_holiday{ July / 1d }; // Memorial Day or Canada Day
				constexpr auto _RegattaDay = weekday_indexed_holiday{ August / Wednesday[1] }; // as scheduled - the Regatta Committee can postpone it on the day

				// a holiday on a Sunday includes the following day (only the following day, even when it is a holiday anyway)
				static auto _make_with_following_days(util::years_period period, annual_holiday_storage rules) -> schedule
				{
					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules)
					};
					cal.add_substitutes(SundayFollowing); // the rules do not have two holidays on following days, so this is the following day

					return cal.get_schedule();
				}

				// 0 - before the Act of 2019
				static auto _make_generated_schedule_0(util::years_period period) -> schedule
				{
					return _make_with_following_days(period, annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&EasterMonday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_July1, // Canada Day (the Holidays Act)
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay, // also Armistice Day
						&ChristmasDay,
					});
				}

				// 1 - the Act of 2019 (without the Regatta)
				static auto _make_generated_schedule_1(util::years_period period) -> schedule
				{
					// Boxing Day on its own: Christmas Day on a Sunday gives December 26 (Boxing Day anyway), not December 27
					return _make_with_following_days(period, annual_holiday_storage{
						&NewYearsDay,
						&GoodFriday,
						&_VictoriaDay, // also the Sovereign's birthday
						&_July1, // Memorial Day or Canada Day
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
					}) | _make_with_following_days(period, annual_holiday_storage{ &BoxingDay });
				}

				// the Regatta on the day it is scheduled (a Wednesday, so never moved from a Sunday)
				static auto _make_generated_regatta_schedule(util::years_period period) -> schedule
				{
					return make_holiday_schedule(period, annual_holiday_storage{ &_RegattaDay });
				}

				static auto _make_known_regatta_schedule() -> schedule
				{
					return make_known_schedule({
						_2019, _2020, _2021, _2022, _2023, _2024, _2025, _2026,
					});
				}

			}



			auto make_Canada_calendar_versions() -> calendar_versions // should it be called National? (like in https://www.bankofcanada.ca/press/upcoming-events/bank-of-canada-holiday-schedule/)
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
			auto make_Toronto_calendar_versions() -> calendar_versions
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
			auto make_Montreal_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Montreal::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// British Columbia law (see Vancouver above), from 2012
			auto make_Vancouver_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Vancouver::_make_known_schedule_0() + Vancouver::_make_generated_schedule_0(years_period{ 2013y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Vancouver::_make_known_schedule_1() + Vancouver::_make_generated_schedule_1(years_period{ 2014y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Vancouver::_make_known_schedule_2() + Vancouver::_make_generated_schedule_2(years_period{ 2020y, until }) };
				auto cal3 = calendar{ SaturdaySundayWeekend, Vancouver::_make_known_schedule_3() + Vancouver::_make_generated_schedule_3(years_period{ 2028y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2012y / May / 31d, std::move(cal1) }, // the Family Day Act assented to
					{ 2018y / February / 9d, std::move(cal2) }, // Family Day on the third Monday of February from 2019 announced
					{ 2023y / February / 16d, std::move(cal3) }, // the National Day for Truth and Reconciliation Act passed
				};
			}


			// Alberta law (see Edmonton above), from 2012
			auto make_Edmonton_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Edmonton::_make_generated_schedule(years_period{ Epoch.get_from().year(), 2013y }) +
					Edmonton::_make_known_schedule() +
					Edmonton::_make_generated_schedule(years_period{ 2029y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// Manitoba law (see Winnipeg above), from 2012
			auto make_Winnipeg_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				const auto from = Epoch.get_from().year();
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Winnipeg::_make_generated_schedule_0(years_period{ from, 2012y }) +
					Winnipeg::_make_known_schedule_0() +
					Winnipeg::_make_generated_schedule_0(years_period{ 2024y, until })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Winnipeg::_make_generated_schedule_0(years_period{ from, 2012y }) +
					Winnipeg::_make_known_schedule_1() +
					Winnipeg::_make_generated_schedule_1(years_period{ 2028y, until })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2023y / December / 7d, std::move(cal1) }, // the Orange Shirt Day Act assented to
				};
			}


			// New Brunswick law (see Moncton above), from 2012
			// (there are no known dates, so each version has the rules of its time for all the years, the earlier rules for the years before a change)
			auto make_Moncton_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				const auto from = Epoch.get_from().year();
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Moncton::_make_generated_schedule_0(years_period{ from, until })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Moncton::_make_generated_schedule_0(years_period{ from, 2017y }) +
					Moncton::_make_generated_schedule_1(years_period{ 2018y, until })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2017y / May / 5d, std::move(cal1) }, // An Act Respecting Family Day assented to
				};
			}


			// Saskatchewan law (see Regina above), from 2012
			auto make_Regina_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Regina::_make_known_schedule() +
					Regina::_make_generated_schedule(years_period{ 2028y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// Nova Scotia law (see Halifax above), from 2012
			auto make_Halifax_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Halifax::_make_known_schedule_0() +
					Halifax::_make_generated_schedule_0(years_period{ 2015y, until })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Halifax::_make_known_schedule_1() +
					Halifax::_make_generated_schedule_1(years_period{ 2029y, until })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2013y / December / 12d, std::move(cal1) }, // the February Holiday Act assented to
				};
			}


			// Prince Edward Island law (see Charlottetown above), from 2012
			// (there are no known dates, so the version has the rules for all the years)
			auto make_Charlottetown_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Charlottetown::_make_generated_schedule(years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}


			// Newfoundland and Labrador law, with the St. John's Regatta (see St_Johns above), from 2012
			// (there are no known dates for the provincial days, so each version has the rules of its time for them, the earlier rules for the years before a change)
			auto make_St_Johns_calendar_versions() -> calendar_versions
			{
				using util::years_period;

				const auto from = Epoch.get_from().year();
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					St_Johns::_make_generated_schedule_0(years_period{ from, until })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					(
						St_Johns::_make_generated_schedule_0(years_period{ from, 2018y }) +
						St_Johns::_make_generated_schedule_1(years_period{ 2019y, until })
					) | (
						St_Johns::_make_known_regatta_schedule() +
						St_Johns::_make_generated_regatta_schedule(years_period{ 2027y, until })
					)
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2019y / April / 2d, std::move(cal1) }, // An Act to Amend the Interpretation Act assented to
				};
			}

		}

	}

}
