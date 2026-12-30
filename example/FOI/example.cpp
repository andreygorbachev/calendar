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

#include <static_data.h>

#include <calendar.h>
#include <business_day.h>
#include <business_days.h>

#include <chrono>
#include <iostream>
#include <ios>

using namespace gregorian;
using namespace gregorian::static_data;

using namespace std;
using namespace std::chrono;



// the deadline for an answer to a request under the Freedom of Information Act 2000, s. 10(1)
// (https://www.legislation.gov.uk/ukpga/2000/36/section/10, retrieved on December 30, 2026; no outstanding effects):
// "not later than the twentieth working day following the date of receipt", where (s. 10(6)) "working day" means
// "any day other than a Saturday, a Sunday, Christmas Day, Good Friday or a day which is a bank holiday under
// the Banking and Financial Dealings Act 1971 in any part of the United Kingdom"
//
// so a working day is a business day in all the parts of the United Kingdom: England, Wales, Scotland and Northern Ireland
// (Christmas Day and Good Friday are in all four calendars, as they are also on the lists of the bank holidays on https://www.gov.uk/bank-holidays)
static auto make_working_days_calendar(const year_month_day& as_of_date) -> calendar
{
	return
		locate_calendar("Europe/London", as_of_date) |
		locate_calendar("Europe/Cardiff", as_of_date) |
		locate_calendar("Europe/Edinburgh", as_of_date) |
		locate_calendar("Europe/Belfast", as_of_date);
}

// the twentieth working day following the date of receipt (which might itself not be a working day, e.g. a Saturday:
// the working days following it are those following the working day before it)
static auto deadline(const year_month_day& date_of_receipt, const calendar& working_days) -> year_month_day
{
	return year_month_day{ business_day_on_or_before(date_of_receipt, &working_days) + business_days{ 20 } };
}



int main()
{
	// the calendars as they are known today (a bank holiday announced later could still move a deadline)
	const auto as_of_date = 2026y / December / 30d;

	const auto working_days = make_working_days_calendar(as_of_date);
	const auto& england = locate_calendar("Europe/London", as_of_date);

	// each with the deadline counted by hand from the bank holidays on https://www.gov.uk/bank-holidays
	struct request
	{
		year_month_day date_of_receipt;
		year_month_day deadline;
		const char* why;
	};
	const auto requests = {
		request{ 2026y / March / 2d, 2026y / March / 31d, "St Patrick's Day, 17 March, is a bank holiday in Northern Ireland" },
		request{ 2026y / August / 29d, 2026y / September / 28d, "received on a Saturday; the Summer bank holiday in England, Wales and Northern Ireland is on 31 August" },
		request{ 2026y / December / 4d, 2027y / January / 7d, "Christmas Day, Boxing Day (moved to 28 December), New Year's Day, and 2 January in Scotland (moved to 4 January 2027)" },
	};

	cout << boolalpha;

	auto all = true;
	for (const auto& r : requests)
	{
		const auto d = deadline(r.date_of_receipt, working_days);
		cout << "A request received on " << r.date_of_receipt << " is to be answered by " << d << ": " << r.why << endl;
		all = all && d == r.deadline;
	}

	cout << "With England's bank holidays only, the first one would be answered by " << deadline(2026y / March / 2d, england) << endl;

	cout << "Are the deadlines the same as counted by hand? " << all << endl;

	return all ? 0 : 1;
}
