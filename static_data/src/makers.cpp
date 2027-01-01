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

#include <string_view>
#include <chrono>
#include <map>

using namespace std;
using namespace std::chrono;
using namespace std::ranges;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		using _registry::calendar_registry;
		using _registry::make_once;


		static auto _make_calendar_registry() -> calendar_registry
		{
			// each calendar is made when it is first used (make_once, see calendar_versions.h), not all of them up front
			//
			// only the calendars of places by law are here (countries, states, cities), not the financial ones (e.g. of a central bank, a market or a benchmark)
			auto registry = calendar_registry{
				{ "Europe/London", &make_once<UK::make_London_calendar_versions> }, // bank holidays in England (from UK, only London is in tzdata)
				{ "Europe/Cardiff", &make_once<UK::make_Cardiff_calendar_versions> }, // bank holidays in Wales (the same as in England)
                { "Europe/Edinburgh", &make_once<UK::make_Edinburgh_calendar_versions> }, // bank holidays in Scotland
				{ "Europe/Belfast", &make_once<UK::make_Belfast_calendar_versions> }, // bank holidays in Northern Ireland

				{ "Europe/Zurich", &make_once<Switzerland::make_Zurich_calendar_versions> }, // public holidays of the canton of Zurich by law (Ruhetags- und Ladenöffnungsgesetz), from 2012 - the canton named by its capital

				{ "Europe/Warsaw", &make_once<Poland::make_Warsaw_calendar_versions> },

				{ "Europe/Stockholm", &make_once<Sweden::make_Stockholm_calendar_versions> }, // Swedish public holidays by law (Lag (1989:253) om allmänna helgdagar), from 2012 - the country named by its capital

				{ "Europe/Oslo", &make_once<Norway::make_Oslo_calendar_versions> }, // Norwegian public holidays by law (helligdagsfredloven and the Act on 1 and 17 May), from 2012 - the country named by its capital

				{ "Europe/Paris", &make_once<France::make_Paris_calendar_versions> }, // French public holidays by law (Code du travail, article L3133-1), from 2006 (the known dates) - the country named by its capital

				{ "Europe/Amsterdam", &make_once<Netherlands::make_Amsterdam_calendar_versions> }, // Dutch public holidays by law (Algemene termijnenwet, article 3), from 2012 - the country named by its capital

				{ "America/USA", &make_once<USA::make_USA_calendar_versions> }, // federal holidays by law (5 U.S.C. 6103)
				{ "America/New_York", &make_once<USA::make_New_York_calendar_versions> }, // New York (State) public holidays from General Construction Law section 24 (a state named by its city, as for Australia, consistent with tzdata)
				{ "America/Washington", &make_once<USA::make_Washington_calendar_versions> }, // District of Columbia public holidays by law (D.C. Code section 28-2701), including Emancipation Day and Inauguration Day

				{ "America/Canada", &make_once<Canada::make_Canada_calendar_versions> }, // federal holidays by law (the Interpretation Act), from 2012 - the counterpart of America/USA
				{ "America/Toronto", &make_once<Canada::make_Toronto_calendar_versions> }, // Ontario holidays by law (the Legislation Act, 2006), from 2012 - the province named by its capital (Toronto adds no holidays of its own by law)
				{ "America/Montreal", &make_once<Canada::make_Montreal_calendar_versions> }, // Quebec holidays by law (the Interpretation Act, CQLR c. I-16), from 2012 - the province named by its largest city (America/Montreal is a link to America/Toronto in tzdata)
				{ "America/Vancouver", &make_once<Canada::make_Vancouver_calendar_versions> }, // British Columbia holidays by law (the Interpretation Act, RSBC 1996 c. 238), from 2012 - the province named by its largest city (tzdata names zones by the most populous location, Victoria is the capital)
				{ "America/Edmonton", &make_once<Canada::make_Edmonton_calendar_versions> }, // Alberta holidays by law (the Interpretation Act, RSA 2000 c. I-8), from 2012 - the province named by its capital (Calgary, the largest city, has no tzdata name)
				{ "America/Winnipeg", &make_once<Canada::make_Winnipeg_calendar_versions> }, // Manitoba holidays by law (the Interpretation Act, C.C.S.M. c. I80), from 2012 - the province named by its capital and largest city
				{ "America/Moncton", &make_once<Canada::make_Moncton_calendar_versions> }, // New Brunswick holidays by law (the Interpretation Act, RSNB 1973 c. I-13), from 2012 - the province named by its largest city (Fredericton is the capital)
				{ "America/Regina", &make_once<Canada::make_Regina_calendar_versions> }, // Saskatchewan holidays by law (The Interpretation Act, 1995, SS 1995 c. I-11.2), from 2012 - the province named by its capital (Saskatoon, the largest city, has no tzdata name)
				{ "America/Halifax", &make_once<Canada::make_Halifax_calendar_versions> }, // Nova Scotia holidays by law (the Interpretation Act, R.S.N.S. 1989 c. 235), from 2012 - the province named by its capital and largest city
				{ "America/Charlottetown", &make_once<Canada::make_Charlottetown_calendar_versions> }, // Prince Edward Island holidays by law (the Interpretation Act, RSPEI 1988 c. I-8.1), from 2012 - the province named by its capital and largest city (a name beyond tzdata, the Island keeps the time of America/Halifax)
				{ "America/St_Johns", &make_once<Canada::make_St_Johns_calendar_versions> }, // Newfoundland and Labrador holidays by law (the Interpretation Act, RSNL 1990 c. I-19), with the St. John's Regatta, from 2012 - the province named by its capital and largest city

				{ "Asia/Tokyo", &make_once<Japan::make_Tokyo_calendar_versions> },

				{ "Africa/Johannesburg", &make_once<South_Africa::make_Johannesburg_calendar_versions> },

				{ "Australia/Sydney", &make_once<Australia::make_Sydney_calendar_versions> }, // Australia/NSW is a link to Australia/Sydney in tzdata
				{ "Australia/Melbourne", &make_once<Australia::make_Melbourne_calendar_versions> }, // Australia/Victoria is a link to Australia/Melbourne in tzdata
				{ "Australia/Brisbane", &make_once<Australia::make_Brisbane_calendar_versions> }, // Queensland, with the show holiday of the Brisbane area (the Ekka) - Australia/Queensland is a link to Australia/Brisbane in tzdata
				{ "Australia/Adelaide", &make_once<Australia::make_Adelaide_calendar_versions> }, // South Australia - Australia/South is a link to Australia/Adelaide in tzdata
				{ "Australia/Perth", &make_once<Australia::make_Perth_calendar_versions> }, // Western Australia (except for some regional areas) - Australia/West is a link to Australia/Perth in tzdata
				{ "Australia/Canberra", &make_once<Australia::make_Canberra_calendar_versions> }, // Australian Capital Territory - Australia/Canberra and Australia/ACT are links to Australia/Sydney in tzdata, but the Territory has its own holidays
				{ "Australia/Darwin", &make_once<Australia::make_Darwin_calendar_versions> }, // Northern Territory (Darwin, with its show day) - Australia/North is a link to Australia/Darwin in tzdata
				{ "Australia/Hobart", &make_once<Australia::make_Hobart_calendar_versions> }, // Tasmania (Hobart, with its Regatta and Show) - Australia/Tasmania is a link to Australia/Hobart in tzdata

				{ "Pacific/New_Zealand", &make_once<New_Zealand::make_New_Zealand_calendar_versions> }, // national public holidays, not a tzdata zone (NZ is a link to Pacific/Auckland in tzdata)
				{ "Pacific/Wellington", &make_once<New_Zealand::make_Wellington_calendar_versions> }, // national public holidays and Wellington Anniversary Day, not a tzdata zone
				{ "Pacific/Auckland", &make_once<New_Zealand::make_Auckland_calendar_versions> }, // national public holidays and Auckland Anniversary Day
				// to be added later: the other regions with their own anniversary days: Nelson, Taranaki, Otago, Southland, South Canterbury, Hawke's Bay, Canterbury, Marlborough, Westland
				// and Chatham Islands (Pacific/Chatham in tzdata, the only other New Zealand zone; the others are not tzdata zones)
			};

			return registry;
		}

		static auto _get_calendar_registry() -> const calendar_registry&
		{
			static const auto r = _make_calendar_registry(); // ideally all this will be generated at compile time
			return r;
		}


		auto locate_calendar(string_view tz_name, year_month_day as_of_date) -> const calendar& // should it be in static_data.cpp?
		{
			return _registry::locate_calendar(_get_calendar_registry(), tz_name, as_of_date);
		}

		auto _locate_calendar_versions(string_view tz_name) -> const std::map<year_month_day, calendar>&
		{
			return _registry::locate_calendar_versions(_get_calendar_registry(), tz_name);
		}

		// not 100% sure about following tz-data, but it seems to be ok for now
		// (not sure if continent is important to calendars)

		// we'll probably end up with a separate data file like tz-data (maybe in a similar format)
		// or an sqlite database

		// #embed could also be considered, at least for the known dates

	}

}
