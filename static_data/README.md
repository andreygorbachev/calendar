# calendar static-data

This is a library of ready-made calendars for real places (countries, states and cities), built on top of [calendar](../README.md). It is also the canonical example of how to use calendar itself: how to make calendars from known dates and from rules, and how to join them together.

All a user of the library needs is [static_data.h](include/static_data.h):

- `locate_calendar` finds a calendar by its name, as it was known on a given date
- `Epoch` is the period which every calendar should cover (from 1 January 2012 until 31 December 2112)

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

## Epoch

All calendars should cover at least the Epoch (or start later, if they did not exist yet when the Epoch started). They are allowed to go back further in time.

Future versions of the library might move the Epoch to the 21st century (from 1 January 2001 until 31 December 2100), which is more natural.

## Calendars

The calendars follow the law of the place. The names look like the ones in the [tz database](https://www.iana.org/time-zones), but not all of them are time zones.

| Name | Bank holidays in |
| --- | --- |
| `Europe/London` | England |
| `Europe/Cardiff` | Wales |
| `Europe/Edinburgh` | Scotland |
| `Europe/Belfast` | Northern Ireland |

Calendars for other places will be added.

The sources of the dates and rules are in the comments of the [.cpp files](src). The conventions (what a calendar includes, naming, versions) are in the comments of [static_data.h](include/static_data.h).

Static data is not authoritative, and it surely has errors. Corrections are welcome (e.g. as an issue on GitHub, with the source). Users who need authoritative data should consult the laws and the official lists cited in the comments of the .cpp files. The years generated from rules (after the last published list) can change when a government announces something new.
