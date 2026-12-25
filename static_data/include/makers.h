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

#include <calendar_versions.h>

#include <calendar.h>
#include <schedule.h>

#include <cassert>
#include <chrono>
#include <initializer_list>
#include <utility>


namespace gregorian
{

	namespace static_data // should these functions to be internal function only?
	{

		// calendar names, the namespaces and make_..._calendar_versions functions below and the file names follow the naming conventions in static_data.h

		// exposed for testing purposes only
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



		// the sources of the data are in the .cpp file of each country

		namespace UK
		{

			[[nodiscard]] auto make_England_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Wales_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Scotland_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Northern_Ireland_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_MPC_calendar_versions() -> _calendar_versions;

		}

		namespace EU
		{

			[[nodiscard]] auto make_T2_calendar_versions() -> _calendar_versions;

		}

		namespace Switzerland
		{

			[[nodiscard]] auto make_Zurich_calendar_versions() -> _calendar_versions;

		}

		namespace Poland
		{

			[[nodiscard]] auto make_Warsaw_calendar_versions() -> _calendar_versions;

		}

		namespace Sweden
		{

			[[nodiscard]] auto make_Stockholm_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Riksbank_calendar_versions() -> _calendar_versions;

		}

		namespace Norway
		{

			[[nodiscard]] auto make_Oslo_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Norges_Bank_calendar_versions() -> _calendar_versions;

		}

		namespace USA
		{

			[[nodiscard]] auto make_Federal_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Washington_DC_Federal_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_FRBNY_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_New_York_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_SIFMA_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_NFP_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_SOFR_calendar_versions() -> _calendar_versions;

		}

		namespace Canada
		{

			[[nodiscard]] auto make_Federal_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Toronto_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Montreal_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_IIAC_calendar_versions() -> _calendar_versions;

		}

		namespace Brazil
		{

			[[nodiscard]] auto make_ANBIMA_calendar_versions() -> _calendar_versions;

		}

		namespace Mexico
		{

			[[nodiscard]] auto make_CNBV_calendar_versions() -> _calendar_versions;

		}

		namespace Japan
		{

			[[nodiscard]] auto make_Tokyo_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_BOJ_calendar_versions() -> _calendar_versions;

		}

		namespace Israel
		{

			[[nodiscard]] auto make_SHIR_calendar_versions() -> _calendar_versions;

		}

		namespace South_Africa
		{

			[[nodiscard]] auto make_Johannesburg_calendar_versions() -> _calendar_versions;

		}

		namespace Australia
		{

			[[nodiscard]] auto make_Sydney_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_NSW_Bank_Holiday_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Melbourne_calendar_versions() -> _calendar_versions;

		}

		namespace New_Zealand
		{

			[[nodiscard]] auto make_National_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Wellington_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_Auckland_calendar_versions() -> _calendar_versions;
			[[nodiscard]] auto make_OCR_calendar_versions() -> _calendar_versions;

		}

	}

}
