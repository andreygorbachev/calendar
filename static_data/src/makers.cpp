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

#include "makers.h"

#include <calendar.h>
#include <period.h>

#include <string>
#include <string_view>
#include <stdexcept>
#include <chrono>
#include <cassert>
#include <iterator>

using namespace std;
using namespace std::chrono;
using namespace std::ranges;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		// removes the calendar versions which are equal to the previous version (e.g. an announcement which confirms what was already there),
		// as locate_calendar gives the same answer for any as of date without them
		// (the make_..._calendar_versions functions still have all the versions explicitly, so it is clear from the code when what was known;
		// later we might keep all the versions and share the storage of the equal calendars instead)
		static void _remove_duplicate_versions(_calendar_versions& versions)
		{
			for (auto it = versions.begin(); it != versions.end();)
			{
				if (it != versions.begin() && std::prev(it)->second == it->second)
					it = versions.erase(it);
				else
					++it;
			}
		}

		static auto _make_calendar_registry() -> _calendar_registry
		{
			// at the moment we create all calendars (needed or not), which might or might not be what we want
			// this could be changed to lazy creation if needed, but we'll have to deal with synchronization then
			auto registry = _calendar_registry{
				{ "Europe/London", UK::make_England_calendar_versions() }, // from UK, only London is in tzdata
				{ "Europe/Cardiff", UK::make_Wales_calendar_versions() },
                { "Europe/Edinburgh", UK::make_Scotland_calendar_versions() },
				{ "Europe/Belfast", UK::make_Northern_Ireland_calendar_versions() },
				{ "Europe/MPC", UK::make_MPC_calendar_versions() }, // or should it be Europe/UK/MPC? or should it be in etcetera?
				// or should financial calendars be in the fin-calendar project?

				{ "Europe/T2", EU::make_T2_calendar_versions() }, // or should it be Europe/EU/TARGET2? or should it be in etcetera?

				{ "Europe/Zurich", Switzerland::make_Zurich_calendar_versions() },

				{ "Europe/Warsaw", Poland::make_Warsaw_calendar_versions() },

				{ "Europe/Stockholm", Sweden::make_Stockholm_calendar_versions() }, // Swedish public holidays by law (Lag (1989:253) om allmänna helgdagar), from 2012 - the country named by its capital
				{ "Europe/Riksbank", Sweden::make_Riksbank_calendar_versions() }, // the Riksbank's banking days (Stockholm and Midsummer Eve, Christmas Eve and New Year's Eve): SWESTR publication - a financial calendar, might move to fin-calendar

				{ "Europe/Oslo", Norway::make_Oslo_calendar_versions() }, // Norwegian public holidays by law (helligdagsfredloven and the Act on 1 and 17 May), from 2012 - the country named by its capital
				{ "Europe/Norges_Bank", Norway::make_Norges_Bank_calendar_versions() }, // Norges Bank's settlement days (Oslo and Christmas Eve): Nowa publication - a financial calendar, might move to fin-calendar

				{ "America/USA", USA::make_Federal_calendar_versions() },
				{ "America/New_York", USA::make_New_York_calendar_versions() }, // New York (State) public holidays from General Construction Law section 24 (a state named by its city, as for Australia, consistent with tzdata)
				{ "America/FRBNY", USA::make_FRBNY_calendar_versions() }, // Federal Reserve Bank of New York business days (FpML NYFD): EFFR and OBFR publication, and so far ISDA New York City Business Days (FpML USNY) for SOFR swap payments - a financial calendar, might move to fin-calendar (see USA.cpp)
				// to be added later (probably in fin-calendar): NYSE (FpML NYSE)
				{ "America/Washington", USA::make_Washington_DC_Federal_calendar_versions() }, // not a city, but federal holidays // wrong name?
				{ "America/SIFMA", USA::make_SIFMA_calendar_versions() }, // or should it be America/USA/SIFMA? or should it be in etcetera?
				{ "America/NFP", USA::make_NFP_calendar_versions() }, // or should it be America/USA/NFP? or should it be in etcetera? Does it need a better name than NFP (also remember that these are release dates)?
				{ "America/SOFR", USA::make_SOFR_calendar_versions() }, // or should it be America/USA/SOFR? or should it be in etcetera?

				{ "America/Canada", Canada::make_Federal_calendar_versions() }, // federal holidays by law (the Interpretation Act), from 2012 - the counterpart of America/USA
				{ "America/Toronto", Canada::make_Toronto_calendar_versions() }, // Ontario holidays by law (the Legislation Act, 2006), from 2012 - the province named by its capital (Toronto adds no holidays of its own by law)
				{ "America/Montreal", Canada::make_Montreal_calendar_versions() }, // Quebec holidays by law (the Interpretation Act, CQLR c. I-16), from 2012 - the province named by its largest city (America/Montreal is a link to America/Toronto in tzdata)
				{ "America/IIAC", Canada::make_IIAC_calendar_versions() }, // IIAC (from 2026 CFFiM) recommended closings of the domestic bond and money markets (the Toronto banking days, which CORRA follows), from 2012 - the SIFMA counterpart, might move to fin-calendar

				{ "America/ANBIMA", Brazil::make_ANBIMA_calendar_versions() }, // or should it be America/Brazil/ANBIMA? or should it be in etcetera?

				{ "America/CNBV", Mexico::make_CNBV_calendar_versions() }, // or should it be America/Mexico/CNBV? or should it be in etcetera?

				{ "Asia/Tokyo", Japan::make_Tokyo_calendar_versions() },

				{ "Asia/BOJ", Japan::make_BOJ_calendar_versions() }, // Bank of Japan business days (the national holidays and 31 December to 3 January): TONA publication - a financial calendar, might move to fin-calendar

				{ "Asia/SHIR", Israel::make_SHIR_calendar_versions() }, // is this a correct name?

				{ "Africa/Johannesburg", South_Africa::make_Johannesburg_calendar_versions() },

				{ "Australia/Sydney", Australia::make_Sydney_calendar_versions() }, // Australia/NSW is a link to Australia/Sydney in tzdata
				{ "Australia/NSWBankHoliday", Australia::make_NSW_Bank_Holiday_calendar_versions() }, // only NSW Bank Holidays (not public holidays) - to be combined with Australia/Sydney
				// (does not follow the naming rules in static_data.h: NSW_Bank_Holiday would be longer than 14 characters; it is a financial calendar, so to be renamed when it moves to fin-calendar)
				{ "Australia/Melbourne", Australia::make_Melbourne_calendar_versions() }, // Australia/Victoria is a link to Australia/Melbourne in tzdata
				// to be added later: Australia/Brisbane, Australia/Adelaide, Australia/Perth, Australia/Hobart, Australia/Darwin and Canberra (Australia/Canberra is a link to Australia/Sydney in tzdata, but ACT has its own holidays)

				{ "Pacific/New_Zealand", New_Zealand::make_National_calendar_versions() }, // national public holidays, not a tzdata zone (NZ is a link to Pacific/Auckland in tzdata)
				{ "Pacific/Wellington", New_Zealand::make_Wellington_calendar_versions() }, // national public holidays and Wellington Anniversary Day, not a tzdata zone
				{ "Pacific/Auckland", New_Zealand::make_Auckland_calendar_versions() }, // national public holidays and Auckland Anniversary Day
				{ "Pacific/OCR", New_Zealand::make_OCR_calendar_versions() }, // OCR Compound Index publication days, not a tzdata zone
				// to be added later: the other regions with their own anniversary days: Nelson, Taranaki, Otago, Southland, South Canterbury, Hawke's Bay, Canterbury, Marlborough, Westland
				// and Chatham Islands (Pacific/Chatham in tzdata, the only other New Zealand zone; the others are not tzdata zones)
			};

			for (auto& [tz_name, versions] : registry)
				_remove_duplicate_versions(versions);

			return registry;
		}

		auto _get_calendar_registry() -> const _calendar_registry&
		{
			static const auto r = _make_calendar_registry(); // ideally all this will be generated at compile time
			return r;
		}


		static auto _locate_calendar_versions(string_view tz_name) -> const _calendar_versions&
		{
			const auto& reg = _get_calendar_registry();

			const auto it = reg.find(tz_name);
			if (it != reg.cend())
				return it->second;
			else
				throw runtime_error{ "calendar "s + string{ tz_name } + " could not be located"s };
		}

		auto locate_calendar(string_view tz_name, year_month_day as_of_date) -> const calendar& // should it be in static_data.cpp?
		{
			const auto& cal_versions = _locate_calendar_versions(tz_name);
			assert(!cal_versions.empty());

			const auto earliest_as_of_date = cal_versions.cbegin()->first;
			if (as_of_date >= earliest_as_of_date)
			{
				const auto cal_iter = std::prev(cal_versions.upper_bound(as_of_date));

				return cal_iter->second;
			}
			else
				throw runtime_error{ "calendar's version as of date "s + string{ tz_name } + " could not be located"s };
		}

		// not 100% sure about following tz-data, but it seems to be ok for now
		// (not sure if continent is important to calendars)

		// we'll probably end up with a separate data file like tz-data (maybe in a similar format)
		// or an sqlite database

		// #embed could also be considered, at least for the known dates

	}

}
