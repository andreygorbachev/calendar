# calendar

What we want to achieve is to calculate a number of business days between 2 dates.

For this we need a notion of "weekend" and a notion of "holidays schedule". The library's logic is based around these non-business days (despite the fact that we want to compute the number of business days).

Following std::chrono we assume the Gregorian calendar.

It is expected that calendars do not change frequently (so the underlying data is quite static), but are used a lot. Hence efficient caching is possible.

We do not capture the history of new holidays been announced. Hence it is expected that the calendars are correct as of today (but might not be correct as of a day in the past).

Ready-made calendars for real places (e.g. London), with the history of their holidays been announced, are in [static_data](static_data/README.md). It is a separate library, built on top of this one, and the canonical example of how to use it.

We can think about holiday schedule as just a set of dates, or as a set of rules: to me the historical holidays are always better as a set of dates and future holidays are always better as a set of rules. Also the holidays for the current year at least (and maybe for the next year or two, as long as they are known with a high degree of certainty) are probably better as a set of dates (like you would see on your wall calendar).

We assume that for the rule based holidays the rules are unique (as in 01-January has only one rule like NewYear). We do not check for compliance, but multiple rules for the same day might produce unexpected results during calculation of substitution days.

When we have "from" and "until" of some range of dates we do expect that "from" itself is included in the range and "until" itself is included in the range. If "until" < "from" we throw an exception.

When we combine calendars the result is generated only over the common range of the initial calendars.

When we concatenate the calendars we expect not to have a gap between them.

"From"/"until" of holiday schedule tells us what is the actual range of the holiday schedule application as the first holiday in the schedule is not the same as "from" (and the same for the last holiday is not the same as "until"). It is expected that the "from" is not after the first holiday in the schedule and "until" is not before the last holiday in the schedule. If part of the schedule falls outside the range between the "from" and "until" it will be truncated to fit (it is a way to truncate an existing calendar by creating a copy of an existing one with a new "from" or "until" or both).

We do not accept a std::chrono::year_month_day which is not "ok" (e.g. February 30) - we throw an exception. std::chrono lets such a date exist and would convert it to a day in the next month, so January 31, 2023 plus a month would silently become March 3, when most likely the end of February is meant. Only the caller knows which one it should be: the last day of the month (ymd.year() / ymd.month() / last) or the day it converts to (sys_days{ ymd }). It is similar to std::chrono::zoned_time, which throws for a local time which does not exist. (There is nothing to check for std::chrono::sys_days, as it is always a real day.)

A business_day is a day together with its calendar, and it is always a business day in that calendar. It keeps only a pointer to the calendar (as std::chrono::zoned_time does with its time zone), so the calendar has to outlive it and must not change.

A business_day is moved only by business_days, not by days, months or years, as the result might not be a business day. Moving by months in steps would also give a different day from moving in one go, if we adjusted to a business day after each step. So add the months to a std::chrono::year_month_day first (and make sure that the result is "ok"), then adjust it once and make a business_day from it.

As we are doing some caching inside calendar we throw an exception if one checks for a business day before "from" or after "until".

