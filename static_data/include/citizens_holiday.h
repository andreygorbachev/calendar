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

#include <schedule.h>

#include <chrono>
#include <utility>
#include <cassert>


namespace gregorian
{

	namespace static_data
	{

		// citizens' holidays in Japan (国民の休日): Article 3(3) of the Act on National Holidays (Act No. 178 of 1948) makes a day between two national holidays a holiday
		// (so they are made from the national holidays only - a substitute holiday next to the day does not count);
		// the paragraph has had 2 wordings, so there is a function for each:
		// - from 27 December 1985 (added by Act No. 103 of 1985): "その前日及び翌日が「国民の祝日」である日（日曜日にあたる日及び前項に規定する休日にあたる日を除く。）は、休日とする。"
		//   - a day whose day before and day after are national holidays is a holiday, except a Sunday and a substitute holiday (the "holiday in the previous paragraph")
		//   (this made 4 May a holiday from 1988, when it was not a Sunday or a substitute holiday, until it became Greenery Day in 2007)
		// - from 1 January 2007 (Act No. 43 of 2005): "その前日及び翌日が「国民の祝日」である日（「国民の祝日」でない日に限る。）は、休日とする。"
		//   - a day whose day before and day after are national holidays is a holiday, if it is not a national holiday itself
		//   (since then this has only happened in September, between Respect for the Aged Day and Autumnal Equinox Day, and around the enthronement day in 2019)


		[[nodiscard]] inline constexpr auto make_citizens_holidays_1985(const schedule& national, const schedule& substitutes) -> schedule
		{
			assert(national.get_period() == substitutes.get_period()); // otherwise the substitute holidays would not be excluded in the years missing from substitutes

			auto citizens = schedule::dates{};
			for (const auto& d : national.get_dates())
			{
				const auto next = std::chrono::year_month_day{ std::chrono::sys_days{ d } + std::chrono::days{ 1 } };
				const auto after_next = std::chrono::year_month_day{ std::chrono::sys_days{ d } + std::chrono::days{ 2 } };
				if (!national.contains(next) && national.contains(after_next) &&
					std::chrono::weekday{ std::chrono::sys_days{ next } } != std::chrono::Sunday && !substitutes.contains(next))
					citizens.insert(next);
			}

			return schedule{ national.get_period(), std::move(citizens) };
		}


		[[nodiscard]] inline constexpr auto make_citizens_holidays_2007(const schedule& national) -> schedule
		{
			auto citizens = schedule::dates{};
			for (const auto& d : national.get_dates())
			{
				const auto next = std::chrono::year_month_day{ std::chrono::sys_days{ d } + std::chrono::days{ 1 } };
				const auto after_next = std::chrono::year_month_day{ std::chrono::sys_days{ d } + std::chrono::days{ 2 } };
				if (!national.contains(next) && national.contains(after_next))
					citizens.insert(next);
			}

			return schedule{ national.get_period(), std::move(citizens) };
		}

	}

}
