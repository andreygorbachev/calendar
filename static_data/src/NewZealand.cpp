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
#include <weekend.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		// New Zealand (national public holidays)
		//
		// from https://www.employment.govt.nz/leave-and-holidays/public-holidays/public-holidays-and-anniversary-dates
		// "The Holidays Act 2003 lists the public holidays but generally does not set their dates",
		// some are set by their own Acts: Waitangi Day Act 1976, ANZAC Day Act 1966, Sovereign's Birthday Observance Act 1952
		// and Te Kahui o Matariki Public Holiday Act 2022
		//
		// regional anniversary days are not national holidays ("observed locally by custom and practice" and "generally prescribed by regional or city councils"),
		// so they are not included here - to be added later as separate calendars for Pacific/Auckland and Pacific/Wellington
		// (other anniversary days: Nelson, Taranaki, Otago, Southland, South Canterbury, Hawke's Bay, Canterbury, Marlborough, Westland and Chatham Islands)

		auto make_New_Zealand_calendar_versions() -> _calendar_versions
		{
			// empty to start with (known dates and rules to be added)
			auto cal = calendar{
				SaturdaySundayWeekend,
				schedule{
					Epoch,
					{}
				}
			};

			return {
				{ cal.get_schedule().get_period().get_from(), std::move(cal) },
			};
		}

	}

}
