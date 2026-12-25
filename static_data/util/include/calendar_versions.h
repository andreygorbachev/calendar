// The MIT License (MIT)
//
// Copyright (c) 2026 Andrey Gorbachev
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

#include <cassert>
#include <chrono>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>


namespace gregorian
{

	namespace static_data
	{

		// the versions of a calendar, a registry of calendars and how a version is found in it
		//
		// should this library have its own namespace, like gregorian::util and gregorian::astronomy? (then the names would not need the leading "_")
		// it can not be static_data::util, as it would hide gregorian::util inside static_data (e.g. util::period in static_data.h would not compile),
		// but it could be e.g. static_data::registry

		using _calendar_versions = std::map<std::chrono::year_month_day, calendar>;
		// ToDo: optimise for storage - the versions of a calendar mostly overlap (the same known parts for the earlier years and usually the same generated part,
		// e.g. 2028 to 2112 for all the recent versions of Australia/Melbourne), but each version stores a full copy of its schedule and its cache
		// (a flag for every day of the period); the common parts could be shared between the versions instead
		// (this would not change the make_..._calendar_versions functions or locate_calendar - see also _remove_duplicate_versions below,
		// which only removes the versions equal to the previous version)

		using _calendar_registry = std::map<std::string_view, _calendar_versions>;
		// should it be string rather than string_view?
		// is map a correct data structure for this?


		// removes the calendar versions which are equal to the previous version (e.g. an announcement which confirms what was already there),
		// as locate_calendar gives the same answer for any as of date without them
		// (the make_..._calendar_versions functions still have all the versions explicitly, so it is clear from the code when what was known;
		// later we might keep all the versions and share the storage of the equal calendars instead)
		inline void _remove_duplicate_versions(_calendar_versions& versions)
		{
			assert(!versions.empty());

			for (auto it = versions.begin(); it != versions.end();)
			{
				assert(it->first.ok()); // e.g. not 30 February

				if (it != versions.begin() && std::prev(it)->second == it->second)
					it = versions.erase(it);
				else
					++it;
			}
		}


		// all the versions of the calendar
		[[nodiscard]] inline auto _locate_calendar_versions(
			const _calendar_registry& registry,
			std::string_view name
		) -> const _calendar_versions&
		{
			const auto it = registry.find(name);
			if (it == registry.cend())
				throw std::runtime_error{ "calendar " + std::string{ name } + " could not be located" };

			const auto& versions = it->second;
			assert(!versions.empty());

			return versions;
		}


		// the latest version of the calendar whose date is on or before as_of_date
		[[nodiscard]] inline auto _locate_calendar(
			const _calendar_registry& registry,
			std::string_view name,
			std::chrono::year_month_day as_of_date
		) -> const calendar&
		{
			assert(as_of_date.ok());

			const auto& versions = _locate_calendar_versions(registry, name);

			const auto next = versions.upper_bound(as_of_date);
			if (next == versions.cbegin())
				throw std::runtime_error{ "calendar's version as of date " + std::string{ name } + " could not be located" };

			return std::prev(next)->second;
		}

	}

}
