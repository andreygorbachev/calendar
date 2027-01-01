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
#include <format>
#include <iterator>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>


namespace gregorian
{

	namespace static_data
	{

		namespace _registry
		{

			// the versions of a calendar, a registry of calendars and how a version is found in it
			//
			// (internal, only for the libraries which make calendars from static data - the users of the calendars only need static_data.h)

			using calendar_versions = std::map<std::chrono::year_month_day, calendar>;
			// ToDo: optimise for storage - the versions of a calendar mostly overlap (the same known parts for the earlier years and usually the same generated part,
			// e.g. 2028 to 2112 for all the recent versions of Australia/Melbourne), but each version stores a full copy of its schedule and its cache
			// (a flag for every day of the period); the common parts could be shared between the versions instead
			// (this would not change the make_..._calendar_versions functions or locate_calendar - see also remove_duplicate_versions below,
			// which only removes the versions equal to the previous version)

			// gives the versions of a calendar (see make_once below)
			using calendar_versions_getter = auto (*)() -> const calendar_versions&;

			// a registry has a getter for each calendar, not the calendar itself, so only the calendars which are used are made, when they are first used
			// (the calendars are not made at compile time yet, and making all of them takes a while - more with each calendar added)
			using calendar_registry = std::map<std::string_view, calendar_versions_getter>;
			// should it be string rather than string_view?
			// is map a correct data structure for this?


			// removes the calendar versions which are equal to the previous version (e.g. an announcement which confirms what was already there),
			// as locate_calendar gives the same answer for any as of date without them
			// (the make_..._calendar_versions functions still have all the versions explicitly, so it is clear from the code when what was known;
			// later we might keep all the versions and share the storage of the equal calendars instead)
			inline void remove_duplicate_versions(calendar_versions& versions)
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


			// the getter of the versions made by make_calendar_versions (a function with no parameters, which gives calendar_versions), without the duplicate versions:
			// they are made the first time it is called, and the same ones are given after that
			// (it is thread safe without a mutex: a static local variable is initialised only once, and the other threads which call it at the same time wait for it)
			template<auto make_calendar_versions>
			[[nodiscard]] auto make_once() -> const calendar_versions&
			{
				static const auto versions = []
				{
					auto v = make_calendar_versions();
					remove_duplicate_versions(v);
					return v;
				}();

				return versions;
			}


			// all the versions of the calendar
			[[nodiscard]] inline auto locate_calendar_versions(
				const calendar_registry& registry,
				std::string_view name
			) -> const calendar_versions&
			{
				const auto it = registry.find(name);
				if (it == registry.cend())
					throw std::runtime_error{ std::format("unknown calendar: {}", name) };

				const auto& versions = it->second();
				assert(!versions.empty());

				return versions;
			}


			// the latest version of the calendar whose date is on or before as_of_date
			[[nodiscard]] inline auto locate_calendar(
				const calendar_registry& registry,
				std::string_view name,
				std::chrono::year_month_day as_of_date
			) -> const calendar&
			{
				assert(as_of_date.ok());

				const auto& versions = locate_calendar_versions(registry, name);

				const auto next = versions.upper_bound(as_of_date);
				if (next == versions.cbegin())
					throw std::runtime_error{ std::format("no version of the calendar {} as of {}", name, as_of_date) };

				return std::prev(next)->second;
			}

		}

	}

}
