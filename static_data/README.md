# calendar static-data

This is a library of ready-made calendars for real places (countries, states and cities), built on top of [calendar](../README.md). It is also the canonical example of how to use calendar itself: how to make calendars from known dates and from rules, and how to join them together.

All a user of the library needs is [static_data.h](include/static_data.h):

- `locate_calendar` finds a calendar by its name, as it was known on a given date
- `Epoch` is the period we want every calendar to cover (from 1 January 2012 until 31 December 2112); some start earlier, and 2 do not go back that far yet (see below)

## Example

This prints every day of the Epoch and whether it is a business day in London, as known today:

```cpp
#include <static_data.h>

#include <calendar.h>

#include <chrono>
#include <iostream>
#include <ios>

using namespace gregorian;
using namespace gregorian::static_data;

using namespace std;
using namespace std::chrono;

int main()
{
	const auto as_of_date = floor<days>(system_clock::now());
	const auto& cal = locate_calendar("Europe/London", as_of_date);

	cout << "   date   " << ", " << "is business day" << endl;
	cout << boolalpha;
	for (
		auto d = Epoch.get_from();
		d <= Epoch.get_until();
		d = sys_days{ d } + days{ 1 }
	)
		cout << d << ", " << cal.is_business_day(d) << endl;

	return 0;
}
```

The output starts with:

```
   date   , is business day
2012-01-01, false
2012-01-02, false
2012-01-03, true
```

In CMake link to `calendar_static-data`:

```cmake
target_link_libraries(${PROJECT_NAME} PRIVATE
  calendar_static-data
)
```

## Versions

Unlike calendar itself, this library does capture the history of holidays being announced. Each calendar has versions, and `locate_calendar` returns the latest one whose date is on or before the "as of" date.

For example, the bank holiday for the State Funeral of Queen Elizabeth II (19 September 2022) was announced on 10 September 2022:

```cpp
const auto& before = locate_calendar("Europe/London", 2022y / September / 9d);
const auto& after = locate_calendar("Europe/London", 2022y / September / 10d);

before.is_business_day(2022y / September / 19d); // true
after.is_business_day(2022y / September / 19d); // false
```

If there is no calendar with such a name, or no version as early as the "as of" date, an exception is thrown.

## Calendars

The calendars follow the law of the place. The names look like the ones in the [tz database](https://www.iana.org/time-zones), but not all of them are time zones.

| Name | Public holidays of |
| --- | --- |
| `Europe/London` | England |
| `Europe/Cardiff` | Wales |
| `Europe/Edinburgh` | Scotland |
| `Europe/Belfast` | Northern Ireland |
| `Europe/Zurich` | canton of Zurich |
| `Europe/Warsaw` | Poland (from 2021) |
| `Europe/Stockholm` | Sweden |
| `Europe/Oslo` | Norway |
| `America/USA` | USA (federal) |
| `America/Washington` | USA (federal), with Inauguration Day |
| `America/New_York` | New York State |
| `America/Canada` | Canada (federal) |
| `America/Toronto` | Ontario |
| `America/Montreal` | Quebec |
| `Asia/Tokyo` | Japan |
| `Africa/Johannesburg` | South Africa (from 2022) |
| `Australia/Sydney` | New South Wales |
| `Australia/Melbourne` | Victoria |
| `Pacific/New_Zealand` | New Zealand (national) |
| `Pacific/Wellington` | New Zealand, with Wellington Anniversary Day |
| `Pacific/Auckland` | New Zealand, with Auckland Anniversary Day |

The sources of the dates and rules are in the comments of the [.cpp files](src). The conventions (what a calendar includes, naming, versions) are in the comments of [static_data.h](include/static_data.h).
