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

#pragma once

#include <calendar.h>
#include <schedule.h>

#include <cassert>
#include <chrono>
#include <initializer_list>
#include <utility>
#include <map> // for _get_calendar_registry only
#include <string_view> // for _get_calendar_registry only


namespace gregorian
{

	namespace static_data // should these functions to be internal function only?
	{

		// calendar names, the namespaces and make_..._calendar_versions functions below and the file names follow the naming conventions in static_data.h

		using _calendar_versions = std::map<std::chrono::year_month_day, calendar>;
		// ToDo: optimise for storage - the versions of a calendar mostly overlap (the same known parts for the earlier years and usually the same generated part,
		// e.g. 2028 to 2112 for all the recent versions of Australia/Melbourne), but each version stores a full copy of its schedule and its cache
		// (a flag for every day of the period); the common parts could be shared between the versions instead
		// (this would not change the make_..._calendar_versions functions or locate_calendar - see also _remove_duplicate_versions in makers.cpp,
		// which only removes the versions equal to the previous version)

		// below are exposed for testing purposes only
		using _calendar_registry = std::map<std::string_view, _calendar_versions>;
		// should it be string rather than string_view?
		// is map a correct data structure for this?

		auto _get_calendar_registry() -> const _calendar_registry&;


		// a known schedule from a list of dates per year (like a wall calendar for each year),
		// for the period from the beginning of the first year to the end of the last one
		[[nodiscard]] inline auto _make_known_schedule(
			std::initializer_list<schedule::dates> years
		) -> schedule
		{
			auto holidays = schedule::dates{};
			for (const auto& y : years)
			{
				assert(!y.empty());
				assert(_make_from(y).year() == _make_until(y).year()); // all the dates are in the same year
				assert(holidays.empty() || _make_from(y).year() == _make_until(holidays).year() + std::chrono::years{ 1 }); // the years follow each other

				holidays.insert(y.cbegin(), y.cend());
			}

			return schedule{ std::move(holidays) }; // the period is made from the dates
		}



		namespace UK
		{

			// from https://www.gov.uk/bank-holidays

			[[nodiscard]] auto make_England_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_Wales_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_Scotland_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_Northern_Ireland_calendar_versions() -> _calendar_versions;

			// from: https://www.bankofengland.co.uk/monetary-policy/upcoming-mpc-dates

			[[nodiscard]] auto make_MPC_calendar_versions() -> _calendar_versions; // should this go to the fin-calendar?
			// does not correspond to Epoch

		}


		namespace EU
		{

			// from https://www.ecb.europa.eu/paym/target/t2/html/index.en.html

			[[nodiscard]] auto make_T2_calendar_versions() -> _calendar_versions; // example of a calendar which did not exist in 2000 // should this go to the fin-calendar?

		}


		namespace Switzerland
		{

			// from https://www.six-group.com/en/market-data/news-tools/trading-currency-holiday-calendar.html#/
			// (could be incorrect as it lists ChristmasEve and NewYearsEve as holidays, which might be exchange holidays, but not Zurich holidays)

			[[nodiscard]] auto make_Zurich_calendar_versions() -> _calendar_versions;

		}


		namespace Poland
		{

			// from Ustawa z dnia 18 stycznia 1951 r. o dniach wolnych od pracy (the Act of 18 January 1951 on days off work) - https://eli.gov.pl/eli/DU/2020/1920/ogl
			// and its amendments, see Poland.cpp

			[[nodiscard]] auto make_Warsaw_calendar_versions() -> _calendar_versions;

		}


		namespace Sweden
		{

			// from https://www.riksdagen.se/sv/dokument-och-lagar/dokument/svensk-forfattningssamling/lag-1989253-om-allmanna-helgdagar_sfs-1989-253/ (Lag (1989:253) om allmänna helgdagar, sections 1 and 2)

			[[nodiscard]] auto make_Stockholm_calendar_versions() -> _calendar_versions;

			// from https://www.riksbank.se/globalassets/media/rix/svenska/2025/bilaga-h1-definitioner---gallande-fran-9-april.pdf (the definition of « Bankdag ») - might move to fin-calendar

			[[nodiscard]] auto make_Riksbank_calendar_versions() -> _calendar_versions;

		}


		namespace Norway
		{

			// from https://lovdata.no/dokument/NL/lov/1995-02-24-12 (Lov om helligdager og helligdagsfred, section 2) and https://lovdata.no/dokument/NL/lov/1947-04-26-1 (Lov om 1 og 17 mai som høgtidsdager)

			[[nodiscard]] auto make_Oslo_calendar_versions() -> _calendar_versions;

			// from https://www.norges-bank.no/en/topics/Norges-Banks-settlement-system/Settlement-days/ - might move to fin-calendar

			[[nodiscard]] auto make_Norges_Bank_calendar_versions() -> _calendar_versions;

		}


		namespace USA
		{

			// from https://www.opm.gov/policy-data-oversight/pay-leave/federal-holidays/

			[[nodiscard]] auto make_Federal_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_Washington_DC_Federal_calendar_versions() -> _calendar_versions;

			// from https://www.newyorkfed.org/aboutthefed/holiday_schedule (Federal Reserve Bank of New York business days, used for EFFR and OBFR publication)

			[[nodiscard]] auto make_FRBNY_calendar_versions() -> _calendar_versions; // should this go to the fin-calendar?

			// from https://www.nysenate.gov/legislation/laws/GCN/24 (New York (State) public holidays)

			[[nodiscard]] auto make_New_York_calendar_versions() -> _calendar_versions;

			// from https://www.federalreserve.gov/monetarypolicy/fomccalendars.htm

			// add FOMC calendar

			// from https://www.sifma.org/resources/guides-playbooks/holiday-schedule

			[[nodiscard]] auto make_SIFMA_calendar_versions() -> _calendar_versions;
			// is it the same as US Government Securities?
			// also has something for UK and Japan (US securities trading in UK and Japan)

			// from https://www.bls.gov/schedule/news_release/empsit.htm

			[[nodiscard]] auto make_NFP_calendar_versions() -> _calendar_versions;

			// from

			[[nodiscard]] auto make_SOFR_calendar_versions() -> _calendar_versions;

		}


		namespace Canada
		{

			// from https://laws-lois.justice.gc.ca/eng/acts/I-21/section-35.html (Interpretation Act, the definition of "holiday")

			[[nodiscard]] auto make_Federal_calendar_versions() -> _calendar_versions; // should it be called National? (like in https://www.bankofcanada.ca/press/upcoming-events/bank-of-canada-holiday-schedule/)

			// from https://www.ontario.ca/laws/statute/06l21 (Legislation Act, 2006, section 88)

			[[nodiscard]] auto make_Toronto_calendar_versions() -> _calendar_versions;

			// from https://www.legisquebec.gouv.qc.ca/en/document/cs/I-16 (Interpretation Act, section 61, paragraph 23)

			[[nodiscard]] auto make_Montreal_calendar_versions() -> _calendar_versions;

			// from https://cffim-fcmfi.ca/market-closure-schedule/ (until 2025 https://iiac.ca/market-closure-schedule/) - might move to fin-calendar

			[[nodiscard]] auto make_IIAC_calendar_versions() -> _calendar_versions;

		}


		namespace Brazil
		{

			// from https://www.anbima.com.br/feriados/arqs/feriados_nacionais.xls

			[[nodiscard]] auto make_ANBIMA_calendar_versions() -> _calendar_versions; // should this go to the fin-calendar?

		}


		namespace Mexico
		{

			// from https://www.gob.mx/cnbv/acciones-y-programas/calendario-cnbv

			[[nodiscard]] auto make_CNBV_calendar_versions() -> _calendar_versions; // should this go to the fin-calendar?

		}


		namespace Japan
		{

			// the national holidays, from the Act on National Holidays (Act No. 178 of 1948)
			// and the Cabinet Office list, https://www8.cao.go.jp/chosei/shukujitsu/gaiyou.html (the known dates - see Japan.cpp)

			[[nodiscard]] auto make_Tokyo_calendar_versions() -> _calendar_versions;

			// from https://www.boj.or.jp/about/boj_law/ghousyo.htm (Statement of Business Procedures, Article 4) - might move to fin-calendar

			[[nodiscard]] auto make_BOJ_calendar_versions() -> _calendar_versions;

		}


		namespace Israel
		{

			// from https://www.boi.org.il/media/egfjmggc/dates-when-shir-will-not-be-published.pdf

			[[nodiscard]] auto make_SHIR_calendar_versions() -> _calendar_versions;

		}


		namespace South_Africa
		{

			// from the Public Holidays Act, 1994 (Act 36 of 1994) - https://www.gov.za/documents/public-holidays-act
			// and the days declared by the President under its section 2A (added by Act 48 of 1995 - https://www.gov.za/documents/public-holidays-amendment-act),
			// see South_Africa.cpp for each of them
			// (the dates are also listed, for convenience, on https://www.gov.za/about-sa/public-holidays)

			[[nodiscard]] auto make_Johannesburg_calendar_versions() -> _calendar_versions;

		}


		namespace Australia
		{

			// from https://www.nsw.gov.au/about-nsw/public-holidays
			// (Bank Holiday - first Monday in August - is from Part 3A of the Retail Trading Act 2008, not a public holiday, so not included)
			// (history from https://data.nsw.gov.au/data/dataset/nsw-2-school-and-public-holidays)

			[[nodiscard]] auto make_Sydney_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_NSW_Bank_Holiday_calendar_versions() -> _calendar_versions;

			// from https://business.vic.gov.au/business-information/public-holidays

			[[nodiscard]] auto make_Melbourne_calendar_versions() -> _calendar_versions;

			// other Australian states and territories to be added later (see Australia.cpp)

		}

		namespace New_Zealand
		{

			// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates

			[[nodiscard]] auto make_National_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_Wellington_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_Auckland_calendar_versions() -> _calendar_versions;

			[[nodiscard]] auto make_OCR_calendar_versions() -> _calendar_versions;

		}

	}

}
