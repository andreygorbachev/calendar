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

#include <known_schedule.h>

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <holiday_adjusters.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		using _registry::make_known_schedule;


		namespace Australia
		{

			// Sydney (New South Wales)
			//
			// from https://www.nsw.gov.au/about-nsw/public-holidays
			// (Bank Holiday - first Monday in August - is from Part 3A of the Retail Trading Act 2008, it is not a public holiday, so it is not included)
			// (history from https://data.nsw.gov.au/data/dataset/nsw-2-school-and-public-holidays)
			//
			// Public Holidays Act 2010 (https://legislation.nsw.gov.au/view/html/inforce/current/act-2010-115) commenced on 31 December 2011,
			// before that Banks and Bank Holidays Act 1912 applied

			namespace Sydney
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h), all are one-offs:
				// 1 - additional public holiday for Sunday 25 December 2011 (_2011b) - declared by Public Holidays Order 2011,
				//     published on 18 February 2011 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2011-81
				// 2 - National Day of Mourning for Queen Elizabeth II (_2022b) - announced by the Prime Minister on 11 September 2022 -
				//     https://www.pm.gov.au/media/commemorating-her-majesty-queen-elizabeth-ii -
				//     and declared in NSW on 12 September 2022 by Public Holidays Amendment (National Day of Mourning for Queen Elizabeth II) Order 2022 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2022-550
				// 3 - additional days for Anzac Day in 2026 and 2027 (_2026b and _2027b) - announced on 15 February 2026 -
				//     https://www.nsw.gov.au/ministerial-releases/minns-labor-government-announces-extra-public-holiday-year

				// from NSW Public Holidays 2011-2012 (NSW Industrial Relations, no longer online, archived copy from the Wayback Machine)
				// (Public Holidays Act 2010 in the version for 1 January 2011 to 30 December 2011 - https://legislation.nsw.gov.au/view/whole/pdf/inforce/2011-01-01/act-2010-115,
				// holidays falling on a weekend were moved rather than getting an additional day, with additional public holidays for 3 January 2011 and 26 April 2011
				// declared in Schedule 1 of the Act; the Christmas and New Year holidays are also confirmed by Premier's Memoranda
				// M2010-14 - https://arp.nsw.gov.au/node/11496 and M2011-20 - https://arp.nsw.gov.au/m2011-20-christmas-closedown-2011-2012)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2011a = schedule::dates
				{
					2011y / January / 1d, // New Year's Day
					2011y / January / 3d, // Additional Day (for New Year's Day) // declared in Schedule 1 of the Act
					2011y / January / 26d, // Australia Day
					2011y / April / 22d, // Good Friday
					2011y / April / 23d, // Easter Saturday
					2011y / April / 24d, // Easter Sunday
					2011y / April / 25d, // Anzac Day (not Easter Monday)
					2011y / April / 26d, // Easter Monday (substituted, as Monday 25 April is Anzac Day) // declared in Schedule 1 of the Act
					2011y / June / 13d, // Queen's Birthday
					//2011y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2011y / October / 3d, // Labour Day
					2011y / December / 26d, // Christmas Day (moved from Sunday 25 December)
					2011y / December / 27d, // Boxing Day (moved from Monday 26 December)
				};

				// from NSW Public Holidays 2011-2012 (NSW Industrial Relations, no longer online, archived copy from the Wayback Machine)
				// (Public Holidays Act 2010 in the version for 1 January 2011 to 30 December 2011 - https://legislation.nsw.gov.au/view/whole/pdf/inforce/2011-01-01/act-2010-115,
				// holidays falling on a weekend were moved rather than getting an additional day, with additional public holidays for 3 January 2011 and 26 April 2011
				// declared in Schedule 1 of the Act; the Christmas and New Year holidays are also confirmed by Premier's Memoranda
				// M2010-14 - https://arp.nsw.gov.au/node/11496 and M2011-20 - https://arp.nsw.gov.au/m2011-20-christmas-closedown-2011-2012)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2011b = schedule::dates
				{
					2011y / January / 1d, // New Year's Day
					2011y / January / 3d, // Additional Day (for New Year's Day) // declared in Schedule 1 of the Act
					2011y / January / 26d, // Australia Day
					2011y / April / 22d, // Good Friday
					2011y / April / 23d, // Easter Saturday
					2011y / April / 24d, // Easter Sunday
					2011y / April / 25d, // Anzac Day (not Easter Monday)
					2011y / April / 26d, // Easter Monday (substituted, as Monday 25 April is Anzac Day) // declared in Schedule 1 of the Act
					2011y / June / 13d, // Queen's Birthday
					//2011y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2011y / October / 3d, // Labour Day
					2011y / December / 25d, // Additional Day (Christmas Day is on Sunday) // one-off, declared by Public Holidays Order 2011
					2011y / December / 26d, // Christmas Day (moved from Sunday 25 December)
					2011y / December / 27d, // Boxing Day (moved from Monday 26 December)
				};

				// 2012 and 2013 (and Bank Holiday for 2014) from http://www.industrialrelations.nsw.gov.au/oirwww/NSW_public_holidays/NSW_Public_Holidays_2012-2014.page
				// (NSW Public Holidays 2012-2014, NSW Industrial Relations, last updated 18 February 2011 - no longer online, archived copy from the Wayback Machine;
				// referred to in Premier's Memorandum M2012-17 - https://arp.nsw.gov.au/m2012-17-christmas-closedown-2012-2013 - matches the 2014 - 2015 file for 2014)
				// 2014 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/56a5ee91-8e94-416e-81f7-3fe626958f7e/download/australianpublicholidays-201415.csv-australianpublicholidays.csv.csv
				// (Public Holidays 2014 - 2015 - all states and territories, holidays applicable to NSW are marked NAT or NSW,
				// matches the 2015 - 2016 file for 2015, does not include Bank Holiday)
				// 2015 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/13ca6df3-f6c9-42a1-bb20-6e2c12fe9d94/download/australianpublicholidays-201516.csv
				// (Public Holidays 2015 - 2016 - all states and territories, holidays applicable to NSW are marked NAT or NSW,
				// matches the 2016 - 2017 file for public holidays in 2016, does not include Bank Holiday;
				// it lists only Monday 28 December 2015 as a "substitute" for Boxing Day, but Saturday 26 December 2015 remained a public holiday
				// under section 4 (k) of the Act, as confirmed in the second reading speech for the Public Holidays Bill 2010:
				// "Boxing Day in 2015 coincides with a Saturday and under this bill will result in an additional holiday on the following Monday"
				// - https://www.parliament.nsw.gov.au/bill/files/1729/LA%20114%20and11510.pdf)
				// 2016 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/a24ecaf2-044a-4e66-989c-eacc81ded62f/download/australianpublicholidays-201617.csv
				// (Public Holidays 2016 - 2017 - all states and territories, holidays applicable to NSW are marked NAT or NSW,
				// matches the 2017 - 2018 file for public holidays in 2017, but does not include Bank Holiday)
				// Bank Holiday for 2015 and 2016 from NSW Public Holidays 2015-2017 (NSW Industrial Relations, no longer online, archived copy from the Wayback Machine;
				// linked from http://www.industrialrelations.nsw.gov.au/oirwww/NSW_public_holidays/NSW_Public_Holidays.page, as referred to in Premier's Memorandum M2015-06
				// - https://arp.nsw.gov.au/node/58136 - it matches all public holidays above for 2015 to 2017, including Saturday 26 December 2015)
				// 2017 and 2018 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/253d63c0-af1f-4f4c-b8d5-eb9d9b1d46ab/download/australianpublicholidays-201718.csv
				// (Public Holidays 2017 - 2018 - all states and territories, holidays applicable to NSW are marked NAT or NSW)
				// 2019 and 2020 from https://opendata.transport.nsw.gov.au/data/dataset/963e4946-46c0-4c9c-b4dc-5033c9e61f5c/resource/15c69970-8fa3-4fe3-ac35-0f3cbe10447e/download/public_holiday-2019-2023.csv
				// (NSW public holidays from 2019 to 2023 - matches all other sources for 2021 to 2023, but does not include one-off public holidays, e.g. National Day of Mourning in 2022)
				// Bank Holiday for 2019 and 2020 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/bda4d4f2-7fde-4bfc-8a23-a6eefc8cef80/download/australian_public_holidays_2019.csv
				// and https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/c4163dc4-4f5a-4cae-b787-43ef0fcf8d8b/download/australian_public_holidays_2020.csv
				// (both match the other sources for public holidays in 2019 and 2020)
				// 2021 from https://opendata.transport.nsw.gov.au/dataset/963e4946-46c0-4c9c-b4dc-5033c9e61f5c/resource/db789f49-2591-48fb-9219-3815ad0176cb/download/nsw-public-holidays-2021-2023.pdf
				// (no whole-State one-off public holidays were declared for 2012 to 2021, only regional ones,
				// e.g. by Public Holidays Amendment Order 2014 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2014-6,
				// Public Holidays Amendment Order 2017 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2017-41,
				// Public Holidays Amendment Order 2018 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2018-786
				// and Public Holidays Amendment Order 2021 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2021-58)
				// (Public Holidays Act 2010 before 13 January 2023 - Queen's Birthday rather than King's Birthday)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day
					2012y / January / 2d, // Additional Day (for New Year's Day)
					2012y / January / 26d, // Australia Day
					2012y / April / 6d, // Good Friday
					2012y / April / 7d, // Easter Saturday
					2012y / April / 8d, // Easter Sunday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // Anzac Day
					2012y / June / 11d, // Queen's Birthday
					//2012y / August / 6d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2012y / October / 1d, // Labour Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day (26 January is on Saturday, so there is no public holiday on that day)
					2013y / March / 29d, // Good Friday
					2013y / March / 30d, // Easter Saturday
					2013y / March / 31d, // Easter Sunday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // Anzac Day
					2013y / June / 10d, // Queen's Birthday
					//2013y / August / 5d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2013y / October / 7d, // Labour Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2014y / April / 18d, // Good Friday
					2014y / April / 19d, // Easter Saturday
					2014y / April / 20d, // Easter Sunday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / June / 9d, // Queen's Birthday
					//2014y / August / 4d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2014y / October / 6d, // Labour Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Easter Saturday
					2015y / April / 5d, // Easter Sunday
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day
					2015y / June / 8d, // Queen's Birthday
					//2015y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2015y / October / 5d, // Labour Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day
					2015y / December / 28d, // Additional Day (for Boxing Day)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 25d, // Good Friday
					2016y / March / 26d, // Easter Saturday
					2016y / March / 27d, // Easter Sunday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / June / 13d, // Queen's Birthday
					//2016y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2016y / October / 3d, // Labour Day
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Additional Day (for Christmas Day)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // Additional Day (for New Year's Day)
					2017y / January / 26d, // Australia Day
					2017y / April / 14d, // Good Friday
					2017y / April / 15d, // Easter Saturday
					2017y / April / 16d, // Easter Sunday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / June / 12d, // Queen's Birthday
					//2017y / August / 7d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2017y / October / 2d, // Labour Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 30d, // Good Friday
					2018y / March / 31d, // Easter Saturday
					2018y / April / 1d, // Easter Sunday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / June / 11d, // Queen's Birthday
					//2018y / August / 6d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2018y / October / 1d, // Labour Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (26 January is on Saturday, so there is no public holiday on that day)
					2019y / April / 19d, // Good Friday
					2019y / April / 20d, // Easter Saturday
					2019y / April / 21d, // Easter Sunday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / June / 10d, // Queen's Birthday
					//2019y / August / 5d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2019y / October / 7d, // Labour Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // Easter Saturday
					2020y / April / 12d, // Easter Sunday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day
					2020y / June / 8d, // Queen's Birthday
					//2020y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2020y / October / 5d, // Labour Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day
					2020y / December / 28d, // Additional Day (for Boxing Day)
				};

				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // Easter Saturday
					2021y / April / 4d, // Easter Sunday
					2021y / April / 5d, // Easter Monday
					2021y / April / 25d, // Anzac Day
					2021y / June / 14d, // Queen's Birthday
					//2021y / August / 2d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2021y / October / 4d, // Labour Day
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day
					2021y / December / 27d, // Additional Day (for Christmas Day)
					2021y / December / 28d, // Additional Day (for Boxing Day)
				};

				// from https://opendata.transport.nsw.gov.au/dataset/963e4946-46c0-4c9c-b4dc-5033c9e61f5c/resource/db789f49-2591-48fb-9219-3815ad0176cb/download/nsw-public-holidays-2021-2023.pdf
				// (Public Holidays Act 2010 before 13 January 2023 - Queen's Birthday rather than King's Birthday)
				const auto _2022a = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // Additional Day (for New Year's Day)
					2022y / January / 26d, // Australia Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday
					//2022y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2022y / October / 3d, // Labour Day
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Additional Day (for Christmas Day)
				};

				// from https://opendata.transport.nsw.gov.au/dataset/963e4946-46c0-4c9c-b4dc-5033c9e61f5c/resource/db789f49-2591-48fb-9219-3815ad0176cb/download/nsw-public-holidays-2021-2023.pdf
				// (Public Holidays Act 2010 before 13 January 2023 - Queen's Birthday rather than King's Birthday)
				const auto _2022b = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // Additional Day (for New Year's Day)
					2022y / January / 26d, // Australia Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday
					//2022y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II // one-off, declared by Public Holidays Amendment (National Day of Mourning for Queen Elizabeth II) Order 2022
					2022y / October / 3d, // Labour Day
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Additional Day (for Christmas Day)
				};

				// 2023 from https://opendata.transport.nsw.gov.au/dataset/963e4946-46c0-4c9c-b4dc-5033c9e61f5c/resource/db789f49-2591-48fb-9219-3815ad0176cb/download/nsw-public-holidays-2021-2023.pdf
				// 2024 from https://www.fairwork.gov.au/employment-conditions/public-holidays/2024-public-holidays
				// 2025 from https://www.fairwork.gov.au/employment-conditions/public-holidays/2025-public-holidays
				// Bank Holiday for 2024 and 2025 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv
				// (matches the other sources for public holidays from 2021 to 2025, but does not include one-off public holidays, e.g. National Day of Mourning in 2022)
				// (no whole-State one-off public holidays were declared for 2023, 2024 or 2025, only regional ones,
				// e.g. by Public Holidays Amendment Order 2022 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2022-836
				// and Public Holidays Amendment Order 2023 - https://legislation.nsw.gov.au/view/pdf/asmade/sl-2023-705)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // Additional Day (for New Year's Day)
					2023y / January / 26d, // Australia Day
					2023y / April / 7d, // Good Friday
					2023y / April / 8d, // Easter Saturday
					2023y / April / 9d, // Easter Sunday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / June / 12d, // King's Birthday
					//2023y / August / 7d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2023y / October / 2d, // Labour Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 29d, // Good Friday
					2024y / March / 30d, // Easter Saturday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // Anzac Day
					2024y / June / 10d, // King's Birthday
					//2024y / August / 5d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2024y / October / 7d, // Labour Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2025y / April / 18d, // Good Friday
					2025y / April / 19d, // Easter Saturday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // Anzac Day
					2025y / June / 9d, // King's Birthday
					//2025y / August / 4d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2025y / October / 6d, // Labour Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// from https://www.nsw.gov.au/about-nsw/public-holidays (as of 10 December 2026)
				const auto _2026a = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Easter Saturday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day
					2026y / June / 8d, // King's Birthday
					//2026y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2026y / October / 5d, // Labour Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Additional Day (for Boxing Day)
				};

				// from https://www.nsw.gov.au/about-nsw/public-holidays (as of 10 December 2026)
				const auto _2026b = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Easter Saturday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day
					2026y / April / 27d, // Additional Day (for Anzac Day) // one-off, declared by Public Holidays Amendment (Anzac Day) Order 2026 (not a change to the rules in the Act)
					2026y / June / 8d, // King's Birthday
					//2026y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2026y / October / 5d, // Labour Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Additional Day (for Boxing Day)
				};

				// from https://www.nsw.gov.au/about-nsw/public-holidays (as of 10 December 2026)
				const auto _2027a = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // Easter Saturday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 25d, // Anzac Day
					2027y / June / 14d, // King's Birthday
					//2027y / August / 2d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2027y / October / 4d, // Labour Day
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Additional Day (for Christmas Day)
					2027y / December / 28d, // Additional Day (for Boxing Day)
				};

				// from https://www.nsw.gov.au/about-nsw/public-holidays (as of 10 December 2026)
				const auto _2027b = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // Easter Saturday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 25d, // Anzac Day
					2027y / April / 26d, // Additional Day (for Anzac Day) // one-off, declared by Public Holidays Amendment (Anzac Day) Order 2026 (not a change to the rules in the Act)
					2027y / June / 14d, // King's Birthday
					//2027y / August / 2d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed)
					2027y / October / 4d, // Labour Day
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Additional Day (for Christmas Day)
					2027y / December / 28d, // Additional Day (for Boxing Day)
				};


				static auto _make_known_schedule_0() -> schedule // before additional public holiday for 25 December 2011
				{
					return make_known_schedule({
						_2011a, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023, _2024, _2025, _2026a, _2027a,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after additional public holiday for 25 December 2011
				{
					return make_known_schedule({
						_2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023, _2024, _2025, _2026a, _2027a,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026a, _2027a,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after additional days for Anzac Day in 2026 and 2027
				{
					return make_known_schedule({
						_2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026b, _2027b,
					});
				}


				// rules from section 4 of Public Holidays Act 2010 (https://legislation.nsw.gov.au/view/whole/pdf/inforce/2023-01-13/act-2010-115)
				// (overview of all states and territories, including substitute holidays for holidays falling on a weekend: https://en.wikipedia.org/wiki/Public_holidays_in_Australia)
				// (version in force from 13 January 2023 - the same rules apply from 31 December 2011, when the revised standard public holidays commenced;
				// in the version for 1 January 2011 to 30 December 2011 (https://legislation.nsw.gov.au/view/whole/pdf/inforce/2011-01-01/act-2010-115)
				// holidays falling on a weekend were moved rather than getting an additional day, see _2011a and _2011b above)
				//
				// some holidays get an additional public holiday when they fall on a weekend (the original day remains a public holiday),
				// while Australia Day is moved (26 January is not a public holiday if it falls on a weekend)

				static auto _make_generated_schedule_0() -> schedule // used by all the versions so far (0 to 3), as all the announcements were one-offs
				{
					const auto period = years_period{ 2028y, Epoch.get_until().year() };

					// holidays with an additional public holiday on the following business day if they fall on a Saturday or Sunday
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay, // (a) 1 January - if it falls on a Saturday or Sunday, the following Monday is an additional public holiday
						&ChristmasDay, // (j) 25 December - if it falls on a Saturday, the following Monday is an additional public holiday, if it falls on a Sunday, the following Tuesday is an additional public holiday
						&BoxingDay, // (k) 26 December - if it falls on a Saturday, the following Monday is an additional public holiday, if it falls on a Sunday, the following Tuesday is an additional public holiday
					};

					// the weekend day remains a public holiday and an additional day is added, so add_substitutes (not substitute)
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_with_additional_day
						)
					};
					cal1.add_substitutes(Following);

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					constexpr auto AustraliaDay = named_holiday{ January / 26d }; // https://en.wikipedia.org/wiki/Australia_Day - official national day of Australia, marks the 1788 landing of the First Fleet at Sydney Cove

					const auto rules_moved = annual_holiday_storage{
						&AustraliaDay, // (b) 26 January - if it falls on a Saturday or Sunday, it is not a public holiday and the following Monday is a public holiday instead
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_moved
						)
					};
					cal2.substitute(Following);

					// holidays which are never on a weekend or are not moved from a weekend
					constexpr auto AnzacDay = named_holiday{ April / 25d }; // https://en.wikipedia.org/wiki/Anzac_Day - national day of remembrance, marks the anniversary of the 1915 landing at Gallipoli
					constexpr auto KingsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // https://en.wikipedia.org/wiki/King's_Official_Birthday - most Australian states and territories (but not Western Australia and Queensland) observe it on the second Monday in June // was Queen's Birthday until the accession of King Charles III in September 2022
					// the same rule is used in all calendar versions, including the ones from before September 2022 (when it was Queen's Birthday):
					// the date did not change, only the name - section 4(h) of Public Holidays Act 2010 was "Queen's Birthday" (second Monday in June)
					// in the versions before 13 January 2023 (https://legislation.nsw.gov.au/view/whole/pdf/inforce/2011-01-01/act-2010-115) and "King's Birthday" (second Monday in June) after,
					// so the generated dates are the same either way and no separate rule (or calendar version) is needed
					constexpr auto LabourDay = weekday_indexed_holiday{ October / Monday[1] }; // https://en.wikipedia.org/wiki/Labour_Day#Australia - date varies between states and territories, it is the first Monday in October in New South Wales (as well as in Australian Capital Territory and South Australia) // the original celebration of the eight-hour day in NSW was on 1 October 1855 (https://en.wikipedia.org/wiki/Eight-hour_day_movement)

					const auto rules_not_moved = annual_holiday_storage{
						&GoodFriday, // (c) the Friday publicly observed as Good Friday
						&HolySaturday, // Easter Saturday - (d) the day after Good Friday
						&EasterSunday, // (e) the Sunday following Good Friday
						&EasterMonday, // (f) the Monday following Good Friday
						&AnzacDay, // (g) 25 April - not moved if it falls on a Saturday or Sunday (additional days for 2026 and 2027 were one-off declarations, so they are in the known part only)
						// confirmed in https://www.nsw.gov.au/ministerial-releases/minns-labor-government-announces-extra-public-holiday-year
						// ("there are currently no additional public holiday arrangements in place in NSW when Anzac Day falls on a weekend"),
						// which also said that a permanent change might be considered - if so, Anzac Day would move to rules_with_additional_day (in a new calendar version)
						&KingsBirthday, // (h) the second Monday in June - always a Monday, so never on a weekend
						&LabourDay, // (i) the first Monday in October - always a Monday, so never on a weekend
					};

					const auto s3 = make_holiday_schedule(
						period,
						rules_not_moved
					);

					return cal1.get_schedule() | cal2.get_schedule() | s3;
				}

			}


			auto make_Sydney_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Sydney::_make_known_schedule_0() +
					Sydney::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Sydney::_make_known_schedule_1() +
					Sydney::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Sydney::_make_known_schedule_2() +
					Sydney::_make_generated_schedule_0()
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Sydney::_make_known_schedule_3() +
					Sydney::_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2011y / February / 18d, std::move(cal1) }, // the day Public Holidays Order 2011 was published (and commenced)
					{ 2022y / September / 11d, std::move(cal2) }, // so the new calendar is available from the day of announcement
					{ 2026y / February / 15d, std::move(cal3) }, // so the new calendar is available from the day of announcement
				};
			}



			// Melbourne (Victoria)
			//
			// from https://business.vic.gov.au/business-information/public-holidays
			//
			// Public Holidays Act 1993 (Vic) - https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993
			// versions relevant for these calendars (section 6 "Public holidays" is what matters):
			// - version 024, from 1 July 2009 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/024) and version 025, from 8 June 2011 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/025) -
			//   section 6 as substituted by Public Holidays Amendment Act 2008 (No. 55/2008) from 24 September 2008, the same in both versions:
			//   (a) 1 January (New Year's Day), (b) the Monday after when it is a Saturday or Sunday,
			//   (c) 26 January (Australia Day) or the Monday after when it is a Saturday or Sunday, (d) the second Monday in March (Labour Day), (e) Good Friday,
			//   (f) the Saturday before Easter Sunday, (g) Easter Monday, (h) 25 April (ANZAC Day), (i) the second Monday in June (the birthday of the Sovereign),
			//   (j) the first Tuesday in November (Melbourne Cup Day),
			//   (k) "25 December (Christmas Day) or the Monday after Christmas Day when Christmas Day is a Saturday or the Tuesday after Christmas Day when Christmas Day is a Sunday"
			//   (so Christmas Day was moved - 25 December was not a public holiday when it was a Saturday or Sunday, in 2011 and 2016, see below),
			//   (l) 26 December (Boxing Day), (m) the Monday after when it is a Saturday or the Tuesday after when it is a Sunday
			//   (before 2008 only New Year's Day and Boxing Day falling on a Sunday had substitute days - https://en.wikipedia.org/wiki/Public_holidays_in_Australia);
			//   version 025 is from Public Holidays Amendment Act 2011 (No. 22/2011), which changed section 8 and inserted section 8A
			//   (a non-metropolitan Council may request a substitute holiday for Melbourne Cup Day - not relevant for Melbourne)
			// - version 026, from 11 September 2019 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/026) - Public Holidays Amendment Act 2019 (No. 29/2019) inserted (fa) Easter Sunday
			//   and (ia) the Friday before the Australian Football League Grand Final, and replaced (k) with (k) 25 December (Christmas Day) and (ka) the Monday after Christmas Day
			//   when it is a Saturday or the Tuesday after when it is a Sunday (so from then Christmas Day gets an additional day, like New Year's Day and Boxing Day)
			// - version 027, from 6 April 2020 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/027, in force) - only the definition of Council changed (Local Government Act 2020, No. 9/2020),
			//   section 6 is the same as in version 026 (the rules used for the generated part below)
			// - section 7 (additional public holidays appointed by the Minister by notice in the Government Gazette) and section 8 (substituted public holidays)
			//   are the same in all these versions (apart from the Melbourne Cup Day changes in 2011) - this is how one-off holidays are made
			// - between 2015 and 2019 Easter Sunday and the Friday before the AFL Grand Final were public holidays, but they were not in the Act -
			//   they were appointed by the Minister by notices in the Government Gazette:
			//   Easter Sunday 2015 (5 April 2015) was announced on 17 February 2015 - https://www.premier.vic.gov.au/easter-sunday-now-public-holiday,
			//   and both were made annual public holidays by the notice of decision of 18 August 2015 - https://www.premier.vic.gov.au/another-labor-promise-delivered-new-public-holidays
			//   (for the Friday before the AFL Grand Final by Special Gazette S229 dated 19 August 2015, as stated in Victoria Government Gazette G 34 of 22 August 2019 -
			//   http://www.gazette.vic.gov.au/gazette/Gazettes2019/GG2019G034.pdf; Easter Sunday was gazetted at the same time - https://en.wikipedia.org/wiki/Public_holidays_in_Australia),
			//   so the first Friday before the AFL Grand Final public holiday was on 2 October 2015

			namespace Melbourne
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Easter Sunday 2015 (_2015a), a one-off - 17 February 2015
				// 2 - the Friday before the AFL Grand Final and Easter Sunday every year (_2015b), a new rule - 18 August 2015
				// 3 to 6 - the AFL Grand Final dates for 2016, 2017, 2018 and 2019, with the fixtures - 29 October 2015, 27 October 2016, 31 October 2017 and 1 November 2018
				// 7 - Public Holidays Amendment Act 2019 (Christmas Day gets an additional day), a new rule - 29 August 2019 (passed by Parliament; in force from 11 September 2019)
				// 8 - the AFL Grand Final date for 2020 (_2020a), in the original fixture - 31 October 2019
				// 9 - the new AFL Grand Final date for 2020 (_2020b) - 2 September 2020
				// 10 and 11 - the AFL Grand Final dates for 2021 and 2022 (_2022a) - 10 March 2021 and 20 May 2022
				// 12 - National Day of Mourning for Queen Elizabeth II (_2022b), a one-off - announced by the Prime Minister on 11 September 2022 -
				//     https://www.pm.gov.au/media/commemorating-her-majesty-queen-elizabeth-ii
				//     and by the Premier of Victoria on 12 September 2022 - https://www.premier.vic.gov.au/national-day-mourning-public-holiday,
				//     and appointed in Victoria under section 7 by a notice published in the Victoria Government Gazette on 14 September 2022 -
				//     https://www.parliament.vic.gov.au/parliamentary-activity/hansard/hansard-details/HANSARD-974425065-19205
				// 13 to 17 - the AFL Grand Final dates for 2023, 2024, 2025, 2026 and 2027 - 17 May 2023, 1 August 2024, 12 June 2025, 21 May 2026 and 2 September 2026
				// (see make_Melbourne_calendar_versions for the sources of the days, some of them are temporary)
				//
				// each version uses the known years only as far as they were known (with a dated source) at the time, as the date of the AFL Grand Final is not known before it is announced -
				// for later years the rules in force at the time are used (they assume the last Friday in September), so there are 2 kinds of new versions:
				// - a known date is announced or changed (e.g. the AFL Grand Final date, or a one-off public holiday) - a new known schedule, the same rules
				// - the rules change (e.g. a new public holiday) - both the known schedule and the rules change

				// NOTE: 2011 (and 2012 and 2013 below) are created from the legislation, not from a published list of public holidays -
				// no official list was found for these years (Business Victoria pages start from 2018, its archived old page from 2014,
				// and the data.gov.au files from 2014), so the dates are from section 6 of Public Holidays Act 1993
				// (version 024 to 7 June 2011 - https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/024 - and version 025 from 8 June 2011 - https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/025 -
				// section 6 is the same in both), plus the only one-off public holiday found for these years (Tuesday 26 April 2011)
				// (Queen's Birthday rather than King's Birthday; no Easter Sunday or Friday before the AFL Grand Final - they were introduced in 2015)
				const auto _2011 = schedule::dates
				{
					2011y / January / 1d, // New Year's Day - (a)
					2011y / January / 3d, // Additional Day (for New Year's Day) - (b)
					2011y / January / 26d, // Australia Day - (c)
					2011y / March / 14d, // Labour Day - (d)
					2011y / April / 22d, // Good Friday - (e)
					2011y / April / 23d, // Saturday before Easter Sunday - (f)
					2011y / April / 25d, // Anzac Day and Easter Monday - (h) and (g)
					2011y / April / 26d, // Tuesday after Easter (Easter Monday is on Anzac Day) // one-off - the States and Territories agreed in principle on 12 September 2008
					// to "a substitute public holiday on the Tuesday when ANZAC Day falls on Easter Monday in 2011", and Victoria is listed as observing it
					// (Queensland Parliamentary Library research brief "Public Holidays: Holidays Amendment Bill 2010 (Qld)" -
					// https://documents.parliament.qld.gov.au/explore/ResearchPublications/ResearchBriefs/2010/eRBR201027.PDF; the Victorian notice itself was not found)
					2011y / June / 13d, // Queen's Birthday - (i)
					2011y / November / 1d, // Melbourne Cup - (j)
					2011y / December / 26d, // Boxing Day - (l)
					2011y / December / 27d, // Christmas Day (25 December is on Sunday, so there is no public holiday on that day) - (k)
				};

				// created from the legislation - see the NOTE for 2011 above
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day - (a)
					2012y / January / 2d, // Additional Day (for New Year's Day) - (b)
					2012y / January / 26d, // Australia Day - (c)
					2012y / March / 12d, // Labour Day - (d)
					2012y / April / 6d, // Good Friday - (e)
					2012y / April / 7d, // Saturday before Easter Sunday - (f)
					2012y / April / 9d, // Easter Monday - (g)
					2012y / April / 25d, // Anzac Day - (h)
					2012y / June / 11d, // Queen's Birthday - (i)
					2012y / November / 6d, // Melbourne Cup - (j)
					2012y / December / 25d, // Christmas Day - (k)
					2012y / December / 26d, // Boxing Day - (l)
				};

				// created from the legislation - see the NOTE for 2011 above
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day - (a)
					2013y / January / 28d, // Australia Day (26 January is on Saturday, so there is no public holiday on that day) - (c)
					2013y / March / 11d, // Labour Day - (d)
					2013y / March / 29d, // Good Friday - (e)
					2013y / March / 30d, // Saturday before Easter Sunday - (f)
					2013y / April / 1d, // Easter Monday - (g)
					2013y / April / 25d, // Anzac Day - (h)
					2013y / June / 10d, // Queen's Birthday - (i)
					2013y / November / 5d, // Melbourne Cup - (j)
					2013y / December / 25d, // Christmas Day - (k)
					2013y / December / 26d, // Boxing Day - (l)
				};

				// 2014 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/56a5ee91-8e94-416e-81f7-3fe626958f7e/download/australianpublicholidays-201415.csv-australianpublicholidays.csv.csv
				// (NAT or VIC rows, except for Easter Sunday 20 April 2014, which that file lists for Victoria by mistake - Easter Sunday was not a public holiday in Victoria before 2015:
				// "The previous Liberal Government removed the Easter Sunday trading restrictions in 2011 but did not make it a public holiday" - https://www.premier.vic.gov.au/election-promise-new-public-holidays-confirmed)
				// (Business Victoria does not have a page for 2014 - its pages start from 2018)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2014y / March / 10d, // Labour Day
					2014y / April / 18d, // Good Friday
					2014y / April / 19d, // Saturday before Easter Sunday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / June / 9d, // Queen's Birthday
					2014y / November / 4d, // Melbourne Cup
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// 2015 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/13ca6df3-f6c9-42a1-bb20-6e2c12fe9d94/download/australianpublicholidays-201516.csv
				// (NAT or VIC rows; the same dates are in https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/56a5ee91-8e94-416e-81f7-3fe626958f7e/download/australianpublicholidays-201415.csv-australianpublicholidays.csv.csv)
				// (both files list Boxing Day only on Monday 28 December, but Saturday 26 December remained a public holiday - section 6 in version 025 of the Act
				// (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/025) has (l) 26 December (Boxing Day) and (m) the Monday after 26 December (Boxing Day) when Boxing Day is a Saturday)
				// (Business Victoria does not have a page for 2015 - its pages start from 2018)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2015a = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / March / 9d, // Labour Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Saturday before Easter Sunday
					2015y / April / 5d, // Easter Sunday // one-off, announced on 17 February 2015 (https://www.premier.vic.gov.au/easter-sunday-now-public-holiday) and appointed by a notice in the Government Gazette
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2015y / June / 8d, // Queen's Birthday
					2015y / November / 3d, // Melbourne Cup
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day
					2015y / December / 28d, // Additional Day (for Boxing Day)
				};

				// 2015 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/13ca6df3-f6c9-42a1-bb20-6e2c12fe9d94/download/australianpublicholidays-201516.csv
				// (NAT or VIC rows; the same dates are in https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/56a5ee91-8e94-416e-81f7-3fe626958f7e/download/australianpublicholidays-201415.csv-australianpublicholidays.csv.csv)
				// (both files list Boxing Day only on Monday 28 December, but Saturday 26 December remained a public holiday - section 6 in version 025 of the Act
				// (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/025) has (l) 26 December (Boxing Day) and (m) the Monday after 26 December (Boxing Day) when Boxing Day is a Saturday)
				// (Business Victoria does not have a page for 2015 - its pages start from 2018)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2015b = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / March / 9d, // Labour Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Saturday before Easter Sunday
					2015y / April / 5d, // Easter Sunday // one-off, announced on 17 February 2015 (https://www.premier.vic.gov.au/easter-sunday-now-public-holiday) and appointed by a notice in the Government Gazette
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2015y / June / 8d, // Queen's Birthday
					2015y / October / 2d, // Friday before the AFL Grand Final // the first time, announced on 18 August 2015 (https://www.premier.vic.gov.au/another-labor-promise-delivered-new-public-holidays),
					// appointed by Special Gazette S229 dated 19 August 2015; the Grand Final was on Saturday 3 October 2015, a week later than usual, because of the Cricket World Cup
					// (https://en.wikipedia.org/wiki/2015_AFL_Grand_Final)
					2015y / November / 3d, // Melbourne Cup
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day
					2015y / December / 28d, // Additional Day (for Boxing Day)
				};

				// 2016 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/a24ecaf2-044a-4e66-989c-eacc81ded62f/download/australianpublicholidays-201617.csv
				// (NAT or VIC rows; the same dates are in https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/13ca6df3-f6c9-42a1-bb20-6e2c12fe9d94/download/australianpublicholidays-201516.csv,
				// except for the Friday before the AFL Grand Final, which is not in that file)
				// (Business Victoria does not have a page for 2016 - its pages start from 2018)
				// (Queen's Birthday rather than King's Birthday)
				// (Easter Sunday and the Friday before the AFL Grand Final were public holidays appointed in 2015, not in the Act yet - see above)
				// (both files also list Sunday 25 December for all States and Territories, but in Victoria Christmas Day was moved to Tuesday 27 December -
				// section 6(k) in version 025 of the Act, see above)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 14d, // Labour Day
					2016y / March / 25d, // Good Friday
					2016y / March / 26d, // Saturday before Easter Sunday
					2016y / March / 27d, // Easter Sunday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / June / 13d, // Queen's Birthday
					2016y / September / 30d, // Friday before the AFL Grand Final - the AFL announced the 2016 Grand Final for Saturday 1 October 2016 on 29 October 2015,
					// with the 2016 fixture, which introduced a bye week before the finals (https://www.afl.com.au/news/114174/afl-fixture-no-games-week-before-finals-in-fixture-stunner)
					2016y / November / 1d, // Melbourne Cup
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (25 December is on Sunday, so there is no public holiday on that day)
				};

				// 2017 from https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/a24ecaf2-044a-4e66-989c-eacc81ded62f/download/australianpublicholidays-201617.csv
				// (NAT or VIC rows; the same dates are in https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/253d63c0-af1f-4f4c-b8d5-eb9d9b1d46ab/download/australianpublicholidays-201718.csv)
				// (Business Victoria does not have a page for 2017 - its pages start from 2018)
				// (Queen's Birthday rather than King's Birthday)
				// (Easter Sunday and the Friday before the AFL Grand Final were public holidays appointed in 2015, not in the Act yet - see above)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // Additional Day (for New Year's Day)
					2017y / January / 26d, // Australia Day
					2017y / March / 13d, // Labour Day
					2017y / April / 14d, // Good Friday
					2017y / April / 15d, // Saturday before Easter Sunday
					2017y / April / 16d, // Easter Sunday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / June / 12d, // Queen's Birthday
					2017y / September / 29d, // Friday before the AFL Grand Final - the AFL announced the 2017 Grand Final for Saturday 30 September 2017 in 2016,
					// when it started consultation on the 2017 fixture (https://www.afl.com.au/news/59771/consultation-begins-on-afl-fixture-for-2017)
					2017y / November / 7d, // Melbourne Cup
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// 2018 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2018
				// (an archived copy of that page had Good Friday as "Friday 30 April", which is a typo - it was Friday 30 March, as on the page now)
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/253d63c0-af1f-4f4c-b8d5-eb9d9b1d46ab/download/australianpublicholidays-201718.csv,
				// NAT or VIC rows)
				// (Queen's Birthday rather than King's Birthday)
				// (Easter Sunday and the Friday before the AFL Grand Final were public holidays appointed in 2015, not in the Act yet - see above)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 12d, // Labour Day
					2018y / March / 30d, // Good Friday
					2018y / March / 31d, // Saturday before Easter Sunday
					2018y / April / 1d, // Easter Sunday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / June / 11d, // Queen's Birthday
					2018y / September / 28d, // Friday before the AFL Grand Final - the AFL announced the 2018 Grand Final for Saturday 29 September 2018 in 2017,
					// when it started the 2018 fixture process (https://www.afl.com.au/news/142889/afl-begins-2018-fixture-process)
					// (Business Victoria page for 2018: "Friday before AFL Grand Final typically falls on the last Friday in September. The exact date is subject to change based on the 2018 AFL schedule.")
					2018y / November / 6d, // Melbourne Cup
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// 2019 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2019
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/bda4d4f2-7fde-4bfc-8a23-a6eefc8cef80/download/australian_public_holidays_2019.csv)
				// (Queen's Birthday rather than King's Birthday)
				// (Easter Sunday and the Friday before the AFL Grand Final were added to section 6 of Public Holidays Act 1993 by Public Holidays Amendment Act 2019 from 11 September 2019,
				// before that they were public holidays appointed in 2015 - for the Friday before the AFL Grand Final by Special Gazette S229 dated 19 August 2015,
				// as stated in Victoria Government Gazette G 34 of 22 August 2019 - http://www.gazette.vic.gov.au/gazette/Gazettes2019/GG2019G034.pdf)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (26 January is on Saturday, so there is no public holiday on that day)
					2019y / March / 11d, // Labour Day
					2019y / April / 19d, // Good Friday
					2019y / April / 20d, // Saturday before Easter Sunday
					2019y / April / 21d, // Easter Sunday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / June / 10d, // Queen's Birthday
					2019y / September / 27d, // Friday before the AFL Grand Final - the AFL announced the 2019 Grand Final for Saturday 28 September 2019 in 2018,
					// when it started the 2019 fixture process (https://www.afl.com.au/news/54281/afl-begins-2019-fixture-process)
					// (Business Victoria page for 2019: "Friday before AFL Grand Final typically falls on the last Friday in September. The exact date is subject to change based on the 2019 AFL schedule.")
					2019y / November / 5d, // Melbourne Cup
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// 2020 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2020
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/c4163dc4-4f5a-4cae-b787-43ef0fcf8d8b/download/australian_public_holidays_2020.csv)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2020a = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2020y / March / 9d, // Labour Day
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // Saturday before Easter Sunday
					2020y / April / 12d, // Easter Sunday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2020y / June / 8d, // Queen's Birthday
					2020y / September / 25d, // Friday before the AFL Grand Final - in the original fixture the Grand Final was on Saturday 26 September 2020 (https://en.wikipedia.org/wiki/2020_AFL_Grand_Final)
					// (the season was suspended from 22 March to 11 June 2020 because of COVID-19, and the AFL then mentioned several tentative dates - 24 October, and from 16 July 2020
					// "targeting the weekend of October 17" (https://www.afl.com.au/news/465501/afl-grand-final-on-collision-course-with-caulfield-cup) - but none of them was confirmed,
					// so they are not used here)
					2020y / November / 3d, // Melbourne Cup
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day
					2020y / December / 28d, // Additional Day (for Boxing Day)
				};

				// 2020 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2020
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/c4163dc4-4f5a-4cae-b787-43ef0fcf8d8b/download/australian_public_holidays_2020.csv)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2020b = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2020y / March / 9d, // Labour Day
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // Saturday before Easter Sunday
					2020y / April / 12d, // Easter Sunday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2020y / June / 8d, // Queen's Birthday
					2020y / October / 23d, // Friday before the AFL Grand Final - the AFL announced on 2 September 2020 that the Grand Final would be played at the Gabba on Saturday 24 October 2020
					// (https://www.afl.com.au/news/494986/afl-statement-on-grand-final-date-and-venue; the Victorian Government confirmed the public holiday for Friday 23 October
					// on the same day - https://www.premier.vic.gov.au/deal-done-mcg-grand-final-contract-extension - also known as "Thank You Day")
					2020y / November / 3d, // Melbourne Cup
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day
					2020y / December / 28d, // Additional Day (for Boxing Day)
				};

				// 2021 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2021
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / March / 8d, // Labour Day
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // Saturday before Easter Sunday
					2021y / April / 4d, // Easter Sunday
					2021y / April / 5d, // Easter Monday
					2021y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2021y / June / 14d, // Queen's Birthday
					2021y / September / 24d, // Friday before the AFL Grand Final - the AFL announced the 2021 Grand Final for Saturday 25 September 2021
					// (as stated on the Business Victoria page for 2021: "Friday before AFL Grand Final typically falls on the last Friday in September or the first Friday in October
					// when the AFL Grand Final is scheduled each year. The AFL have announced the 2021 Grand Final will take place on 25 September 2021.";
					// also in https://www.afl.com.au/news/560906/statement-2021-toyota-afl-grand-final-start-time; the Grand Final was moved to Perth Stadium on 31 August 2021 because of COVID-19,
					// but its date did not change - https://en.wikipedia.org/wiki/2021_AFL_Grand_Final - so neither did the public holiday in Victoria)
					2021y / November / 2d, // Melbourne Cup
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day
					2021y / December / 27d, // Additional Day (for Christmas Day)
					2021y / December / 28d, // Additional Day (for Boxing Day)
				};

				// 2022 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2022
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv,
				// which does not include one-off public holidays, e.g. National Day of Mourning)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2022a = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // Additional Day (for New Year's Day)
					2022y / January / 26d, // Australia Day
					2022y / March / 14d, // Labour Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Saturday before Easter Sunday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday
					2022y / September / 23d, // Friday before the AFL Grand Final - the AFL announced the 2022 Grand Final for Saturday 24 September 2022
					// (https://www.abc.net.au/news/2022-05-20/afl-grand-final-start-time-goes-back-to-afternoon-slot/101084386)
					2022y / November / 1d, // Melbourne Cup
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Additional Day (for Christmas Day)
				};

				// 2022 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2022
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv,
				// which does not include one-off public holidays, e.g. National Day of Mourning)
				// (Queen's Birthday rather than King's Birthday)
				const auto _2022b = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // Additional Day (for New Year's Day)
					2022y / January / 26d, // Australia Day
					2022y / March / 14d, // Labour Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Saturday before Easter Sunday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II // one-off, appointed under section 7
					2022y / September / 23d, // Friday before the AFL Grand Final - the AFL announced the 2022 Grand Final for Saturday 24 September 2022
					// (https://www.abc.net.au/news/2022-05-20/afl-grand-final-start-time-goes-back-to-afternoon-slot/101084386)
					2022y / November / 1d, // Melbourne Cup
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Additional Day (for Christmas Day)
				};

				// 2023 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2023
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // Additional Day (for New Year's Day)
					2023y / January / 26d, // Australia Day
					2023y / March / 13d, // Labour Day
					2023y / April / 7d, // Good Friday
					2023y / April / 8d, // Saturday before Easter Sunday
					2023y / April / 9d, // Easter Sunday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / June / 12d, // King's Birthday
					2023y / September / 29d, // Friday before the AFL Grand Final - the AFL announced the 2023 Grand Final for Saturday 30 September 2023
					// (https://www.espn.ph/afl/story/_/id/37667543/afl-sticks-day-grand-final-another-season, published 17 May 2023)
					2023y / November / 7d, // Melbourne Cup
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// 2024 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2024
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 11d, // Labour Day
					2024y / March / 29d, // Good Friday
					2024y / March / 30d, // Saturday before Easter Sunday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // Anzac Day
					2024y / June / 10d, // King's Birthday
					2024y / September / 27d, // Friday before the AFL Grand Final - the AFL announced the 2024 Grand Final for Saturday 28 September 2024
					// (as stated on the Business Victoria page for 2024; also in https://www.afl.com.au/news/1185171/2024-toyota-afl-grand-final-start-time)
					2024y / November / 5d, // Melbourne Cup
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// 2025 from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2025
				// (matches https://data.gov.au/data/dataset/b1bc6077-dadd-4f61-9f8c-002ab2cdff10/resource/33673aca-0857-42e5-b8f0-9981b4755686/download/australian-public-holidays-combined-2021-2025.csv,
				// which does not have a date for the Friday before the AFL Grand Final, as it was not announced yet)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day (26 January is on Sunday, so there is no public holiday on that day)
					2025y / March / 10d, // Labour Day
					2025y / April / 18d, // Good Friday
					2025y / April / 19d, // Saturday before Easter Sunday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // Anzac Day
					2025y / June / 9d, // King's Birthday
					2025y / September / 26d, // Friday before the AFL Grand Final - the AFL announced the 2025 Grand Final for Saturday 27 September 2025
					// (as stated on the Business Victoria page for 2025; also in https://www.afl.com.au/news/1341785/2025-toyota-afl-grand-final-start-time-confirmed)
					2025y / November / 4d, // Melbourne Cup
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2026 (as of 12 December 2026)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / March / 9d, // Labour Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Saturday before Easter Sunday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2026y / June / 8d, // King's Birthday
					2026y / September / 25d, // Friday before the AFL Grand Final - the AFL announced the 2026 Grand Final for Saturday 26 September 2026
					2026y / November / 3d, // Melbourne Cup
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Additional Day (for Boxing Day)
				};

				// from https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2027 (as of 12 December 2026)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 8d, // Labour Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // Saturday before Easter Sunday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 25d, // Anzac Day (no replacement holiday when Anzac Day falls on a weekend)
					2027y / June / 14d, // King's Birthday
					2027y / October / 1d, // Friday before the AFL Grand Final - the AFL announced the 2027 Grand Final for Saturday 2 October 2027
					// (https://www.afl.com.au/news/1600446/afl-confirms-start-date-for-the-2027-toyota-afl-premiership-season, published 2 September 2026,
					// the later start of the season is to accommodate the 150th anniversary Test match at the MCG; not yet on the Business Victoria page for 2027 as of 12 December 2026)
					2027y / November / 2d, // Melbourne Cup
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Additional Day (for Christmas Day)
					2027y / December / 28d, // Additional Day (for Boxing Day)
				};


				static auto _make_known_schedule_0() -> schedule // before Easter Sunday 2015
				{
					return make_known_schedule({
						_2011,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Easter Sunday 2015
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015a,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the Friday before the AFL Grand Final and Easter Sunday every year
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after the AFL Grand Final date for 2016
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after the AFL Grand Final date for 2017
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after the AFL Grand Final date for 2018
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after the AFL Grand Final date for 2019
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after Public Holidays Amendment Act 2019
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
					});
				}

				static auto _make_known_schedule_8() -> schedule // after the AFL Grand Final date for 2020
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020a,
					});
				}

				static auto _make_known_schedule_9() -> schedule // after the new AFL Grand Final date for 2020
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b,
					});
				}

				static auto _make_known_schedule_10() -> schedule // after the AFL Grand Final date for 2021
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021,
					});
				}

				static auto _make_known_schedule_11() -> schedule // after the AFL Grand Final date for 2022
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a,
					});
				}

				static auto _make_known_schedule_12() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b,
					});
				}

				static auto _make_known_schedule_13() -> schedule // after the AFL Grand Final date for 2023
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023,
					});
				}

				static auto _make_known_schedule_14() -> schedule // after the AFL Grand Final date for 2024
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024,
					});
				}

				static auto _make_known_schedule_15() -> schedule // after the AFL Grand Final date for 2025
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024, _2025,
					});
				}

				static auto _make_known_schedule_16() -> schedule // after the AFL Grand Final date for 2026
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024, _2025, _2026,
					});
				}

				static auto _make_known_schedule_17() -> schedule // after the AFL Grand Final date for 2027
				{
					return make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024, _2025, _2026, _2027,
					});
				}


				// generated schedules - one function per set of rules, with the number of the announcement which introduced it, so earlier calendar versions use the rules known at the time
				// (the period is a parameter, as the versions have different known years)
				// (there is a lot of duplication between them, which can be removed later - e.g. by building 2 from 0 and 7 from 2)
				//
				// 0 - rules from section 6 of Public Holidays Act 1993, versions 024 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/024) and 025 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/025)
				// (in force before 11 September 2019; used by the calendar versions before Easter Sunday and the Friday before the AFL Grand Final were made annual public holidays
				// on 18 August 2015) - no Easter Sunday, no Friday before the AFL Grand Final, and Christmas Day is moved when it falls on a Saturday or Sunday

				static auto _make_generated_schedule_0(
					util::years_period period
				) -> schedule
				{
					// Christmas Day and Boxing Day are adjusted together (when Christmas Day is a Sunday, Boxing Day is on the Monday, so Christmas Day moves to the Tuesday)
					const auto rules_christmas_boxing = annual_holiday_storage{
						&ChristmasDay, // (k) 25 December (Christmas Day) or the Monday after Christmas Day when Christmas Day is a Saturday or the Tuesday after Christmas Day when Christmas Day is a Sunday
						&BoxingDay, // (l) 26 December (Boxing Day), (m) the Monday after 26 December (Boxing Day) when Boxing Day is a Saturday or the Tuesday after Boxing Day when Boxing Day is a Sunday
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_christmas_boxing
						)
					};
					cal1.substitute(Following);

					// Boxing Day remains a public holiday when it is a Saturday or Sunday (an additional day is created), while Christmas Day is moved
					const auto boxing = annual_holiday_storage{
						&BoxingDay,
					};

					const auto s1 = make_holiday_schedule(
						period,
						boxing
					);

					// New Year's Day gets an additional public holiday when it falls on a Saturday or Sunday
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay, // (a) 1 January (New Year's Day), (b) the Monday after 1 January (New Year's Day) when New Year's Day is a Saturday or Sunday
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_with_additional_day
						)
					};
					cal2.add_substitutes(Following); // New Year's Day remains a public holiday

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					constexpr auto AustraliaDay = named_holiday{ January / 26d };

					const auto rules_moved = annual_holiday_storage{
						&AustraliaDay, // (c) 26 January (Australia Day) or the Monday after Australia Day when Australia Day is a Saturday or Sunday
					};

					auto cal3 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_moved
						)
					};
					cal3.substitute(Following);

					// holidays which are never on a weekend or are not moved from a weekend
					constexpr auto LabourDay = weekday_indexed_holiday{ March / Monday[2] };
					constexpr auto AnzacDay = named_holiday{ April / 25d };
					constexpr auto QueensBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the same rule as KingsBirthday in _make_generated_schedule_7 below
					constexpr auto MelbourneCup = weekday_indexed_holiday{ November / Tuesday[1] };

					const auto rules_not_moved = annual_holiday_storage{
						&LabourDay, // (d) the second Monday in March (Labour Day)
						&GoodFriday, // (e) Good Friday
						&HolySaturday, // Easter Saturday - (f) the Saturday before Easter Sunday
						&EasterMonday, // (g) Easter Monday
						&AnzacDay, // (h) 25 April (ANZAC Day)
						&QueensBirthday, // (i) the second Monday in June (the day on which the anniversary of the birthday of the Sovereign is observed)
						&MelbourneCup, // (j) the first Tuesday in November (Melbourne Cup Day)
					};

					const auto s4 = make_holiday_schedule(
						period,
						rules_not_moved
					);

					return cal1.get_schedule() | s1 | cal2.get_schedule() | cal3.get_schedule() | s4;
				}

				// 2 - as 0, plus Easter Sunday and the Friday before the AFL Grand Final, which were made annual public holidays by notices in the Government Gazette
				// from 18 August 2015 (see the history of the Act above); used by the calendar versions from 18 August 2015 to 28 August 2019
				// (Christmas Day is still moved - section 6(k) was only replaced by Public Holidays Amendment Act 2019)

				static auto _make_generated_schedule_2(
					util::years_period period
				) -> schedule
				{
					// Christmas Day and Boxing Day are adjusted together (when Christmas Day is a Sunday, Boxing Day is on the Monday, so Christmas Day moves to the Tuesday)
					const auto rules_christmas_boxing = annual_holiday_storage{
						&ChristmasDay, // (k) 25 December (Christmas Day) or the Monday after Christmas Day when Christmas Day is a Saturday or the Tuesday after Christmas Day when Christmas Day is a Sunday
						&BoxingDay, // (l) 26 December (Boxing Day), (m) the Monday after 26 December (Boxing Day) when Boxing Day is a Saturday or the Tuesday after Boxing Day when Boxing Day is a Sunday
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_christmas_boxing
						)
					};
					cal1.substitute(Following);

					// Boxing Day remains a public holiday when it is a Saturday or Sunday (an additional day is created), while Christmas Day is moved
					const auto boxing = annual_holiday_storage{
						&BoxingDay,
					};

					const auto s1 = make_holiday_schedule(
						period,
						boxing
					);

					// New Year's Day gets an additional public holiday when it falls on a Saturday or Sunday
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay, // (a) 1 January (New Year's Day), (b) the Monday after 1 January (New Year's Day) when New Year's Day is a Saturday or Sunday
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_with_additional_day
						)
					};
					cal2.add_substitutes(Following); // New Year's Day remains a public holiday

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					constexpr auto AustraliaDay = named_holiday{ January / 26d };

					const auto rules_moved = annual_holiday_storage{
						&AustraliaDay, // (c) 26 January (Australia Day) or the Monday after Australia Day when Australia Day is a Saturday or Sunday
					};

					auto cal3 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_moved
						)
					};
					cal3.substitute(Following);

					// holidays which are never on a weekend or are not moved from a weekend
					constexpr auto LabourDay = weekday_indexed_holiday{ March / Monday[2] };
					constexpr auto GrandFinalFriday = weekday_last_holiday{ September / Friday[last] }; // an approximation - see _make_generated_schedule_7 below
					constexpr auto AnzacDay = named_holiday{ April / 25d };
					constexpr auto QueensBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the same rule as KingsBirthday in _make_generated_schedule_7 below
					constexpr auto MelbourneCup = weekday_indexed_holiday{ November / Tuesday[1] };

					const auto rules_not_moved = annual_holiday_storage{
						&LabourDay, // (d) the second Monday in March (Labour Day)
						&GoodFriday, // (e) Good Friday
						&HolySaturday, // Easter Saturday - (f) the Saturday before Easter Sunday
						&EasterSunday, // appointed by the Minister by notice in the Government Gazette (not in the Act until 2019)
						&EasterMonday, // (g) Easter Monday
						&AnzacDay, // (h) 25 April (ANZAC Day)
						&QueensBirthday, // (i) the second Monday in June (the day on which the anniversary of the birthday of the Sovereign is observed)
						&GrandFinalFriday, // appointed by the Minister by notice in the Government Gazette (not in the Act until 2019) - an approximation, see _make_generated_schedule_7 below
						&MelbourneCup, // (j) the first Tuesday in November (Melbourne Cup Day)
					};

					const auto s4 = make_holiday_schedule(
						period,
						rules_not_moved
					);

					return cal1.get_schedule() | s1 | cal2.get_schedule() | cal3.get_schedule() | s4;
				}

				// 7 - the current rules (used by the calendar versions from 29 August 2019)
				//
				// rules from section 6 of Public Holidays Act 1993 (https://www.legislation.vic.gov.au/in-force/acts/public-holidays-act-1993/027)
				// (overview of all states and territories, including substitute holidays for holidays falling on a weekend: https://en.wikipedia.org/wiki/Public_holidays_in_Australia)
				// (version in force from 6 April 2020 - section 6 is the same as from 11 September 2019, when Easter Sunday (fa), the Friday before the AFL Grand Final (ia)
				// and the current Christmas Day rule (k), (ka) were inserted by Public Holidays Amendment Act 2019 - see the versions of the Act and the lists above for earlier years)
				//
				// as in NSW some holidays get an additional public holiday when they fall on a weekend (the original day remains a public holiday),
				// while Australia Day is moved (26 January is not a public holiday if it falls on a weekend)

				static auto _make_generated_schedule_7(
					util::years_period period
				) -> schedule
				{
					// holidays with an additional public holiday on the following business day if they fall on a Saturday or Sunday
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay, // (a) 1 January, (b) the Monday after New Year's Day when New Year's Day is a Saturday or Sunday
						&ChristmasDay, // (k) 25 December, (ka) the Monday after Christmas Day when Christmas Day is a Saturday or the Tuesday after Christmas Day when Christmas Day is a Sunday
						&BoxingDay, // (l) 26 December, (m) the Monday after Boxing Day when Boxing Day is a Saturday or the Tuesday after Boxing Day when Boxing Day is a Sunday
					};

					// the weekend day remains a public holiday and an additional day is added, so add_substitutes (not substitute)
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_with_additional_day
						)
					};
					cal1.add_substitutes(Following);

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					constexpr auto AustraliaDay = named_holiday{ January / 26d }; // https://en.wikipedia.org/wiki/Australia_Day - official national day of Australia, marks the 1788 landing of the First Fleet at Sydney Cove

					const auto rules_moved = annual_holiday_storage{
						&AustraliaDay, // (c) 26 January (Australia Day) or the Monday after Australia Day when Australia Day is a Saturday or Sunday
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(
							period,
							rules_moved
						)
					};
					cal2.substitute(Following);

					// holidays which are never on a weekend or are not moved from a weekend
					constexpr auto LabourDay = weekday_indexed_holiday{ March / Monday[2] }; // https://en.wikipedia.org/wiki/Labour_Day#Australia - date varies between states and territories, it is the second Monday in March in Victoria (as well as in Tasmania, where it is called Eight Hours Day) // Melbourne stonemasons won the eight-hour day in 1856 (https://en.wikipedia.org/wiki/Eight-hour_day_movement)
					constexpr auto AnzacDay = named_holiday{ April / 25d }; // https://en.wikipedia.org/wiki/Anzac_Day - national day of remembrance, marks the anniversary of the 1915 landing at Gallipoli
					constexpr auto KingsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // https://en.wikipedia.org/wiki/King's_Official_Birthday - most Australian states and territories (but not Western Australia and Queensland) observe it on the second Monday in June // was Queen's Birthday until the accession of King Charles III in September 2022
					// the same rule is used in all calendar versions, including the ones from before September 2022 (when it was Queen's Birthday):
					// section 6(i) of Public Holidays Act 1993 does not name the Sovereign ("the second Monday in June (the day on which the anniversary of the birthday of the Sovereign is observed)"),
					// so neither the date nor the Act changed - the generated dates are the same either way and no separate rule (or calendar version) is needed
					constexpr auto GrandFinalFriday = weekday_last_holiday{ September / Friday[last] }; // https://en.wikipedia.org/wiki/AFL_Grand_Final - the Grand Final is traditionally played on the last Saturday in September at the MCG
					// the Act has no rule for the date (it follows the AFL schedule, which is published one season at a time, and the date cannot be accurately predicted -
					// https://en.wikipedia.org/wiki/Public_holidays_in_Australia), so the last Friday in September is used as an approximation:
					// "Friday before AFL Grand Final typically falls on the last Friday in September" (https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2028,
					// the same note is on the Business Victoria pages for 2018, 2019, 2024, 2025, 2026 and 2027);
					// the actual date replaces the approximation in the known part when announced
					constexpr auto MelbourneCup = weekday_indexed_holiday{ November / Tuesday[1] }; // https://en.wikipedia.org/wiki/Melbourne_Cup - "the race that stops the nation", run at Flemington Racecourse // a non-metropolitan council can arrange a local holiday instead, but this calendar is for Melbourne

					const auto rules_not_moved = annual_holiday_storage{
						&LabourDay, // (d) the second Monday in March - always a Monday, so never on a weekend
						&GoodFriday, // (e) Good Friday
						&HolySaturday, // Easter Saturday - (f) the Saturday before Easter Sunday
						&EasterSunday, // (fa) Easter Sunday
						&EasterMonday, // (g) Easter Monday
						&AnzacDay, // (h) 25 April - not moved if it falls on a Saturday or Sunday
						// (Business Victoria: "ANZAC Day is commemorated on the day it falls. There is no replacement holiday when ANZAC Day falls on a weekend.")
						&KingsBirthday, // (i) the second Monday in June - always a Monday, so never on a weekend
						&GrandFinalFriday, // (ia) the Friday before the Australian Football League Grand Final - an approximation, see above
						&MelbourneCup, // (j) the first Tuesday in November - always a Tuesday, so never on a weekend
					};

					const auto s3 = make_holiday_schedule(
						period,
						rules_not_moved
					);

					return cal1.get_schedule() | cal2.get_schedule() | s3;
				}

			}


			auto make_Melbourne_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_0() +
					Melbourne::_make_generated_schedule_0(years_period{ 2012y, Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_1() +
					Melbourne::_make_generated_schedule_0(years_period{ 2016y, Epoch.get_until().year() })
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_2() +
					Melbourne::_make_generated_schedule_2(years_period{ 2016y, Epoch.get_until().year() })
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_3() +
					Melbourne::_make_generated_schedule_2(years_period{ 2017y, Epoch.get_until().year() })
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_4() +
					Melbourne::_make_generated_schedule_2(years_period{ 2018y, Epoch.get_until().year() })
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_5() +
					Melbourne::_make_generated_schedule_2(years_period{ 2019y, Epoch.get_until().year() })
				};

				auto cal6 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_6() +
					Melbourne::_make_generated_schedule_2(years_period{ 2020y, Epoch.get_until().year() })
				};

				auto cal7 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_7() +
					Melbourne::_make_generated_schedule_7(years_period{ 2020y, Epoch.get_until().year() })
				};

				auto cal8 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_8() +
					Melbourne::_make_generated_schedule_7(years_period{ 2021y, Epoch.get_until().year() })
				};

				auto cal9 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_9() +
					Melbourne::_make_generated_schedule_7(years_period{ 2021y, Epoch.get_until().year() })
				};

				auto cal10 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_10() +
					Melbourne::_make_generated_schedule_7(years_period{ 2022y, Epoch.get_until().year() })
				};

				auto cal11 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_11() +
					Melbourne::_make_generated_schedule_7(years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal12 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_12() +
					Melbourne::_make_generated_schedule_7(years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal13 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_13() +
					Melbourne::_make_generated_schedule_7(years_period{ 2024y, Epoch.get_until().year() })
				};

				auto cal14 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_14() +
					Melbourne::_make_generated_schedule_7(years_period{ 2025y, Epoch.get_until().year() })
				};

				auto cal15 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_15() +
					Melbourne::_make_generated_schedule_7(years_period{ 2026y, Epoch.get_until().year() })
				};

				auto cal16 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_16() +
					Melbourne::_make_generated_schedule_7(years_period{ 2027y, Epoch.get_until().year() })
				};

				auto cal17 = calendar{
					SaturdaySundayWeekend,
					Melbourne::_make_known_schedule_17() +
					Melbourne::_make_generated_schedule_7(years_period{ 2028y, Epoch.get_until().year() })
				};

				// for 2021, 2022, 2023, 2024, 2025 and 2026 the day of the announcement of the AFL Grand Final date is not known yet, so temporary days are used (the date was announced on or before these days) -
				// to be replaced with the days of the announcements (or the days the Business Victoria pages were updated, from archived copies);
				// they do not change any dates, as the announced dates are the same as assumed, except for 2022 (23 September rather than 30 September)
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2015y / February / 17d, std::move(cal1) }, // the day Easter Sunday 2015 was announced as a public holiday (a one-off, so the rules stay the same)
					{ 2015y / August / 18d, std::move(cal2) }, // the day the Friday before the AFL Grand Final and Easter Sunday were made annual public holidays (notice of decision) - the rules change
					{ 2015y / October / 29d, std::move(cal3) }, // the day the 2016 fixture was released, with the 2016 AFL Grand Final date (https://www.afl.com.au/news/114174/afl-fixture-no-games-week-before-finals-in-fixture-stunner)
					{ 2016y / October / 27d, std::move(cal4) }, // the day the 2017 fixture was released, with the 2017 AFL Grand Final date (https://www.afl.com.au/news/152153/afl-releases-fixture-for-2017-toyota-afl-premiership-season) - the date was also in the earlier (undated) key dates for 2017
					{ 2017y / October / 31d, std::move(cal5) }, // the day the 2018 fixture was released, with the 2018 AFL Grand Final date (https://www.sbs.com.au/news/article/premiership-tigers-rewarded-in-afl-fixture/e57cj3a99) - the date was also in the earlier (undated) key dates for 2018
					{ 2018y / November / 1d, std::move(cal6) }, // the day the 2019 fixture was released, with the 2019 AFL Grand Final date (https://www.sbs.com.au/news/article/facts-and-figures-from-the-afl-fixture/gtx14r7re) - the date was also in the earlier (undated) key dates for 2019
					{ 2019y / August / 29d, std::move(cal7) }, // the day the Public Holidays Amendment Bill 2019 was passed by Parliament (third reading in the Legislative Council, after the Legislative Assembly on 20 June 2019, https://www.legislation.vic.gov.au/bills/public-holidays-amendment-bill-2019; royal assent on 10 September 2019, commenced on 11 September 2019) - Easter Sunday and the Friday before the AFL Grand Final in the Act, Christmas Day gets an additional day - the rules change
					{ 2019y / October / 31d, std::move(cal8) }, // the day the 2020 fixture was released, with the 2020 AFL Grand Final date (https://mcg.org.au/AFL2020)
					{ 2020y / September / 2d, std::move(cal9) }, // the day the AFL announced the new date of the 2020 Grand Final (and the Victorian Government confirmed the public holiday)
					{ 2021y / March / 10d, std::move(cal10) }, // temporary - the AFL announced the 2021 Grand Final start time (with its date) on this day (https://www.afl.com.au/news/560906/statement-2021-toyota-afl-grand-final-start-time)
					{ 2022y / May / 20d, std::move(cal11) }, // temporary - the AFL announced the 2022 Grand Final start time (with its date) on this day (https://www.abc.net.au/news/2022-05-20/afl-grand-final-start-time-goes-back-to-afternoon-slot/101084386)
					// NOTE: unlike the other temporary days, this one matters - it changes the Friday before the AFL Grand Final from 30 September (assumed) to 23 September 2022,
					// and we do not know when the date was actually announced (it is not in the 2022 fixture released in December 2021, which only covered rounds 1 to 9;
					// 20 May 2022 is the earliest dated announcement found), so calendars as of earlier days might have the wrong date for the holiday
					{ 2022y / September / 11d, std::move(cal12) }, // the day National Day of Mourning was announced by the Prime Minister (as for Sydney)
					{ 2023y / May / 17d, std::move(cal13) }, // temporary - the AFL announced the 2023 Grand Final start time (with its date) on or before this day (https://www.espn.ph/afl/story/_/id/37667543/afl-sticks-day-grand-final-another-season)
					{ 2024y / August / 1d, std::move(cal14) }, // temporary - the AFL announced the 2024 Grand Final start time (with its date) on this day (https://www.afl.com.au/news/1185171/2024-toyota-afl-grand-final-start-time)
					{ 2025y / June / 12d, std::move(cal15) }, // temporary - the AFL announced the 2025 Grand Final start time (with its date) on this day (https://www.afl.com.au/news/1341785/2025-toyota-afl-grand-final-start-time-confirmed)
					{ 2026y / May / 21d, std::move(cal16) }, // temporary - "Last updated" date of the Business Victoria page for 2026 (as of 12 December 2026)
					{ 2026y / September / 2d, std::move(cal17) }, // the day the 2027 AFL Grand Final date was announced
				};
			}



			// Brisbane (Queensland, with the show holiday of the Brisbane area)
			//
			// from the Holidays Act 1983 (https://www.legislation.qld.gov.au/view/html/inforce/current/act-1983-018, the schedule has the public holidays of the State)
			// and the lists of each year at https://www.qld.gov.au/recreation/travel/holidays/public (Queensland Government; earlier lists from the Wayback Machine)
			//
			// this is the city, not the State: it has the Royal Queensland Show holiday (the Ekka, "Brisbane area only"), which is a show holiday appointed for the Brisbane area
			// each year (https://www.qld.gov.au/recreation/travel/holidays/show), and the one-off days of the Brisbane area (the G20 in 2014, the people's long weekends in 2020 and 2021);
			// the rest of Queensland has its own show holidays (on other days, area by area), so it needs a separate calendar (e.g. Queensland for the State-wide days only - to be added later)
			//
			// part-day public holidays are not here (the calendars have whole days only), but they are in the comments below, in case a calendar with them is needed:
			// Christmas Eve from 6pm to midnight, from 2019 ("From 2019, the Holidays Act 1983 provides for a part-day public holiday from 6pm to midnight on Christmas Eve")
			//
			// the Minister may substitute another day for a public holiday by a notice in the Gazette (section 3 of the Act), so a list of the next year is also published in the Gazette

			namespace Brisbane
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 0 - as of 1 January 2012, under the Holidays Act 1983 as amended in 2011 (the Queen's Birthday on the first Monday in October from 2012, Labour Day on the first Monday in May,
				//     the Queen's Diamond Jubilee on 11 June 2012 as a one-off, and the additional days for New Year's Day, Christmas Day and Boxing Day from Christmas Day 2011)
				// 1 - the Queen's Birthday back to the second Monday in June and Labour Day to the first Monday in October, from 2013 - the rules change - the Holidays and Other Legislation
				//     Amendment Bill 2012 was introduced on 21 August 2012 (https://documents.parliament.qld.gov.au/speeches/spk2012/Jarrod%20Bleijie%20spk%20Kawana%202012_08_21_38.pdf)
				//     and passed on 30 October 2012 (Act No. 28 of 2012, https://legislation.qld.gov.au/view/pdf/asmade/act-2012-028)
				// 2 - the G20 Leaders' Summit holiday on 14 November 2014 in the Brisbane area (_2014b) - announced by the State Government on 10 June 2013
				//     (https://southburnett.com.au/news2/2013/06/10/brisbane-gets-an-extra-day-off/), section 12 of the Act (https://www.legislation.qld.gov.au/view/whole/html/2015-10-22/act-1983-018)
				// 3 - Labour Day back to the first Monday in May and the Queen's Birthday to the first Monday in October, from 2016 - the rules change - announced on 17 March 2015
				//     (https://statements.qld.gov.au/statements/75603), passed on 13 October 2015 (https://statements.qld.gov.au/statements/76675)
				// 4 - Easter Sunday a public holiday, from 2017 - the rules change - announced on 31 August 2016
				//     (https://www.thenewdaily.com.au/news/state/qld/2016/08/31/queensland-government-easter-holiday), passed on 1 December 2016
				// 5 - the show holiday moved from Wednesday 12 August to Friday 14 August 2020 (_2020b), for 2020 only - announced on 21 May 2020 (https://statements.qld.gov.au/statements/89876)
				// 6 - the show holiday on Wednesday 11 August 2021 repealed (_2021b), with a day to replace it later - announced on 4 August 2021 (https://statements.qld.gov.au/statements/92867)
				// 7 - Friday 29 October 2021 to replace it (_2021c) - announced on 17 August 2021 (https://statements.qld.gov.au/statements/92959)
				// 8 - National Day of Mourning for Queen Elizabeth II on 22 September 2022 (_2022b) - announced by the Prime Minister on 11 September 2022 (as for Sydney),
				//     appointed by an amendment of the Act passed on 15 September 2022
				//
				// the known part of each version has the years up to the last one which its announcement changed (with the lists as they were after it),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version
				// (the known years agree with the rules, except for the one-offs above)

				// from https://web.archive.org/web/20160101121724/http://www.qld.gov.au/recreation/travel/holidays/public-2012/ (Queensland public holiday dates for 2012)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day
					2012y / January / 2d, // New Year's Day (additional day)
					2012y / January / 26d, // Australia Day
					2012y / April / 6d, // Good Friday
					2012y / April / 7d, // Easter Saturday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // Anzac Day
					2012y / May / 7d, // Labour Day
					2012y / June / 11d, // Queen's Diamond Jubilee
					2012y / August / 15d, // Royal Queensland Show (Brisbane area only)
					2012y / October / 1d, // Queen's Birthday
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20150619185139/https://www.qld.gov.au/recreation/travel/holidays/public (Queensland public holiday dates for 2013-2016)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day
					2013y / March / 29d, // Good Friday
					2013y / March / 30d, // Easter Saturday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // Anzac Day
					2013y / June / 10d, // Queen's Birthday
					2013y / August / 14d, // Royal Queensland Show (Brisbane area only)
					2013y / October / 7d, // Labour Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20150619185139/https://www.qld.gov.au/recreation/travel/holidays/public (Queensland public holiday dates for 2013-2016)
				const auto _2014b = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day
					2014y / April / 18d, // Good Friday
					2014y / April / 19d, // Easter Saturday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / June / 9d, // Queen's Birthday
					2014y / August / 13d, // Royal Queensland Show (Brisbane area only)
					2014y / October / 6d, // Labour Day
					2014y / November / 14d, // G20 (Brisbane area only)
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20150619185139/https://www.qld.gov.au/recreation/travel/holidays/public (Queensland public holiday dates for 2013-2016)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Easter Saturday
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day
					2015y / June / 8d, // Queen's Birthday
					2015y / August / 12d, // Royal Queensland Show (Brisbane area only)
					2015y / October / 5d, // Labour Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day
					2015y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public-2016
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 25d, // Good Friday
					2016y / March / 26d, // The day after Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / May / 2d, // Labour Day
					2016y / August / 10d, // Royal Queensland Show (Brisbane area only)
					2016y / October / 3d, // Queen's Birthday
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2017
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // New Year's Day (additional day)
					2017y / January / 26d, // Australia Day
					2017y / April / 14d, // Good Friday
					2017y / April / 15d, // The day after Good Friday
					2017y / April / 16d, // Easter Sunday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / May / 1d, // Labour Day
					2017y / August / 16d, // Royal Queensland Show (Brisbane area only)
					2017y / October / 2d, // Queen's Birthday
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2018
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 30d, // Good Friday
					2018y / March / 31d, // The day after Good Friday
					2018y / April / 1d, // Easter Sunday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / May / 7d, // Labour Day
					2018y / August / 15d, // Royal Queensland Show (Brisbane area only)
					2018y / October / 1d, // Queen's Birthday
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public-2019
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day
					2019y / April / 19d, // Good Friday
					2019y / April / 20d, // The day after Good Friday
					2019y / April / 21d, // Easter Sunday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / May / 6d, // Labour Day
					2019y / August / 14d, // Royal Queensland Show (Brisbane area only)
					2019y / October / 7d, // Queen's Birthday
					//2019y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2020
				const auto _2020b = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // The day after Good Friday
					2020y / April / 12d, // Easter Sunday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day
					2020y / May / 4d, // Labour Day
					2020y / August / 14d, // People's long weekend (the show holiday moved for 2020 only)
					2020y / October / 5d, // Queen's Birthday
					//2020y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day
					2020y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public-2021, without the day which replaced the show holiday (it was announced later, see above)
				const auto _2021b = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // The day after Good Friday
					2021y / April / 4d, // Easter Sunday
					2021y / April / 5d, // Easter Monday
					2021y / April / 26d, // Anzac Day (25 April is a Sunday)
					2021y / May / 3d, // Labour Day
					2021y / October / 4d, // Queen's Birthday
					//2021y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day
					2021y / December / 27d, // Christmas Day (additional day)
					2021y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public-2021
				const auto _2021c = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // The day after Good Friday
					2021y / April / 4d, // Easter Sunday
					2021y / April / 5d, // Easter Monday
					2021y / April / 26d, // Anzac Day (25 April is a Sunday)
					2021y / May / 3d, // Labour Day
					2021y / October / 4d, // Queen's Birthday
					2021y / October / 29d, // People's long weekend (in place of the show holiday, for 2021 only)
					//2021y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day
					2021y / December / 27d, // Christmas Day (additional day)
					2021y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2022
				const auto _2022b = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // New Year's Day (additional day)
					2022y / January / 26d, // Australia Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // The day after Good Friday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / May / 2d, // Labour Day
					2022y / August / 10d, // Royal Queensland Show (Brisbane area only)
					2022y / September / 22d, // National Day of Mourning for Her Majesty The Queen
					2022y / October / 3d, // Queen's Birthday
					//2022y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2023
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // New Year's Day (additional day)
					2023y / January / 26d, // Australia Day
					2023y / April / 7d, // Good Friday
					2023y / April / 8d, // The day after Good Friday
					2023y / April / 9d, // Easter Sunday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / May / 1d, // Labour Day
					2023y / August / 16d, // Royal Queensland Show (Brisbane area only)
					2023y / October / 2d, // King's Birthday
					//2023y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2024
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 29d, // Good Friday
					2024y / March / 30d, // The day after Good Friday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // Anzac Day
					2024y / May / 6d, // Labour Day
					2024y / August / 14d, // Royal Queensland Show (Brisbane area only)
					2024y / October / 7d, // King's Birthday
					//2024y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/queensland-public-holiday-dates-for-2025
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day
					2025y / April / 18d, // Good Friday
					2025y / April / 19d, // The day after Good Friday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // Anzac Day
					2025y / May / 5d, // Labour Day
					2025y / August / 13d, // Royal Queensland Show (Brisbane area only)
					2025y / October / 6d, // King's Birthday
					//2025y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public (as of 1 January 2027)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // The day after Good Friday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day
					2026y / May / 4d, // Labour Day
					2026y / August / 12d, // Royal Queensland Show (Brisbane area only)
					2026y / October / 5d, // King's Birthday
					//2026y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public (as of 1 January 2027)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // The day after Good Friday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 26d, // Anzac Day (25 April is a Sunday)
					2027y / May / 3d, // Labour Day
					2027y / August / 11d, // Royal Queensland Show (Brisbane area only)
					2027y / October / 4d, // King's Birthday
					//2027y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Christmas Day (additional day)
					2027y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public (as of 1 January 2027)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / January / 3d, // New Year's Day (additional day)
					2028y / January / 26d, // Australia Day
					2028y / April / 14d, // Good Friday
					2028y / April / 15d, // The day after Good Friday
					2028y / April / 16d, // Easter Sunday
					2028y / April / 17d, // Easter Monday
					2028y / April / 25d, // Anzac Day
					2028y / May / 1d, // Labour Day
					2028y / August / 16d, // Royal Queensland Show (Brisbane area only)
					2028y / October / 2d, // King's Birthday
					//2028y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				// from https://www.qld.gov.au/recreation/travel/holidays/public (as of 1 January 2027)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 26d, // Australia Day
					2029y / March / 30d, // Good Friday
					2029y / March / 31d, // The day after Good Friday
					2029y / April / 1d, // Easter Sunday
					2029y / April / 2d, // Easter Monday
					2029y / April / 25d, // Anzac Day
					2029y / May / 7d, // Labour Day
					2029y / August / 15d, // Royal Queensland Show (Brisbane area only)
					2029y / October / 1d, // King's Birthday
					//2029y / December / 24d, // Christmas Eve - 6pm to midnight only, a part-day public holiday (from 2019), so not here
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};

				static auto _make_known_schedule_0() -> schedule // versions 0 and 1
				{
					return make_known_schedule({
						_2012,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the G20 holiday
				{
					return make_known_schedule({
						_2012, _2013, _2014b,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after Labour Day back to May
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after Easter Sunday
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015, _2016,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after the show holiday moved in 2020
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015, _2016, _2017, _2018, _2019,
						_2020b,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after the show holiday repealed in 2021
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021b,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after the day to replace it
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021c,
					});
				}

				static auto _make_known_schedule_8() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014b, _2015, _2016, _2017, _2018, _2019,
						_2020b, _2021c, _2022b, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}


				// rules from the schedule of the Holidays Act 1983 (https://www.legislation.qld.gov.au/view/html/inforce/current/act-1983-018)
				// and the show holiday of the Brisbane area (https://www.qld.gov.au/recreation/travel/holidays/public: "The Royal National Agricultural (RNA) Show Day (Brisbane only)
				// is held on the Wednesday during the RNA Show period. The RNA Show commences on the first Friday in August, unless the first Friday is prior to 5 August,
				// then it commences on the second Friday of August.", so it is the first Wednesday on or after 10 August)
				//
				constexpr auto _August10 = named_holiday{ August / 10d };
				constexpr auto _ShowDay = weekday_on_or_after_holiday{ &_August10, Wednesday }; // the Royal Queensland Show (the Ekka), Brisbane area only

				// the days which all the rules have
				static auto _make_common_schedule(const years_period& period) -> schedule
				{
					// holidays with an additional public holiday on the following business day if they fall on a Saturday or Sunday (from Christmas Day 2011)
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay, // 1 January - if it falls on a Saturday or Sunday, the following Monday is also a public holiday (2 January or 3 January in the schedule)
						&ChristmasDay, // 25 December - if it falls on a Saturday, the following Monday is also a public holiday, if on a Sunday, the following Tuesday
						&BoxingDay, // 26 December - if it falls on a Saturday, the following Monday is also a public holiday, if on a Sunday, the following Tuesday
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal1.add_substitutes(Following);

					// holidays which are moved if they fall on a weekend
					constexpr auto AustraliaDay = named_holiday{ January / 26d }; // if it falls on a Saturday or Sunday, the following Monday is the public holiday instead

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AustraliaDay })
					};
					cal2.substitute(Following);

					constexpr auto AnzacDay = named_holiday{ April / 25d }; // if it falls on a Sunday, the following Monday is the public holiday instead (it stays on a Saturday)

					auto cal3 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AnzacDay })
					};
					cal3.substitute(SundayFollowing);

					// holidays which are not moved
					const auto rules_not_moved = annual_holiday_storage{
						&GoodFriday,
						&HolySaturday, // the day after Good Friday (Easter Saturday)
						&EasterMonday,
						&_ShowDay,
					};

					return cal1.get_schedule() | cal2.get_schedule() | cal3.get_schedule() | make_holiday_schedule(period, rules_not_moved);
				}

				// 0 - Labour Day on the first Monday in May, the Queen's Birthday on the first Monday in October (versions 0 and 3)
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					constexpr auto LabourDay = weekday_indexed_holiday{ May / Monday[1] };
					constexpr auto SovereignsBirthday = weekday_indexed_holiday{ October / Monday[1] }; // the Queen's Birthday (the King's Birthday from 2023)

					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &LabourDay, &SovereignsBirthday });
				}

				// 1 - the Queen's Birthday on the second Monday in June, Labour Day on the first Monday in October (versions 1 and 2)
				static auto _make_generated_schedule_1(const years_period& period) -> schedule
				{
					constexpr auto SovereignsBirthday = weekday_indexed_holiday{ June / Monday[2] };
					constexpr auto LabourDay = weekday_indexed_holiday{ October / Monday[1] };

					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &SovereignsBirthday, &LabourDay });
				}

				// 2 - as 0, with Easter Sunday (versions 4 to 8)
				static auto _make_generated_schedule_2(const years_period& period) -> schedule
				{
					constexpr auto LabourDay = weekday_indexed_holiday{ May / Monday[1] };
					constexpr auto SovereignsBirthday = weekday_indexed_holiday{ October / Monday[1] }; // the Queen's Birthday (the King's Birthday from 2023)

					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &EasterSunday, &LabourDay, &SovereignsBirthday });
				}

			}


			// Queensland's public holidays by law, with the show holiday of the Brisbane area, from 2012
			auto make_Brisbane_calendar_versions() -> calendar_versions
			{
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_0() + Brisbane::_make_generated_schedule_0(years_period{ 2013y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_0() + Brisbane::_make_generated_schedule_1(years_period{ 2013y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_2() + Brisbane::_make_generated_schedule_1(years_period{ 2015y, until }) };
				auto cal3 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_3() + Brisbane::_make_generated_schedule_0(years_period{ 2016y, until }) };
				auto cal4 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_4() + Brisbane::_make_generated_schedule_2(years_period{ 2017y, until }) };
				auto cal5 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_5() + Brisbane::_make_generated_schedule_2(years_period{ 2021y, until }) };
				auto cal6 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_6() + Brisbane::_make_generated_schedule_2(years_period{ 2022y, until }) };
				auto cal7 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_7() + Brisbane::_make_generated_schedule_2(years_period{ 2022y, until }) };
				auto cal8 = calendar{ SaturdaySundayWeekend, Brisbane::_make_known_schedule_8() + Brisbane::_make_generated_schedule_2(years_period{ 2030y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2012y / August / 21d, std::move(cal1) }, // the Holidays and Other Legislation Amendment Bill 2012 introduced
					{ 2013y / June / 10d, std::move(cal2) }, // the G20 holiday announced
					{ 2015y / March / 17d, std::move(cal3) }, // Labour Day back to May announced
					{ 2016y / August / 31d, std::move(cal4) }, // Easter Sunday announced
					{ 2020y / May / 21d, std::move(cal5) }, // the show holiday moved in 2020 announced
					{ 2021y / August / 4d, std::move(cal6) }, // the show holiday repealed in 2021 announced
					{ 2021y / August / 17d, std::move(cal7) }, // the day to replace it announced
					{ 2022y / September / 11d, std::move(cal8) }, // National Day of Mourning announced by the Prime Minister (as for Sydney)
				};
			}



			// Adelaide (South Australia)
			//
			// from the Public Holidays Act 2023 (https://www.legislation.sa.gov.au/lz?path=%2FC%2FA%2FPublic%20Holidays%20Act%202023, in operation from 1 January 2024)
			// and the Holidays Act 1910 before it (which it repealed), and the lists of each year at https://www.safework.sa.gov.au/resources/public-holidays
			// (SafeWork SA, the South Australian Government; earlier lists from the Wayback Machine)
			//
			// the public holidays are the same in the whole State (Adelaide Cup Day too, which is not only for Adelaide), so this is South Australia;
			// the Governor may proclaim a day for a district or locality only (section 5 of the Act), none of which is here
			//
			// part-day public holidays are not here (the calendars have whole days only), but they are in the comments below, in case a calendar with them is needed:
			// Christmas Eve and New Year's Eve from 7pm to midnight, from 2012 (section 4 of the Act now)
			//
			// under the Holidays Act 1910 every Sunday was nominally a public holiday (and a bank holiday), so the lists before 2024 have the days on which a holiday was observed;
			// all Sundays and public holidays are bank holidays, when all ADIs must be closed (section 7 of the Act) - which matters for the financial calendars

			namespace Adelaide
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 0 - as of 1 January 2012, under the Holidays Act 1910 (with Adelaide Cup Day on the second Monday in March by a proclamation each year since 2006)
				// 1 - National Day of Mourning for Queen Elizabeth II on 22 September 2022 (_2022b) - announced by the Prime Minister on 11 September 2022 (as for Sydney),
				//     and by the Premier on 12 September 2022 (https://www.retail.org.au/wp-content/uploads/SA-22-September-Press-release.pdf),
				//     proclaimed on 16 September 2022 (https://www.governmentgazette.sa.gov.au/2022/September/2022_066.pdf)
				// 2 - the Public Holidays Act 2023, from 2024 (Easter Sunday, and Christmas Day and the other days on a weekend stay public holidays, with an additional day) - the rules change -
				//     passed on 30 November 2023 (https://www.safework.sa.gov.au/news-and-alerts/news/news/2023/locking-in-christmas-day-as-a-public-holiday)
				//
				// the known part of each version has the years up to the last one which its announcement changed (with the lists as they were after it),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version
				// (the known years agree with the rules, except for the one-off above and the Sundays, which the lists have or not)

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year's Day (observed, 1 January is a Sunday)
					2012y / January / 26d, // Australia Day
					2012y / March / 12d, // Adelaide Cup Day
					2012y / April / 6d, // Good Friday
					2012y / April / 7d, // Easter Saturday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // Anzac Day
					2012y / June / 11d, // Queen's Birthday / Volunteer's Day
					2012y / October / 1d, // Labour Day
					//2012y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day / Proclamation Day
					//2012y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day (observed, 26 January is a Saturday)
					2013y / March / 11d, // Adelaide Cup Day
					2013y / March / 29d, // Good Friday
					2013y / March / 30d, // Easter Saturday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // Anzac Day
					2013y / June / 10d, // Queen's Birthday / Volunteer's Day
					2013y / October / 7d, // Labour Day
					//2013y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day / Proclamation Day
					//2013y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2014y / March / 10d, // Adelaide Cup Day
					2014y / April / 18d, // Good Friday
					2014y / April / 19d, // Easter Saturday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / June / 9d, // Queen's Birthday / Volunteer's Day
					2014y / October / 6d, // Labour Day
					//2014y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day / Proclamation Day
					//2014y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / March / 9d, // Adelaide Cup Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Easter Saturday
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day
					2015y / June / 8d, // Queen's Birthday / Volunteer's Day
					2015y / October / 5d, // Labour Day
					//2015y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day / Proclamation Day (observed, 26 December is a Saturday)
					//2015y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 14d, // March public holiday (Adelaide Cup Day)
					2016y / March / 25d, // Good Friday
					2016y / March / 26d, // The day after Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / June / 13d, // Queen's Birthday and Volunteer's Day
					2016y / October / 3d, // Labour Day
					//2016y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2016y / December / 26d, // Christmas Day (observed, 25 December is a Sunday)
					2016y / December / 27d, // Proclamation Day public holiday
					//2016y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day (observed, 1 January is a Sunday)
					2017y / January / 26d, // Australia Day
					2017y / March / 13d, // March public holiday (Adelaide Cup Day)
					2017y / April / 14d, // Good Friday
					2017y / April / 15d, // The day after Good Friday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / June / 12d, // Queen's Birthday and Volunteer's Day
					2017y / October / 2d, // Labour Day
					//2017y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Proclamation Day public holiday
					//2017y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 12d, // March public holiday (Adelaide Cup Day)
					2018y / March / 30d, // Good Friday
					2018y / March / 31d, // The day after Good Friday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / June / 11d, // Queen's Birthday and Volunteer's Day
					2018y / October / 1d, // Labour Day
					//2018y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Proclamation Day public holiday
					//2018y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (observed, 26 January is a Saturday)
					2019y / March / 11d, // March public holiday (Adelaide Cup Day)
					2019y / April / 19d, // Good Friday
					2019y / April / 20d, // The day after Good Friday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / June / 10d, // Queen's Birthday and Volunteer's Day
					2019y / October / 7d, // Labour Day
					//2019y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Proclamation Day public holiday
					//2019y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021) (it has Friday 26 December for Christmas Day, a typo: https://web.archive.org/web/20200503172853/https://www.safework.sa.gov.au/resources/public-holidays has Friday 25 December)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2020y / March / 9d, // March public holiday (Adelaide Cup Day)
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // The day after Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day
					2020y / June / 8d, // Queen's Birthday and Volunteer's Day
					2020y / October / 5d, // Labour Day
					//2020y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Proclamation Day public holiday (observed, 26 December is a Saturday)
					//2020y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf (SafeWork SA, Public holidays 2007-2021)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / March / 8d, // March public holiday (Adelaide Cup Day)
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // The day after Good Friday
					2021y / April / 5d, // Easter Monday
					2021y / April / 26d, // Anzac Day (observed, 25 April is a Sunday)
					2021y / June / 14d, // Queen's Birthday and Volunteer's Day
					2021y / October / 4d, // Labour Day
					//2021y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2021y / December / 27d, // Christmas Day (observed, 25 December is a Saturday)
					2021y / December / 28d, // Proclamation Day public holiday (observed)
					//2021y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/20220127000616/https://www.safework.sa.gov.au/resources/public-holidays (SafeWork SA, as of 27 January 2022)
				const auto _2022a = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (observed, 1 January is a Saturday)
					2022y / January / 26d, // Australia Day
					2022y / March / 14d, // Adelaide Cup Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday / Volunteer's Day
					2022y / October / 3d, // Labour Day
					//2022y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2022y / December / 26d, // Christmas Day (observed, 25 December is a Sunday)
					2022y / December / 27d, // Boxing Day / Proclamation Day (observed)
					//2022y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/20220127000616/https://www.safework.sa.gov.au/resources/public-holidays (SafeWork SA, as of 27 January 2022), with National Day of Mourning
				const auto _2022b = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (observed, 1 January is a Saturday)
					2022y / January / 26d, // Australia Day
					2022y / March / 14d, // Adelaide Cup Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday / Volunteer's Day
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II
					2022y / October / 3d, // Labour Day
					//2022y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2022y / December / 26d, // Christmas Day (observed, 25 December is a Sunday)
					2022y / December / 27d, // Boxing Day / Proclamation Day (observed)
					//2022y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/20230127115636/https://www.safework.sa.gov.au/resources/public-holidays (SafeWork SA, as of 27 January 2023)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // New Year's Day (additional day)
					2023y / January / 26d, // Australia Day
					2023y / March / 13d, // Adelaide Cup Day
					2023y / April / 7d, // Good Friday
					2023y / April / 8d, // Easter Saturday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / June / 12d, // King's Birthday
					2023y / October / 2d, // Labour Day
					//2023y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Proclamation Day public holiday and Boxing Day
					//2023y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/20240509020504/https://www.safework.sa.gov.au/resources/public-holidays (SafeWork SA, as of 9 May 2024)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 11d, // Adelaide Cup Day
					2024y / March / 29d, // Good Friday
					2024y / March / 30d, // Easter Saturday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // ANZAC Day
					2024y / June / 10d, // King's Birthday
					2024y / October / 7d, // Labour Day
					//2024y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Proclamation Day holiday
					//2024y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://web.archive.org/web/20240509020504/https://www.safework.sa.gov.au/resources/public-holidays (SafeWork SA, as of 9 May 2024)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day public holiday
					2025y / March / 10d, // Adelaide Cup Day
					2025y / April / 18d, // Good Friday
					2025y / April / 19d, // Easter Saturday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // ANZAC Day
					2025y / June / 9d, // King's Birthday
					2025y / October / 6d, // Labour Day
					//2025y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Proclamation Day holiday and Boxing Day
					//2025y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://www.safework.sa.gov.au/resources/public-holidays (as of 1 January 2027)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / March / 9d, // Adelaide Cup Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Easter Saturday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // ANZAC Day
					2026y / June / 8d, // King's Birthday
					2026y / October / 5d, // Labour Day
					//2026y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Proclamation Day holiday
					2026y / December / 28d, // additional public holiday for Proclamation Day
					//2026y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://www.safework.sa.gov.au/resources/public-holidays (as of 1 January 2027)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 8d, // Adelaide Cup Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // Easter Saturday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 25d, // ANZAC Day
					2027y / June / 14d, // King's Birthday
					2027y / October / 4d, // Labour Day
					//2027y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Proclamation Day holiday
					2027y / December / 27d, // additional public holiday for Christmas Day
					2027y / December / 28d, // additional public holiday for Proclamation Day
					//2027y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://www.safework.sa.gov.au/resources/public-holidays (as of 1 January 2027)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / January / 3d, // New Year's Day (additional day)
					2028y / January / 26d, // Australia Day
					2028y / March / 13d, // Adelaide Cup Day
					2028y / April / 14d, // Good Friday
					2028y / April / 15d, // Easter Saturday
					2028y / April / 16d, // Easter Sunday
					2028y / April / 17d, // Easter Monday
					2028y / April / 25d, // ANZAC Day
					2028y / June / 12d, // King's Birthday
					2028y / October / 2d, // Labour Day
					//2028y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Proclamation Day
					//2028y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				// from https://www.safework.sa.gov.au/resources/public-holidays (as of 1 January 2027)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 26d, // Australia Day
					2029y / March / 12d, // Adelaide Cup Day
					2029y / March / 30d, // Good Friday
					2029y / March / 31d, // Easter Saturday
					2029y / April / 1d, // Easter Sunday
					2029y / April / 2d, // Easter Monday
					2029y / April / 25d, // ANZAC Day
					2029y / June / 11d, // King's Birthday
					2029y / October / 1d, // Labour Day
					//2029y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Proclamation Day
					//2029y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2012), so not here
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2012,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the Public Holidays Act 2023
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}


				constexpr auto _AustraliaDay = named_holiday{ January / 26d };
				constexpr auto _AnzacDay = named_holiday{ April / 25d };
				constexpr auto _AdelaideCupDay = weekday_indexed_holiday{ March / Monday[2] };
				constexpr auto _SovereignsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the Queen's Birthday and Volunteer's Day (the King's Birthday from 2023)
				constexpr auto _LabourDay = weekday_indexed_holiday{ October / Monday[1] };
				constexpr auto _ProclamationDayHoliday = named_holiday{ December / 26d }; // Proclamation Day is 28 December, but its holiday is on 26 December (Boxing Day)

				// 0 - the Holidays Act 1910, as the lists of SafeWork SA describe it (https://web.archive.org/web/2021/https://safework.sa.gov.au/__data/assets/pdf_file/0007/235474/Public-Holidays-since-2007.pdf):
				// New Year's Day, Australia Day, Christmas Day and Boxing Day / Proclamation Day on a Saturday are moved to the following Monday, and on a Sunday are observed on the following
				// Monday (Proclamation Day on the Tuesday when Christmas Day is on the Monday), Anzac Day on a Sunday is observed on the following Monday, but stays on a Saturday
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					const auto rules_moved = annual_holiday_storage{
						&NewYearsDay,
						&_AustraliaDay,
						&ChristmasDay,
						&_ProclamationDayHoliday,
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_moved)
					};
					cal1.substitute(Following);

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &_AnzacDay })
					};
					cal2.substitute(SundayFollowing);

					const auto rules_not_moved = annual_holiday_storage{
						&_AdelaideCupDay,
						&GoodFriday,
						&HolySaturday, // Easter Saturday
						&EasterMonday,
						&_SovereignsBirthday,
						&_LabourDay,
					};

					return cal1.get_schedule() | cal2.get_schedule() | make_holiday_schedule(period, rules_not_moved);
				}

				// 1 - section 3 of the Public Holidays Act 2023: New Year's Day and Christmas Day on a Saturday or a Sunday stay public holidays, with the following Monday in addition,
				// the Proclamation Day holiday on a Saturday with the following Monday, on a Sunday or a Monday with the following Tuesday; Australia Day on a Saturday or a Sunday
				// is moved to the following Monday; Anzac Day is not moved (and has no additional day)
				static auto _make_generated_schedule_1(const years_period& period) -> schedule
				{
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay, // (a), (2)
						&ChristmasDay, // (k), (2)
						&_ProclamationDayHoliday, // (l), (3)
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal1.add_substitutes(Following);

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &_AustraliaDay }) // (b), (4)
					};
					cal2.substitute(Following);

					const auto rules_not_moved = annual_holiday_storage{
						&_AdelaideCupDay, // (c)
						&GoodFriday, // (d)
						&HolySaturday, // (e) Easter Saturday
						&EasterSunday, // (f)
						&EasterMonday, // (g)
						&_AnzacDay, // (h)
						&_SovereignsBirthday, // (i)
						&_LabourDay, // (j)
					};

					return cal1.get_schedule() | cal2.get_schedule() | make_holiday_schedule(period, rules_not_moved);
				}

			}


			// South Australia's public holidays by law, from 2012
			auto make_Adelaide_calendar_versions() -> calendar_versions
			{
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Adelaide::_make_known_schedule_0() + Adelaide::_make_generated_schedule_0(years_period{ 2013y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Adelaide::_make_known_schedule_1() + Adelaide::_make_generated_schedule_0(years_period{ 2023y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Adelaide::_make_known_schedule_2() + Adelaide::_make_generated_schedule_1(years_period{ 2030y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2022y / September / 11d, std::move(cal1) }, // National Day of Mourning announced by the Prime Minister (as for Sydney)
					{ 2023y / November / 30d, std::move(cal2) }, // the Public Holidays Act 2023 passed
				};
			}



			// Perth (Western Australia)
			//
			// from the Public and Bank Holidays Act 1972 (https://www.legislation.wa.gov.au/legislation/statutes.nsf/law_a646.html, the Second Schedule has the public holidays)
			// and the lists of each year at https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia
			// (Western Australian Government; earlier lists on the pages of the Department of Commerce, from the Wayback Machine)
			//
			// this is Perth and most of the State: some regional areas hold the King's (Queen's) Birthday on another date (from 2028, Show Day), which is then
			// an ordinary working day there (e.g. Karratha and Port Hedland in August), so they would need calendars of their own (to be added later, if needed)
			//
			// the King's (Queen's) Birthday is appointed for each year by a proclamation published in the Government Gazette at least 3 weeks before the day
			// (it was "based on the dates of the Term 3 school holidays and the Royal Show"), the lists give it a few years ahead ("to be confirmed upon gazettal");
			// the rules below use the last Monday in September for it, which is the day in all the years from 2013 to 2027 except 2024 (23 September) - a best guess;
			// from 2028 Show Day takes its place (the King's Birthday moves to June), "to be set by proclamation to coincide with the first Monday of the September/October school holidays",
			// for which the rules use the last Monday in September too (the day the lists give for 2028 and 2029, to be confirmed)

			namespace Perth
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 0 - as of 1 January 2012, under the Public and Bank Holidays Act 1972
				// 1 - Easter Sunday a public holiday, from 2022 - the rules change - by the Industrial Relations Legislation Amendment Act 2021, Part 6 (No. 30 of 2021),
				//     assented to on 22 December 2021 and in operation from 12 February 2022 (https://www.legislation.wa.gov.au/legislation/prod/filestore.nsf/FileURL/mrdoc_44571.pdf/$FILE/Public%20and%20Bank%20Holidays%20Act%201972%20-%20[02-g0-00].pdf)
				// 2 - National Day of Mourning for Queen Elizabeth II on 22 September 2022 (_2022b) - announced by the Prime Minister on 11 September 2022 (as for Sydney),
				//     proclaimed as a special public holiday in Western Australia
				// 3 - the Public and Bank Holiday Amendment Act 2026, from 2028 (Labour Day on the second Monday in March, the third in a State general election year,
				//     Easter Saturday, the King's Birthday on the second Monday in June, Show Day, Western Australia Day on the second Monday in November) - the rules change -
				//     introduced in September 2025, it passed the Legislative Assembly on 23 October 2025, but the Legislative Council only in October 2026, so the version is
				//     from its passage through Parliament (https://www.wa.gov.au/government/media-statements/Cook%20Labor%20Government/Laws-pass-Parliament-to-deliver-two-new-public-holidays-for-WA-20261021)
				//
				// the known part of each version has the years which the list had when the version came (the current year and the next 2, e.g. 2011 to 2013 as of 2012),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version
				// (the known years agree with the rules, except for the one-off above and the King's (Queen's) Birthday in 2012 and 2024)

				// from https://web.archive.org/web/20120302031743/http://www.commerce.wa.gov.au/LabourRelations/Content/Employers/Pay_rates_leave_and_conditions/Public_holidays_in_Western_Aus.html (Department of Commerce, as of 2 March 2012)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day
					2012y / January / 2d, // New Year's Day (additional day)
					2012y / January / 26d, // Australia Day
					2012y / March / 5d, // Labour Day
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // Anzac Day
					2012y / June / 4d, // Foundation Day (Western Australia Day from 2012)
					2012y / October / 1d, // Queen's Birthday
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20130113152709/http://www.commerce.wa.gov.au/LabourRelations/Content/Employers/Pay_rates_leave_and_conditions/Public_holidays_in_Western_Aus.html (Department of Commerce, as of 13 January 2013)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day (26 January is a Saturday)
					2013y / March / 4d, // Labour Day
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // Anzac Day
					2013y / June / 3d, // Western Australia Day
					2013y / September / 30d, // Queen's Birthday
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20140705123148/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (Department of Commerce, as of 5 July 2014)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (26 January is a Sunday)
					2014y / March / 3d, // Labour Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / June / 2d, // Western Australia Day
					2014y / September / 29d, // Queen's Birthday
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20140705123148/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (Department of Commerce, as of 5 July 2014)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / March / 2d, // Labour Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day
					2015y / April / 27d, // Anzac Day (additional day)
					2015y / June / 1d, // Western Australia Day
					2015y / September / 28d, // Queen's Birthday
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day
					2015y / December / 28d, // Boxing Day (additional day)
				};

				// from https://web.archive.org/web/20140705123148/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (Department of Commerce, as of 5 July 2014)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 7d, // Labour Day
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / June / 6d, // Western Australia Day
					2016y / September / 26d, // Queen's Birthday
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // Boxing Day and Christmas Day (additional day)
					2016y / December / 27d, // Boxing Day (additional day)
				};

				// from https://web.archive.org/web/20170228094417/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (as of 28 February 2017)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // New Year's Day (additional day)
					2017y / January / 26d, // Australia Day
					2017y / March / 6d, // Labour Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / June / 5d, // Western Australia Day
					2017y / September / 25d, // Queen's Birthday
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20170228094417/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (as of 28 February 2017)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 5d, // Labour Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / June / 4d, // Western Australia Day
					2018y / September / 24d, // Queen's Birthday
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20200115121938/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (as of 15 January 2020)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (26 January is a Saturday)
					2019y / March / 4d, // Labour Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / June / 3d, // Western Australia Day
					2019y / September / 30d, // Queen's Birthday
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20200115121938/http://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia (as of 15 January 2020)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (26 January is a Sunday)
					2020y / March / 2d, // Labour Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day
					2020y / April / 27d, // Anzac Day (additional day)
					2020y / June / 1d, // Western Australia Day
					2020y / September / 28d, // Queen's Birthday
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day
					2020y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia ("Previous years public holiday dates", as of 1 January 2027)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / March / 1d, // Labour Day
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday
					2021y / April / 25d, // Anzac Day
					2021y / April / 26d, // Anzac Day (additional day)
					2021y / June / 7d, // Western Australia Day
					2021y / September / 27d, // Queen's Birthday
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day
					2021y / December / 27d, // Christmas Day (additional day)
					2021y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia ("Previous years public holiday dates", as of 1 January 2027), without National Day of Mourning
				const auto _2022a = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // New Year's Day (additional day)
					2022y / January / 26d, // Australia Day
					2022y / March / 7d, // Labour Day
					2022y / April / 15d, // Good Friday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 6d, // Western Australia Day
					2022y / September / 26d, // Queen's Birthday
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day and Christmas Day (additional day)
					2022y / December / 27d, // Boxing Day (additional day)
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia ("Previous years public holiday dates", as of 1 January 2027)
				const auto _2022b = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // New Year's Day (additional day)
					2022y / January / 26d, // Australia Day
					2022y / March / 7d, // Labour Day
					2022y / April / 15d, // Good Friday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / June / 6d, // Western Australia Day
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II (proclaimed as a special public holiday)
					2022y / September / 26d, // Queen's Birthday
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day and Christmas Day (additional day)
					2022y / December / 27d, // Boxing Day (additional day)
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia ("Previous years public holiday dates", as of 1 January 2027)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // New Year's Day (additional day)
					2023y / January / 26d, // Australia Day
					2023y / March / 6d, // Labour Day
					2023y / April / 7d, // Good Friday
					2023y / April / 9d, // Easter Sunday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / June / 5d, // Western Australia Day
					2023y / September / 25d, // King's Birthday
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia ("Previous years public holiday dates", as of 1 January 2027)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 4d, // Labour Day
					2024y / March / 29d, // Good Friday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // Anzac Day
					2024y / June / 3d, // Western Australia Day
					2024y / September / 23d, // King's Birthday
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia ("Previous years public holiday dates", as of 1 January 2027)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day (26 January is a Sunday)
					2025y / March / 3d, // Labour Day
					2025y / April / 18d, // Good Friday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // Anzac Day
					2025y / June / 2d, // Western Australia Day
					2025y / September / 29d, // King's Birthday
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia (as of 1 January 2027)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / March / 2d, // Labour Day
					2026y / April / 3d, // Good Friday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day
					2026y / April / 27d, // Anzac Day (additional day)
					2026y / June / 1d, // Western Australia Day
					2026y / September / 28d, // King's Birthday
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia (as of 1 January 2027)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 1d, // Labour Day
					2027y / March / 26d, // Good Friday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 25d, // Anzac Day
					2027y / April / 26d, // Anzac Day (additional day)
					2027y / June / 7d, // Western Australia Day
					2027y / September / 27d, // King's Birthday
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Christmas Day (additional day)
					2027y / December / 28d, // Boxing Day (additional day)
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia (as of 1 January 2027)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / January / 3d, // New Year's Day (additional day)
					2028y / January / 26d, // Australia Day
					2028y / March / 13d, // Labour Day
					2028y / April / 14d, // Good Friday
					2028y / April / 15d, // Easter Saturday
					2028y / April / 16d, // Easter Sunday
					2028y / April / 17d, // Easter Monday
					2028y / April / 25d, // Anzac Day
					2028y / June / 12d, // King's Birthday
					2028y / September / 25d, // Show Day (to be confirmed once appointed by proclamation)
					2028y / November / 13d, // Western Australia Day
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				// from https://www.wa.gov.au/service/employment/workplace-arrangements/public-holidays-western-australia (as of 1 January 2027)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 26d, // Australia Day
					2029y / March / 19d, // Labour Day (the third Monday in March, as 2029 is a State general election year)
					2029y / March / 30d, // Good Friday
					2029y / March / 31d, // Easter Saturday
					2029y / April / 1d, // Easter Sunday
					2029y / April / 2d, // Easter Monday
					2029y / April / 25d, // Anzac Day
					2029y / June / 11d, // King's Birthday
					2029y / September / 24d, // Show Day (to be confirmed once appointed by proclamation)
					2029y / November / 12d, // Western Australia Day
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};

				static auto _make_known_schedule_0() -> schedule // the list as of July 2011 had 2012 and 2013 (https://web.archive.org/web/20110706123128/http://www.commerce.wa.gov.au/LabourRelations/Content/Employers/Pay_rates_leave_and_conditions/Public_holidays_in_Western_Aus.html)
				{
					return make_known_schedule({
						_2012, _2013,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Easter Sunday (the list as of December 2021 had 2021 to 2023: https://web.archive.org/web/20211207210941/https://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia)
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after National Day of Mourning (the list as of September 2022 had 2022 to 2024: https://web.archive.org/web/20220929033714/https://www.commerce.wa.gov.au/labour-relations/public-holidays-western-australia)
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after the Public and Bank Holiday Amendment Act 2026
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}


				constexpr auto _September30 = named_holiday{ September / 30d };
				constexpr auto _LastMondayInSeptember = weekday_on_or_before_holiday{ &_September30, Monday };

				// the Public and Bank Holidays Act 1972, the Second Schedule (as described on the list pages):
				// "When New Year's Day, Anzac Day, or Christmas Day falls on a Saturday or Sunday the next following Monday is also a public holiday.
				// When Boxing Day falls on a Saturday the next following Monday is also a public holiday, and when Boxing Day falls on a Sunday or Monday the next following Tuesday is also a public holiday.
				// When 26 January (Australia Day) falls on a Saturday or Sunday, the first Monday following 26 January is the public holiday."
				//
				// the days which all the rules have
				static auto _make_common_schedule(const years_period& period) -> schedule
				{
					constexpr auto AnzacDay = named_holiday{ April / 25d };

					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay,
						&AnzacDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal1.add_substitutes(Following);

					constexpr auto AustraliaDay = named_holiday{ January / 26d };

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AustraliaDay })
					};
					cal2.substitute(Following);

					const auto rules_not_moved = annual_holiday_storage{
						&GoodFriday,
						&EasterMonday,
						&_LastMondayInSeptember, // the King's (Queen's) Birthday before 2028, Show Day from 2028 - both by proclamation, so a best guess (see above)
					};

					return cal1.get_schedule() | cal2.get_schedule() | make_holiday_schedule(period, rules_not_moved);
				}

				// 0 - before 2022 (and 2028)
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					constexpr auto LabourDay = weekday_indexed_holiday{ March / Monday[1] }; // "Monday on or first Monday following 1 March"
					constexpr auto WesternAustraliaDay = weekday_indexed_holiday{ June / Monday[1] }; // "Monday on or first Monday following 1 June" (Foundation Day before 2012)

					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &LabourDay, &WesternAustraliaDay });
				}

				// 1 - as 0, with Easter Sunday (from 2022)
				static auto _make_generated_schedule_1(const years_period& period) -> schedule
				{
					constexpr auto LabourDay = weekday_indexed_holiday{ March / Monday[1] };
					constexpr auto WesternAustraliaDay = weekday_indexed_holiday{ June / Monday[1] };

					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &EasterSunday, &LabourDay, &WesternAustraliaDay });
				}

				// 2 - from 2028 (the Public and Bank Holiday Amendment Act 2026)
				static auto _make_generated_schedule_2(const years_period& period) -> schedule
				{
					constexpr auto KingsBirthday = weekday_indexed_holiday{ June / Monday[2] };
					constexpr auto WesternAustraliaDay = weekday_indexed_holiday{ November / Monday[2] };

					// Labour Day on the second Monday in March, except in a State general election year, when it is on the third Monday in March;
					// the elections are every 4 years (fixed terms), on the second Saturday in March (2025, 2029, ...), so a year after a leap year (assumed for the years after 2029)
					auto labour_days = schedule::dates{};
					for (auto y = period.get_from(); y <= period.get_until(); ++y)
						labour_days.insert(year_month_day{ y / March / Monday[static_cast<int>(y) % 4 == 1 ? 3 : 2] });
					const auto labour_day_schedule = schedule{
						days_period{ period.get_from() / FirstDayOfJanuary, period.get_until() / LastDayOfDecember },
						std::move(labour_days)
					};

					return _make_common_schedule(period) | labour_day_schedule |
						make_holiday_schedule(period, annual_holiday_storage{ &HolySaturday, &EasterSunday, &KingsBirthday, &WesternAustraliaDay });
				}

			}


			// Western Australia's public holidays by law, in Perth, from 2012
			auto make_Perth_calendar_versions() -> calendar_versions
			{
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Perth::_make_known_schedule_0() + Perth::_make_generated_schedule_0(years_period{ 2014y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Perth::_make_known_schedule_1() + Perth::_make_generated_schedule_1(years_period{ 2024y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Perth::_make_known_schedule_2() + Perth::_make_generated_schedule_1(years_period{ 2025y, until }) };
				auto cal3 = calendar{ SaturdaySundayWeekend, Perth::_make_known_schedule_3() + Perth::_make_generated_schedule_2(years_period{ 2030y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2021y / December / 22d, std::move(cal1) }, // the Industrial Relations Legislation Amendment Act 2021 assented to (Easter Sunday)
					{ 2022y / September / 11d, std::move(cal2) }, // National Day of Mourning announced by the Prime Minister (as for Sydney)
					{ 2026y / October / 21d, std::move(cal3) }, // the Public and Bank Holiday Amendment Act 2026 passed Parliament
				};
			}



			// Canberra (Australian Capital Territory)
			//
			// from the Holidays Act 1958 (https://www.legislation.act.gov.au/a/1958-19/) and the lists of each year at
			// https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving (ACT Government; earlier lists on the pages of the Chief Minister's directorate, from the Wayback Machine)
			//
			// Australia/Canberra and Australia/ACT are links to Australia/Sydney in tzdata, but the Territory has its own holidays, so here it is a calendar of its own
			// (our names name places, they do not have to follow the links of tzdata)
			//
			// the bank holiday on the first Monday in August (section 4 of the Act) is not a public holiday, so it is not here (as the Bank Holiday for Sydney)
			//
			// Family & Community Day (from 2010 to 2017) was on the first Monday of the September/October school holidays (the second one when that was Labour Day),
			// declared for each year; the rules below use the last Monday in September for it, which is the day in all the years from 2013 to 2017, but not 2012 (8 October) - a best guess
			//
			// the Holidays (Anzac Day) Amendment Bill 2026 (introduced on 21 October 2026) would keep 25 April a public holiday on a Saturday or a Sunday, with the following Monday as well
			// (https://region.com.au/?p=1009610) - not passed yet, so not in the rules below

			namespace Canberra
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 0 - as of 1 January 2012, under the Holidays Act 1958 (the list of 2012 had Sunday 1 January declared an additional public holiday)
				// 1 - the Holidays Amendment Act 2014 (A2014-28), notified on 18 August 2014 - New Year's Day, Christmas Day and Boxing Day on a Saturday or a Sunday stay public holidays,
				//     with an additional day (before, they were moved) - the rules change (the list notes "Since August 2014, where 1 January (New Year's Day) falls on a Saturday or Sunday,
				//     there is an additional public holiday on the Monday")
				// 2 - Easter Sunday, from 2016 - announced by the ACT Government on 22 August 2015, then the Holidays Amendment Act 2015 (A2015-51, commenced on 26 November 2015) - the rules change
				// 3 - Reconciliation Day, from 2018, in place of Family & Community Day - the Holidays (Reconciliation Day) Amendment Act 2017 (A2017-29) passed on 14 September 2017 - the rules change
				// 4 - Monday 27 April 2020, in addition to Anzac Day on Saturday 25 April 2020 - announced on 6 December 2019
				//     (https://www.cmtedd.act.gov.au/open_government/inform/act_government_media_releases/suzanne-orr-mla-media-releases/2019/additional-public-holiday-for-the-act-in-2020)
				// 5 - Sunday 25 April 2021, in addition to Anzac Day observed on Monday 26 April 2021 - declared on 12 March 2021 (https://legislation.act.gov.au/ni/2021-154/)
				// 6 - National Day of Mourning for Queen Elizabeth II on 22 September 2022 - announced by the Prime Minister on 11 September 2022 (as for Sydney), declared in the ACT on 13 September 2022
				// 7 - Anzac Day 2026 observed on Monday 27 April (and not on Saturday 25 April) - announced on 1 December 2025
				//     (https://www.cmtedd.act.gov.au/open_government/inform/act_government_media_releases/michael-pettersson-mla-media-releases/2025/monday-public-holiday-confirmed-for-anzac-day-2026)
				// 8 - both Saturday 25 April 2026 and Monday 27 April 2026 - announced on 24 March 2026
				//     (https://www.cmtedd.act.gov.au/open_government/inform/act_government_media_releases/barr/2026/act-to-align-with-nsw-on-anzac-day-public-holidays)
				// 9 - Sunday 25 April 2027, in addition to Anzac Day observed on Monday 26 April 2027 - declared on 13 August 2026 (https://legislation.act.gov.au/ni/2026-387/)
				//
				// the known part of each version has the years up to the last one which its announcement changed (with the lists as they are now, except _2026a),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version
				// (the known years agree with the rules, except for the one-offs above, Family & Community Day in 2012 and the Sundays, which the lists have or not)

				// from https://web.archive.org/web/20120106002523/http://www.cmd.act.gov.au/communication/holidays (Chief Minister and Cabinet Directorate, last updated on 13 December 2011)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day (declared an additional public holiday, 1 January is a Sunday)
					2012y / January / 2d, // New Year's Day (observed, 1 January is a Sunday)
					2012y / January / 26d, // Australia Day
					2012y / March / 12d, // Canberra Day
					2012y / April / 6d, // Good Friday
					2012y / April / 7d, // Easter Saturday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // Anzac Day
					2012y / June / 11d, // Queen's Birthday
					2012y / October / 1d, // Labour Day
					2012y / October / 8d, // Family & Community Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day (observed, 26 January is a Saturday)
					2013y / March / 11d, // Canberra Day
					2013y / March / 29d, // Good Friday
					2013y / March / 30d, // Easter Saturday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // Anzac Day
					2013y / June / 10d, // Queen's Birthday
					2013y / September / 30d, // Family & Community Day
					2013y / October / 7d, // Labour Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2014y / March / 10d, // Canberra Day
					2014y / April / 18d, // Good Friday
					2014y / April / 19d, // Easter Saturday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / June / 9d, // Queen's Birthday
					2014y / September / 29d, // Family & Community Day
					2014y / October / 6d, // Labour Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / March / 9d, // Canberra Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Easter Saturday
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day
					2015y / June / 8d, // Queen's Birthday
					2015y / September / 28d, // Family & Community Day
					2015y / October / 5d, // Labour Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 26d, // Boxing Day
					2015y / December / 28d, // Boxing Day (additional public holiday, 26 December is a Saturday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 14d, // Canberra Day
					2016y / March / 25d, // Good Friday
					2016y / March / 26d, // Easter Saturday
					2016y / March / 27d, // Easter Sunday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / June / 13d, // Queen's Birthday
					2016y / September / 26d, // Family & Community Day
					2016y / October / 3d, // Labour Day
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (additional public holiday, 25 December is a Sunday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // New Year's Day
					2017y / January / 2d, // New Year's Day (additional public holiday, 1 January is a Sunday)
					2017y / January / 26d, // Australia Day
					2017y / March / 13d, // Canberra Day
					2017y / April / 14d, // Good Friday
					2017y / April / 15d, // Easter Saturday
					2017y / April / 16d, // Easter Sunday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / June / 12d, // Queen's Birthday
					2017y / September / 25d, // Family & Community Day (the last one)
					2017y / October / 2d, // Labour Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 12d, // Canberra Day
					2018y / March / 30d, // Good Friday
					2018y / March / 31d, // Easter Saturday
					2018y / April / 1d, // Easter Sunday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / May / 28d, // Reconciliation Day (the first one)
					2018y / June / 11d, // Queen's Birthday
					2018y / October / 1d, // Labour Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (observed, 26 January is a Saturday)
					2019y / March / 11d, // Canberra Day
					2019y / April / 19d, // Good Friday
					2019y / April / 20d, // Easter Saturday
					2019y / April / 21d, // Easter Sunday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / May / 27d, // Reconciliation Day
					2019y / June / 10d, // Queen's Birthday
					2019y / October / 7d, // Labour Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2020y / March / 9d, // Canberra Day
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // Easter Saturday
					2020y / April / 12d, // Easter Sunday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day
					2020y / April / 27d, // additional public holiday for Anzac Day (declared)
					2020y / June / 1d, // Reconciliation Day
					2020y / June / 8d, // Queen's Birthday
					2020y / October / 5d, // Labour Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day
					2020y / December / 28d, // Boxing Day (additional public holiday, 26 December is a Saturday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / March / 8d, // Canberra Day
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // Easter Saturday
					2021y / April / 4d, // Easter Sunday
					2021y / April / 5d, // Easter Monday
					2021y / April / 25d, // Anzac Day (declared an additional public holiday, 25 April is a Sunday)
					2021y / April / 26d, // Anzac Day (observed, 25 April is a Sunday)
					2021y / May / 31d, // Reconciliation Day
					2021y / June / 14d, // Queen's Birthday
					2021y / October / 4d, // Labour Day
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day
					2021y / December / 27d, // Christmas Day (additional public holiday, 25 December is a Saturday)
					2021y / December / 28d, // Boxing Day (additional public holiday, 26 December is a Sunday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // New Year's Day (additional public holiday, 1 January is a Saturday)
					2022y / January / 26d, // Australia Day
					2022y / March / 14d, // Canberra Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 17d, // Easter Sunday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / May / 30d, // Reconciliation Day
					2022y / June / 13d, // Queen's Birthday
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II (declared on 13 September 2022)
					2022y / October / 3d, // Labour Day
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (additional public holiday, 25 December is a Sunday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // New Year's Day (additional public holiday, 1 January is a Sunday)
					2023y / January / 26d, // Australia Day
					2023y / March / 13d, // Canberra Day
					2023y / April / 7d, // Good Friday
					2023y / April / 8d, // Easter Saturday
					2023y / April / 9d, // Easter Sunday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / May / 29d, // Reconciliation Day
					2023y / June / 12d, // King's Birthday
					2023y / October / 2d, // Labour Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 11d, // Canberra Day
					2024y / March / 29d, // Good Friday
					2024y / March / 30d, // Easter Saturday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // Anzac Day
					2024y / May / 27d, // Reconciliation Day
					2024y / June / 10d, // King's Birthday
					2024y / October / 7d, // Labour Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving/previous-years (ACT Government, as of 1 January 2027)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day
					2025y / March / 10d, // Canberra Day
					2025y / April / 18d, // Good Friday
					2025y / April / 19d, // Easter Saturday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // Anzac Day
					2025y / June / 2d, // Reconciliation Day
					2025y / June / 9d, // King's Birthday
					2025y / October / 6d, // Labour Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// as _2026b, but Anzac Day on Monday 27 April instead of Saturday 25 April, as announced on 1 December 2025 (see the announcements above)
				const auto _2026a = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / March / 9d, // Canberra Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Easter Saturday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 27d, // Anzac Day (observed on the following Monday, as declared, 25 April is a Saturday)
					2026y / June / 1d, // Reconciliation Day
					2026y / June / 8d, // King's Birthday
					2026y / October / 5d, // Labour Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Boxing Day (additional public holiday, 26 December is a Saturday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving (ACT Government, as of 1 January 2027)
				const auto _2026b = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / March / 9d, // Canberra Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Easter Saturday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day
					2026y / April / 27d, // additional public holiday for Anzac Day (declared)
					2026y / June / 1d, // Reconciliation Day
					2026y / June / 8d, // King's Birthday
					2026y / October / 5d, // Labour Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Boxing Day (additional public holiday, 26 December is a Saturday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving (ACT Government, as of 1 January 2027)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 8d, // Canberra Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // Easter Saturday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 25d, // Anzac Day (declared an additional public holiday, 25 April is a Sunday)
					2027y / April / 26d, // Anzac Day (observed, 25 April is a Sunday)
					2027y / May / 31d, // Reconciliation Day
					2027y / June / 14d, // King's Birthday
					2027y / October / 4d, // Labour Day
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Christmas Day (additional public holiday, 25 December is a Saturday)
					2027y / December / 28d, // Boxing Day (additional public holiday, 26 December is a Sunday)
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving (ACT Government, as of 1 January 2027)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / January / 3d, // New Year's Day (additional public holiday, 1 January is a Saturday)
					2028y / January / 26d, // Australia Day
					2028y / March / 13d, // Canberra Day
					2028y / April / 14d, // Good Friday
					2028y / April / 15d, // Easter Saturday
					2028y / April / 16d, // Easter Sunday
					2028y / April / 17d, // Easter Monday
					2028y / April / 25d, // Anzac Day
					2028y / May / 29d, // Reconciliation Day
					2028y / June / 12d, // King's Birthday
					2028y / October / 2d, // Labour Day
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				// from https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving (ACT Government, as of 1 January 2027)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 26d, // Australia Day
					2029y / March / 12d, // Canberra Day
					2029y / March / 30d, // Good Friday
					2029y / March / 31d, // Easter Saturday
					2029y / April / 1d, // Easter Sunday
					2029y / April / 2d, // Easter Monday
					2029y / April / 25d, // Anzac Day
					2029y / May / 28d, // Reconciliation Day
					2029y / June / 11d, // King's Birthday
					2029y / October / 1d, // Labour Day
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2012,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after the Holidays Amendment Act 2014
				{
					return make_known_schedule({
						_2012, _2013, _2014,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after Easter Sunday
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after Reconciliation Day
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after the additional public holiday for Anzac Day in 2020
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after the additional public holiday for Anzac Day in 2021
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after Anzac Day 2026 on Monday
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026a,
					});
				}

				static auto _make_known_schedule_8() -> schedule // after Anzac Day 2026 on both Saturday and Monday
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026b,
					});
				}

				static auto _make_known_schedule_9() -> schedule // after the additional public holiday for Anzac Day in 2027
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026b, _2027, _2028, _2029,
					});
				}


				constexpr auto _May27 = named_holiday{ May / 27d };
				constexpr auto _ReconciliationDay = weekday_on_or_after_holiday{ &_May27, Monday }; // "27 May, if that day is a Monday, or the following Monday"

				// the days which all the rules have (section 3 of the Act)
				static auto _make_common_schedule(const years_period& period) -> schedule
				{
					constexpr auto AustraliaDay = named_holiday{ January / 26d };

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AustraliaDay }) // "26 January (Australia Day), or, if that day falls on a Saturday or Sunday, the following Monday"
					};
					cal1.substitute(Following);

					constexpr auto AnzacDay = named_holiday{ April / 25d };

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AnzacDay }) // "25 April (Anzac Day), or, if that day falls on a Sunday, the following Monday"
					};
					cal2.substitute(SundayFollowing);

					constexpr auto CanberraDay = weekday_indexed_holiday{ March / Monday[2] };
					constexpr auto SovereignsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the Queen's Birthday (the King's Birthday from 2023)
					constexpr auto LabourDay = weekday_indexed_holiday{ October / Monday[1] };

					const auto rules_not_moved = annual_holiday_storage{
						&CanberraDay,
						&GoodFriday,
						&HolySaturday, // Easter Saturday
						&EasterMonday,
						&SovereignsBirthday,
						&LabourDay,
					};

					return cal1.get_schedule() | cal2.get_schedule() | make_holiday_schedule(period, rules_not_moved);
				}

				// 0 - before the Holidays Amendment Act 2014: New Year's Day, Christmas Day and Boxing Day on a Saturday or a Sunday are moved to the following weekday
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					const auto rules_moved = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_moved)
					};
					cal.substitute(Following);

					constexpr auto FamilyAndCommunityDay = weekday_last_holiday{ September / Monday[last] }; // declared for each year - a best guess (see above)

					return _make_common_schedule(period) | cal.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &FamilyAndCommunityDay });
				}

				// 1 - the Holidays Amendment Act 2014: New Year's Day, Christmas Day and Boxing Day on a Saturday or a Sunday stay public holidays, with an additional day
				static auto _make_generated_schedule_1(const years_period& period) -> schedule
				{
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal.add_substitutes(Following);

					constexpr auto FamilyAndCommunityDay = weekday_last_holiday{ September / Monday[last] }; // declared for each year - a best guess (see above)

					return _make_common_schedule(period) | cal.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &FamilyAndCommunityDay });
				}

				// 2 - as 1, with Easter Sunday (from 2016)
				static auto _make_generated_schedule_2(const years_period& period) -> schedule
				{
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal.add_substitutes(Following);

					constexpr auto FamilyAndCommunityDay = weekday_last_holiday{ September / Monday[last] }; // declared for each year - a best guess (see above)

					return _make_common_schedule(period) | cal.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &EasterSunday, &FamilyAndCommunityDay });
				}

				// 3 - as 2, with Reconciliation Day in place of Family & Community Day (from 2018)
				static auto _make_generated_schedule_3(const years_period& period) -> schedule
				{
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal.add_substitutes(Following);

					return _make_common_schedule(period) | cal.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &EasterSunday, &_ReconciliationDay });
				}

			}


			// the Australian Capital Territory's public holidays by law, from 2012
			auto make_Canberra_calendar_versions() -> calendar_versions
			{
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_0() + Canberra::_make_generated_schedule_0(years_period{ 2013y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_1() + Canberra::_make_generated_schedule_1(years_period{ 2015y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_2() + Canberra::_make_generated_schedule_2(years_period{ 2017y, until }) };
				auto cal3 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_3() + Canberra::_make_generated_schedule_3(years_period{ 2019y, until }) };
				auto cal4 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_4() + Canberra::_make_generated_schedule_3(years_period{ 2021y, until }) };
				auto cal5 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_5() + Canberra::_make_generated_schedule_3(years_period{ 2022y, until }) };
				auto cal6 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_6() + Canberra::_make_generated_schedule_3(years_period{ 2023y, until }) };
				auto cal7 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_7() + Canberra::_make_generated_schedule_3(years_period{ 2027y, until }) };
				auto cal8 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_8() + Canberra::_make_generated_schedule_3(years_period{ 2027y, until }) };
				auto cal9 = calendar{ SaturdaySundayWeekend, Canberra::_make_known_schedule_9() + Canberra::_make_generated_schedule_3(years_period{ 2030y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2014y / August / 18d, std::move(cal1) }, // the Holidays Amendment Act 2014 notified
					{ 2015y / August / 22d, std::move(cal2) }, // Easter Sunday announced by the ACT Government
					{ 2017y / September / 14d, std::move(cal3) }, // the Holidays (Reconciliation Day) Amendment Act 2017 passed
					{ 2019y / December / 6d, std::move(cal4) }, // the additional public holiday for Anzac Day in 2020 announced
					{ 2021y / March / 12d, std::move(cal5) }, // the additional public holiday for Anzac Day in 2021 declared
					{ 2022y / September / 11d, std::move(cal6) }, // National Day of Mourning announced by the Prime Minister (as for Sydney)
					{ 2025y / December / 1d, std::move(cal7) }, // Anzac Day 2026 on Monday announced
					{ 2026y / March / 24d, std::move(cal8) }, // Anzac Day 2026 on both Saturday and Monday announced
					{ 2026y / August / 13d, std::move(cal9) }, // the additional public holiday for Anzac Day in 2027 declared
				};
			}



			// Darwin (Northern Territory)
			//
			// from the Public Holidays Act 1981 (https://legislation.nt.gov.au/Legislation/PUBLIC-HOLIDAYS-ACT-1981, Schedule 2 has the public holidays) and the lists of each year
			// at https://nt.gov.au/nt-public-holidays (Northern Territory Government; earlier lists on the pages of the Office of the Commissioner for Public Employment, from the Wayback Machine)
			//
			// this is Darwin with its show day: the show days are regional holidays, appointed for each year (under section 6 of the Act) in a part of the Territory only;
			// Darwin Show Day is on the fourth Friday in July in all the years from 2012 to 2029 (e.g. https://nt.gov.au/__data/assets/pdf_file/0008/1623779/G14.pdf for 2027 to 2029),
			// so the rules below use that; the rest of the Territory (Alice Springs, Tennant Creek, Katherine and Borroloola have their own show days, elsewhere there is none)
			// would need calendars of their own (e.g. Northern Territory for the Territory-wide days only - to be added later)
			//
			// part-day public holidays are not here (the calendars have whole days only), but they are in the comments below, in case a calendar with them is needed:
			// Christmas Eve and New Year's Eve from 7pm to midnight, from 2017 (the Public Holidays Amendment Act 2016)

			namespace Darwin
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 0 - as of 1 January 2012, under the Public Holidays Act 1981 (the list of 2012 had Sunday 1 January appointed an additional public holiday)
				// 1 - the Public Holidays Amendment Act 2016, assented to on 7 December 2016 - New Year's Day and Christmas Day on a Saturday or a Sunday stay public holidays,
				//     with the following Monday (before, they were moved to the Monday) - the rules change (the lists showed the Saturdays and the Sundays from December 2020)
				// 2 - Saturday 26 December 2020 (Boxing Day), in addition to Monday 28 December 2020 - announced on 26 November 2020 (https://newsroom.nt.gov.au/article?id=34002)
				// 3 - Sunday 26 December 2021 (Boxing Day), in addition to Tuesday 28 December 2021 - appointed between 14 November 2021 and 6 December 2021
				//     (it is in the list of 6 December 2021, but not in the list of 14 November 2021, the date of the appointment is not known, so the date of the list is used)
				// 4 - Easter Sunday 2022 - appointed on 14 March 2022 (https://nt.gov.au/__data/assets/pdf_file/0004/1093693/G11.pdf)
				// 5 - National Day of Mourning for Queen Elizabeth II on 22 September 2022 - announced by the Prime Minister on 11 September 2022 (as for Sydney),
				//     then the Public Holidays Amendment Act 2022
				// 6 - Easter Sunday 2023 - appointed on 3 March 2023 (https://nt.gov.au/__data/assets/pdf_file/0006/1207914/S12-6-March-2023.pdf)
				// 7 - the Public Holidays Amendment Act 2023, assented to on 31 May 2023 - Easter Sunday, and Boxing Day on a Saturday or a Sunday stays a public holiday,
				//     with the following Monday or Tuesday - the rules change
				//
				// the known part of each version has the years up to the last one which its announcement changed (with the lists as they were after it),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version
				// (the known years agree with the rules, except for the one-offs above and the Sundays, which the lists have or not, e.g. Sunday 1 January 2017)

				// from https://web.archive.org/web/20121203195544/http://www.ocpe.nt.gov.au/working_in_the_ntps/legislation/public_holidays (Office of the Commissioner for Public Employment)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // New Year's Day (declared an additional public holiday, 1 January is a Sunday)
					2012y / January / 2d, // New Year's Day (observed, 1 January is a Sunday)
					2012y / January / 26d, // Australia Day
					2012y / April / 6d, // Good Friday
					2012y / April / 7d, // Easter Saturday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // Anzac Day
					2012y / May / 7d, // May Day
					2012y / June / 11d, // Queen's Birthday
					2012y / July / 27d, // Darwin Show Day
					2012y / August / 6d, // Picnic Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20121203195544/http://www.ocpe.nt.gov.au/working_in_the_ntps/legislation/public_holidays (Office of the Commissioner for Public Employment)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day (observed, 26 January is a Saturday)
					2013y / March / 29d, // Good Friday
					2013y / March / 30d, // Easter Saturday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // Anzac Day
					2013y / May / 6d, // May Day
					2013y / June / 10d, // Queen's Birthday
					2013y / July / 26d, // Darwin Show Day
					2013y / August / 5d, // Picnic Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20141205155036/http://www.ocpe.nt.gov.au/working_in_the_ntps/legislation/public_holidays (Office of the Commissioner for Public Employment)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2014y / April / 18d, // Good Friday
					2014y / April / 19d, // Easter Saturday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // Anzac Day
					2014y / May / 5d, // May Day
					2014y / June / 9d, // Queen's Birthday
					2014y / July / 25d, // Darwin Show Day
					2014y / August / 4d, // Picnic Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20160714174912/http://www.ocpe.nt.gov.au/about_us/public_holidays_and_long_service_leave (Office of the Commissioner for Public Employment)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / April / 3d, // Good Friday
					2015y / April / 4d, // Easter Saturday
					2015y / April / 6d, // Easter Monday
					2015y / April / 25d, // Anzac Day
					2015y / May / 4d, // May Day
					2015y / June / 8d, // Queen's Birthday
					2015y / July / 24d, // Darwin Show Day
					2015y / August / 3d, // Picnic Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (observed, 26 December is a Saturday)
				};

				// from https://web.archive.org/web/20160714174912/http://www.ocpe.nt.gov.au/about_us/public_holidays_and_long_service_leave (Office of the Commissioner for Public Employment)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / March / 25d, // Good Friday
					2016y / March / 26d, // Easter Saturday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // Anzac Day
					2016y / May / 2d, // May Day
					2016y / June / 13d, // Queen's Birthday
					2016y / July / 22d, // Darwin Show Day
					2016y / August / 1d, // Picnic Day
					2016y / December / 26d, // Christmas Day (observed, 25 December is a Sunday)
					2016y / December / 27d, // Boxing Day (observed, 26 December is a Monday)
				};

				// from https://web.archive.org/web/20180305202804/https://nt.gov.au/employ/for-employees-in-nt/nt-public-holidays
				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day (the following Monday, 1 January is a Sunday)
					2017y / January / 26d, // Australia Day
					2017y / April / 14d, // Good Friday
					2017y / April / 15d, // Easter Saturday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // Anzac Day
					2017y / May / 1d, // May Day
					2017y / June / 12d, // Queen's Birthday
					2017y / July / 28d, // Darwin Show Day
					2017y / August / 7d, // Picnic Day
					//2017y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
					//2017y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20180305202804/https://nt.gov.au/employ/for-employees-in-nt/nt-public-holidays
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / March / 30d, // Good Friday
					2018y / March / 31d, // Easter Saturday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // Anzac Day
					2018y / May / 7d, // May Day
					2018y / June / 11d, // Queen's Birthday
					2018y / July / 27d, // Darwin Show Day
					2018y / August / 6d, // Picnic Day
					//2018y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
					//2018y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20191202112642/https://nt.gov.au/nt-public-holidays
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (observed, 26 January is a Saturday)
					2019y / April / 19d, // Good Friday
					2019y / April / 20d, // Easter Saturday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // Anzac Day
					2019y / May / 6d, // May Day
					2019y / June / 10d, // Queen's Birthday
					2019y / July / 26d, // Darwin Show Day
					2019y / August / 5d, // Picnic Day
					//2019y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
					//2019y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20201202101631/https://nt.gov.au/nt-public-holidays
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2020y / April / 10d, // Good Friday
					2020y / April / 11d, // Easter Saturday
					2020y / April / 13d, // Easter Monday
					2020y / April / 25d, // Anzac Day
					2020y / May / 4d, // May Day
					2020y / June / 8d, // Queen's Birthday
					2020y / July / 24d, // Darwin Show Day
					2020y / August / 3d, // Picnic Day
					//2020y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2020y / December / 25d, // Christmas Day
					2020y / December / 26d, // Boxing Day (appointed an additional public holiday, 26 December is a Saturday)
					2020y / December / 28d, // Boxing Day (observed, 26 December is a Saturday)
					//2020y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20211206184629/https://nt.gov.au/nt-public-holidays
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / April / 2d, // Good Friday
					2021y / April / 3d, // Easter Saturday
					2021y / April / 5d, // Easter Monday
					2021y / April / 26d, // Anzac Day (observed, 25 April is a Sunday)
					2021y / May / 3d, // May Day
					2021y / June / 14d, // Queen's Birthday
					2021y / July / 23d, // Darwin Show Day
					2021y / August / 2d, // Picnic Day
					//2021y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2021y / December / 25d, // Christmas Day
					2021y / December / 26d, // Boxing Day (appointed an additional public holiday, 26 December is a Sunday)
					2021y / December / 27d, // Christmas Day (the following Monday, 25 December is a Saturday)
					2021y / December / 28d, // Boxing Day (observed, 26 December is a Sunday)
					//2021y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20220402142635/https://nt.gov.au/nt-public-holidays
				const auto _2022a = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // New Year's Day (the following Monday, 1 January is a Saturday)
					2022y / January / 26d, // Australia Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 17d, // Easter Sunday (appointed an additional public holiday)
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / May / 2d, // May Day
					2022y / June / 13d, // Queen's Birthday
					2022y / July / 22d, // Darwin Show Day
					2022y / August / 1d, // Picnic Day
					//2022y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Christmas Day (the following Monday, 25 December is a Sunday)
					2022y / December / 27d, // Boxing Day (observed, 26 December is a Monday)
					//2022y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20221201041507/https://nt.gov.au/nt-public-holidays
				const auto _2022b = schedule::dates
				{
					2022y / January / 1d, // New Year's Day
					2022y / January / 3d, // New Year's Day (the following Monday, 1 January is a Saturday)
					2022y / January / 26d, // Australia Day
					2022y / April / 15d, // Good Friday
					2022y / April / 16d, // Easter Saturday
					2022y / April / 17d, // Easter Sunday (appointed an additional public holiday)
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // Anzac Day
					2022y / May / 2d, // May Day
					2022y / June / 13d, // Queen's Birthday
					2022y / July / 22d, // Darwin Show Day
					2022y / August / 1d, // Picnic Day
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II
					//2022y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Christmas Day (the following Monday, 25 December is a Sunday)
					2022y / December / 27d, // Boxing Day (observed, 26 December is a Monday)
					//2022y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20231226182327/https://nt.gov.au/nt-public-holidays
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // New Year's Day
					2023y / January / 2d, // New Year's Day (the following Monday, 1 January is a Sunday)
					2023y / January / 26d, // Australia Day
					2023y / April / 7d, // Good Friday
					2023y / April / 8d, // Easter Saturday
					2023y / April / 9d, // Easter Sunday (appointed an additional public holiday, before the Public Holidays Amendment Act 2023)
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // Anzac Day
					2023y / May / 1d, // May Day
					2023y / June / 12d, // King's Birthday
					2023y / July / 28d, // Darwin Show Day
					2023y / August / 7d, // Picnic Day
					//2023y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
					//2023y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20241209145659/https://nt.gov.au/nt-public-holidays
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / March / 29d, // Good Friday
					2024y / March / 30d, // Easter Saturday
					2024y / March / 31d, // Easter Sunday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // Anzac Day
					2024y / May / 6d, // May Day
					2024y / June / 10d, // King's Birthday
					2024y / July / 26d, // Darwin Show Day
					2024y / August / 5d, // Picnic Day
					//2024y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
					//2024y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20251218072517/https://nt.gov.au/nt-public-holidays
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day (observed, 26 January is a Sunday)
					2025y / April / 18d, // Good Friday
					2025y / April / 19d, // Easter Saturday
					2025y / April / 20d, // Easter Sunday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // Anzac Day
					2025y / May / 5d, // May Day
					2025y / June / 9d, // King's Birthday
					2025y / July / 25d, // Darwin Show Day
					2025y / August / 4d, // Picnic Day
					//2025y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
					//2025y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://web.archive.org/web/20261129053058/https://nt.gov.au/nt-public-holidays
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / April / 3d, // Good Friday
					2026y / April / 4d, // Easter Saturday
					2026y / April / 5d, // Easter Sunday
					2026y / April / 6d, // Easter Monday
					2026y / April / 25d, // Anzac Day
					2026y / May / 4d, // May Day
					2026y / June / 8d, // King's Birthday
					2026y / July / 24d, // Darwin Show Day
					2026y / August / 3d, // Picnic Day
					//2026y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2026y / December / 25d, // Christmas Day
					2026y / December / 26d, // Boxing Day
					2026y / December / 28d, // Boxing Day (the following Monday, 26 December is a Saturday)
					//2026y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://nt.gov.au/nt-public-holidays (as of 1 January 2027)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / March / 26d, // Good Friday
					2027y / March / 27d, // Easter Saturday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					2027y / April / 26d, // Anzac Day (observed, 25 April is a Sunday)
					2027y / May / 3d, // May Day
					2027y / June / 14d, // King's Birthday
					2027y / July / 23d, // Darwin Show Day
					2027y / August / 2d, // Picnic Day
					//2027y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Christmas Day (the following Monday, 25 December is a Saturday)
					2027y / December / 28d, // Boxing Day (the following Tuesday, 26 December is a Sunday)
					//2027y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				// from https://nt.gov.au/nt-public-holidays (as of 1 January 2027)
				const auto _2028 = schedule::dates
				{
					2028y / January / 1d, // New Year's Day
					2028y / January / 3d, // New Year's Day (the following Monday, 1 January is a Saturday)
					2028y / January / 26d, // Australia Day
					2028y / April / 14d, // Good Friday
					2028y / April / 15d, // Easter Saturday
					2028y / April / 16d, // Easter Sunday
					2028y / April / 17d, // Easter Monday
					2028y / April / 25d, // Anzac Day
					2028y / May / 1d, // May Day
					2028y / June / 12d, // King's Birthday
					2028y / July / 28d, // Darwin Show Day
					2028y / August / 7d, // Picnic Day
					//2028y / December / 24d, // Christmas Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
					//2028y / December / 31d, // New Year's Eve - 7pm to midnight only, a part-day public holiday (from 2017), so not here
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2012,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after the Public Holidays Amendment Act 2016
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the additional public holiday for Boxing Day 2020
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after the additional public holiday for Boxing Day 2021
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after Easter Sunday 2022
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after Easter Sunday 2023
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after the Public Holidays Amendment Act 2023
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026, _2027, _2028,
					});
				}


				// the days which all the rules have (Schedule 2 of the Act, and Darwin Show Day)
				static auto _make_common_schedule(const years_period& period) -> schedule
				{
					constexpr auto AustraliaDay = named_holiday{ January / 26d };

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AustraliaDay }) // "26 January (Australia Day) or, if that day falls on a Saturday or a Sunday, the following Monday"
					};
					cal1.substitute(Following);

					constexpr auto AnzacDay = named_holiday{ April / 25d };

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, annual_holiday_storage{ &AnzacDay }) // "25 April (Anzac Day) or, if that day falls on a Sunday, the following Monday"
					};
					cal2.substitute(SundayFollowing);

					constexpr auto MayDay = weekday_indexed_holiday{ May / Monday[1] };
					constexpr auto SovereignsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the Queen's Birthday (the King's Birthday from 2023), "the second Monday in June" in the Act
					constexpr auto DarwinShowDay = weekday_indexed_holiday{ July / Friday[4] }; // appointed for each year - see above
					constexpr auto PicnicDay = weekday_indexed_holiday{ August / Monday[1] };

					const auto rules_not_moved = annual_holiday_storage{
						&GoodFriday,
						&HolySaturday, // Easter Saturday
						&EasterMonday,
						&MayDay,
						&SovereignsBirthday,
						&DarwinShowDay,
						&PicnicDay,
					};

					return cal1.get_schedule() | cal2.get_schedule() | make_holiday_schedule(period, rules_not_moved);
				}

				// 0 - before the Public Holidays Amendment Act 2016: New Year's Day and Christmas Day on a Saturday or a Sunday are moved to the following Monday,
				// Boxing Day on a Saturday to the following Monday, on a Sunday or a Monday to the following Tuesday
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					const auto rules_moved = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_moved)
					};
					cal.substitute(Following);

					return _make_common_schedule(period) | cal.get_schedule();
				}

				// 1 - the Public Holidays Amendment Act 2016: New Year's Day and Christmas Day on a Saturday or a Sunday stay public holidays, with the following Monday,
				// Boxing Day is still moved (to the same days as in 2 below, but without Boxing Day itself on a Saturday or a Sunday)
				static auto _make_generated_schedule_1(const years_period& period) -> schedule
				{
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal.add_substitutes(Following);

					auto s = cal.get_schedule();
					for (auto y = period.get_from(); y <= period.get_until(); ++y)
						if (const auto boxing_day = year_month_day{ y / December / 26d }; SaturdaySundayWeekend.is_weekend(boxing_day))
							s -= boxing_day; // Boxing Day itself is not a public holiday on a Saturday or a Sunday

					return _make_common_schedule(period) | s;
				}

				// 2 - the Public Holidays Amendment Act 2023: Easter Sunday, and Boxing Day on a Saturday or a Sunday stays a public holiday,
				// with the following Monday (on a Saturday) or the following Tuesday (on a Sunday or a Monday)
				static auto _make_generated_schedule_2(const years_period& period) -> schedule
				{
					const auto rules_with_additional_day = annual_holiday_storage{
						&NewYearsDay,
						&ChristmasDay,
						&BoxingDay,
					};

					auto cal = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal.add_substitutes(Following);

					return _make_common_schedule(period) | cal.get_schedule() | make_holiday_schedule(period, annual_holiday_storage{ &EasterSunday });
				}

			}


			// the Northern Territory's public holidays by law, in Darwin, from 2012
			auto make_Darwin_calendar_versions() -> calendar_versions
			{
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_0() + Darwin::_make_generated_schedule_0(years_period{ 2013y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_1() + Darwin::_make_generated_schedule_1(years_period{ 2017y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_2() + Darwin::_make_generated_schedule_1(years_period{ 2021y, until }) };
				auto cal3 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_3() + Darwin::_make_generated_schedule_1(years_period{ 2022y, until }) };
				auto cal4 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_4() + Darwin::_make_generated_schedule_1(years_period{ 2023y, until }) };
				auto cal5 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_5() + Darwin::_make_generated_schedule_1(years_period{ 2023y, until }) };
				auto cal6 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_6() + Darwin::_make_generated_schedule_1(years_period{ 2024y, until }) };
				auto cal7 = calendar{ SaturdaySundayWeekend, Darwin::_make_known_schedule_7() + Darwin::_make_generated_schedule_2(years_period{ 2029y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2016y / December / 7d, std::move(cal1) }, // the Public Holidays Amendment Act 2016 assented to
					{ 2020y / November / 26d, std::move(cal2) }, // the additional public holiday for Boxing Day 2020 announced
					{ 2021y / December / 6d, std::move(cal3) }, // the additional public holiday for Boxing Day 2021 in the list (the date of the appointment is not known)
					{ 2022y / March / 14d, std::move(cal4) }, // Easter Sunday 2022 appointed
					{ 2022y / September / 11d, std::move(cal5) }, // National Day of Mourning announced by the Prime Minister (as for Sydney)
					{ 2023y / March / 3d, std::move(cal6) }, // Easter Sunday 2023 appointed
					{ 2023y / May / 31d, std::move(cal7) }, // the Public Holidays Amendment Act 2023 assented to
				};
			}


			// Hobart (Tasmania)
			//
			// from the Statutory Holidays Act 2000 (https://www.legislation.tas.gov.au/view/whole/html/inforce/current/act-2000-096, section 4 has the statutory holidays,
			// Schedule 1 the local ones) and the lists of each year at https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania; earlier lists from the Wayback Machine)
			//
			// this is Hobart with its local statutory holidays, Royal Hobart Regatta and Royal Hobart Show ("south of and including Oatlands and Swansea", with some exceptions);
			// the rest of the State has other local holidays (e.g. Recreation Day in the north, where there is no Regatta, and other show days), so it would need calendars of its own
			// (e.g. Tasmania for the Statewide days only - to be added later)
			//
			// Easter Tuesday is a holiday generally for the Tasmanian State Service only (section 6 of the Act), so it is not here, but it is in the comments below
			//
			// the Bank Holidays Act 1919 was repealed by the Act, so there are no separate bank holidays

			namespace Hobart
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 0 - as of 1 January 2012, under the Statutory Holidays Act 2000
				// 1 - National Day of Mourning for Queen Elizabeth II on 22 September 2022 - announced by the Prime Minister on 11 September 2022 (as for Sydney),
				//     then the Statutory Holidays Amendment Act 2022 (https://legislation.tas.gov.au/view/whole/html/asmade/act-2022-024, "taken to have commenced on 11 September 2022")
				// 2 - the Statutory Holidays Amendment Act 2026 (No. 18 of 2026), Easter Sunday from 2027 - passed on 1 September 2026, Royal Assent on 9 October 2026
				//     (https://www.parliament.tas.gov.au/bills/bills2026/statutory-holidays-amendment-bill-2026-14-of-2026) - the rules change
				//
				// the known part of each version has the years up to the last one which its announcement changed (with the lists as they are now),
				// and the latest version has all the years published so far; the later years are generated by the rules of the version
				// (the known years agree with the rules, except for the one-off above)

				// from https://web.archive.org/web/2015/http://worksafe.tas.gov.au/__data/assets/pdf_file/0007/286774/Public_Holidays_for_2012.pdf (WorkSafe Tasmania)
				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year's Day (the following Monday, 1 January is a Sunday)
					2012y / January / 26d, // Australia Day
					2012y / February / 13d, // Royal Hobart Regatta
					2012y / March / 12d, // Eight Hours Day
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					//2012y / April / 10d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2012y / April / 25d, // Anzac Day
					2012y / June / 11d, // Queen's Birthday
					2012y / October / 25d, // Royal Hobart Show
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/2015/http://worksafe.tas.gov.au/__data/assets/pdf_file/0009/286776/Public_Holidays_2013.pdf (WorkSafe Tasmania)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 28d, // Australia Day (the following Monday, 26 January is a Saturday)
					2013y / February / 11d, // Royal Hobart Regatta
					2013y / March / 11d, // Eight Hours Day
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday
					//2013y / April / 2d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2013y / April / 25d, // Anzac Day
					2013y / June / 10d, // Queen's Birthday
					2013y / October / 24d, // Royal Hobart Show
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/2015/http://worksafe.tas.gov.au/__data/assets/pdf_file/0008/287036/Public_Holidays_2014.pdf (WorkSafe Tasmania)
				const auto _2014 = schedule::dates
				{
					// (the list has the weekdays of 2013 next to some of the days, e.g. "Tuesday" for 1 January - the dates are right)
					2014y / January / 1d, // New Year's Day
					2014y / January / 27d, // Australia Day (the following Monday, 26 January is a Sunday)
					2014y / February / 10d, // Royal Hobart Regatta
					2014y / March / 10d, // Eight Hours Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday
					//2014y / April / 22d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2014y / April / 25d, // Anzac Day
					2014y / June / 9d, // Queen's Birthday
					2014y / October / 23d, // Royal Hobart Show
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20160131055916/http://worksafe.tas.gov.au/laws/public_holidays/public_holidays_2015 (WorkSafe Tasmania)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 26d, // Australia Day
					2015y / February / 9d, // Royal Hobart Regatta
					2015y / March / 9d, // Eight Hours Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday
					//2015y / April / 7d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2015y / April / 25d, // Anzac Day (not moved, 25 April is a Saturday)
					2015y / June / 8d, // Queen's Birthday
					2015y / October / 22d, // Royal Hobart Show
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (the following Monday, 26 December is a Saturday)
				};

				// from https://web.archive.org/web/20160229001343/http://worksafe.tas.gov.au/laws/public_holidays/public_holidays_2016 (WorkSafe Tasmania)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 26d, // Australia Day
					2016y / February / 8d, // Royal Hobart Regatta
					2016y / March / 14d, // Eight Hours Day
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday
					//2016y / March / 29d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2016y / April / 25d, // Anzac Day
					2016y / June / 13d, // Queen's Birthday
					2016y / October / 20d, // Royal Hobart Show
					2016y / December / 25d, // Christmas Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (the following Tuesday, 25 December is a Sunday)
				};

				// from https://web.archive.org/web/20180129024704/http://worksafe.tas.gov.au/laws/public_holidays/public_holidays_2017 (WorkSafe Tasmania)
				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day (the following Monday, 1 January is a Sunday)
					2017y / January / 26d, // Australia Day
					2017y / February / 13d, // Royal Hobart Regatta
					2017y / March / 13d, // Eight Hours Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday
					//2017y / April / 18d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2017y / April / 25d, // Anzac Day
					2017y / June / 12d, // Queen's Birthday
					2017y / October / 26d, // Royal Hobart Show
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20180116110824/http://worksafe.tas.gov.au/laws/public_holidays/public_holidays_2018 (WorkSafe Tasmania)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 26d, // Australia Day
					2018y / February / 12d, // Royal Hobart Regatta
					2018y / March / 12d, // Eight Hours Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday
					//2018y / April / 3d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2018y / April / 25d, // Anzac Day
					2018y / June / 11d, // Queen's Birthday
					2018y / October / 25d, // Royal Hobart Show
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20191209035353/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 28d, // Australia Day (the following Monday, 26 January is a Saturday)
					2019y / February / 11d, // Royal Hobart Regatta
					2019y / March / 11d, // Eight Hours Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday
					//2019y / April / 23d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2019y / April / 25d, // Anzac Day
					2019y / June / 10d, // Queen's Birthday
					2019y / October / 24d, // Royal Hobart Show
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20201203032553/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 27d, // Australia Day (the following Monday, 26 January is a Sunday)
					2020y / February / 10d, // Royal Hobart Regatta
					2020y / March / 9d, // Eight Hours Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					//2020y / April / 14d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2020y / April / 25d, // Anzac Day (not moved, 25 April is a Saturday)
					2020y / June / 8d, // Queen's Birthday
					2020y / October / 22d, // Royal Hobart Show
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (the following Monday, 26 December is a Saturday)
				};

				// from https://web.archive.org/web/20211204200825/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / January / 26d, // Australia Day
					2021y / February / 8d, // Royal Hobart Regatta
					2021y / March / 8d, // Eight Hours Day
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday
					//2021y / April / 6d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2021y / April / 25d, // Anzac Day (not moved, 25 April is a Sunday)
					2021y / June / 14d, // Queen's Birthday
					2021y / October / 21d, // Royal Hobart Show
					2021y / December / 25d, // Christmas Day
					2021y / December / 27d, // Christmas Day (the following Monday, 25 December is a Saturday)
					2021y / December / 28d, // Boxing Day (the following Tuesday, 26 December is a Sunday)
				};

				// from https://web.archive.org/web/20221201043903/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2022 = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (the following Monday, 1 January is a Saturday)
					2022y / January / 26d, // Australia Day
					2022y / February / 14d, // Royal Hobart Regatta
					2022y / March / 14d, // Eight Hours Day
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					//2022y / April / 19d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2022y / April / 25d, // Anzac Day
					2022y / June / 13d, // Queen's Birthday
					2022y / September / 22d, // National Day of Mourning for Queen Elizabeth II - from the Statutory Holidays Amendment Act 2022 (it is not in the list)
					2022y / October / 20d, // Royal Hobart Show
					2022y / December / 25d, // Christmas Day
					2022y / December / 26d, // Boxing Day
					2022y / December / 27d, // Christmas Day (the following Tuesday, 25 December is a Sunday)
				};

				// from https://web.archive.org/web/20231201035301/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day (the following Monday, 1 January is a Sunday)
					2023y / January / 26d, // Australia Day
					2023y / February / 13d, // Royal Hobart Regatta
					2023y / March / 13d, // Eight Hours Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					//2023y / April / 11d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2023y / April / 25d, // Anzac Day
					2023y / June / 12d, // King's Birthday
					2023y / October / 26d, // Royal Hobart Show
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20241118182202/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / January / 26d, // Australia Day
					2024y / February / 12d, // Royal Hobart Regatta
					2024y / March / 11d, // Eight Hours Day
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					//2024y / April / 2d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2024y / April / 25d, // Anzac Day
					2024y / June / 10d, // King's Birthday
					2024y / October / 24d, // Royal Hobart Show
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20251202080012/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / January / 27d, // Australia Day (the following Monday, 26 January is a Sunday)
					2025y / February / 10d, // Royal Hobart Regatta
					2025y / March / 10d, // Eight Hours Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday
					//2025y / April / 22d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2025y / April / 25d, // Anzac Day
					2025y / June / 9d, // King's Birthday
					2025y / October / 23d, // Royal Hobart Show
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// from https://web.archive.org/web/20261129053059/https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (WorkSafe Tasmania)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / January / 26d, // Australia Day
					2026y / February / 9d, // Royal Hobart Regatta
					2026y / March / 9d, // Eight Hours Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					//2026y / April / 7d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2026y / April / 25d, // Anzac Day (not moved, 25 April is a Saturday)
					2026y / June / 8d, // King's Birthday
					2026y / October / 22d, // Royal Hobart Show
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (the following Monday, 26 December is a Saturday)
				};

				// from https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (as of 1 January 2027) (WorkSafe Tasmania)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Year's Day
					2027y / January / 26d, // Australia Day
					2027y / February / 8d, // Royal Hobart Regatta
					2027y / March / 8d, // Eight Hours Day
					2027y / March / 26d, // Good Friday
					2027y / March / 28d, // Easter Sunday
					2027y / March / 29d, // Easter Monday
					//2027y / March / 30d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2027y / April / 25d, // Anzac Day (not moved, 25 April is a Sunday)
					2027y / June / 14d, // King's Birthday
					2027y / October / 21d, // Royal Hobart Show
					2027y / December / 25d, // Christmas Day
					2027y / December / 27d, // Christmas Day (the following Monday, 25 December is a Saturday)
					2027y / December / 28d, // Boxing Day (the following Tuesday, 26 December is a Sunday)
				};

				// from https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (as of 1 January 2027) (WorkSafe Tasmania)
				const auto _2028 = schedule::dates
				{
					2028y / January / 3d, // New Year's Day (the following Monday, 1 January is a Saturday - the list has "1 January" with "substitute holiday applies")
					2028y / January / 26d, // Australia Day
					2028y / February / 14d, // Royal Hobart Regatta
					2028y / March / 13d, // Eight Hours Day
					2028y / April / 14d, // Good Friday
					2028y / April / 16d, // Easter Sunday
					2028y / April / 17d, // Easter Monday
					//2028y / April / 18d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2028y / April / 25d, // Anzac Day
					2028y / June / 12d, // King's Birthday
					2028y / October / 26d, // Royal Hobart Show
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				// from https://worksafe.tas.gov.au/topics/laws-and-compliance/public-holidays (as of 1 January 2027) (WorkSafe Tasmania)
				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Year's Day
					2029y / January / 26d, // Australia Day
					2029y / February / 12d, // Royal Hobart Regatta
					2029y / March / 12d, // Eight Hours Day
					2029y / March / 30d, // Good Friday
					2029y / April / 1d, // Easter Sunday
					2029y / April / 2d, // Easter Monday
					//2029y / April / 3d, // Easter Tuesday - generally for the Tasmanian State Service only (section 6 of the Act), so not here
					2029y / April / 25d, // Anzac Day
					2029y / June / 11d, // King's Birthday
					2029y / October / 25d, // Royal Hobart Show
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};

				static auto _make_known_schedule_0() -> schedule
				{
					return make_known_schedule({
						_2012,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the Statutory Holidays Amendment Act 2026
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027, _2028, _2029,
					});
				}


				constexpr auto _FourthSaturdayInOctober = weekday_indexed_holiday{ October / Saturday[4] };

				// the days which all the rules have (section 4 of the Act, and the local statutory holidays of Hobart from Schedule 1)
				static auto _make_common_schedule(const years_period& period) -> schedule
				{
					constexpr auto AustraliaDay = named_holiday{ January / 26d };

					const auto rules_moved = annual_holiday_storage{
						&NewYearsDay, // (a) "unless that day falls on a Saturday or Sunday, in which case the Monday following New Year's Day"
						&AustraliaDay, // (b) "unless that day falls on a Saturday or Sunday, in which case the following Monday"
					};

					auto cal1 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_moved)
					};
					cal1.substitute(Following);

					const auto rules_with_additional_day = annual_holiday_storage{
						&ChristmasDay, // (i), (ia), (ib) - on a Saturday with the following Monday, on a Sunday with the following Tuesday
						&BoxingDay, // (j) - on a Saturday the following Monday, on a Sunday the following Tuesday (Boxing Day itself is removed below)
					};

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						make_holiday_schedule(period, rules_with_additional_day)
					};
					cal2.add_substitutes(Following);

					auto s = cal2.get_schedule();
					for (auto y = period.get_from(); y <= period.get_until(); ++y)
						if (const auto boxing_day = year_month_day{ y / December / 26d }; SaturdaySundayWeekend.is_weekend(boxing_day))
							s -= boxing_day; // Boxing Day itself is not a statutory holiday on a Saturday or a Sunday

					constexpr auto RoyalHobartRegatta = weekday_indexed_holiday{ February / Monday[2] }; // "second Monday in February"
					constexpr auto EightHoursDay = weekday_indexed_holiday{ March / Monday[2] }; // (c)
					constexpr auto AnzacDay = named_holiday{ April / 25d }; // (g) - not moved
					constexpr auto SovereignsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // (h) the Queen's Birthday (the King's Birthday from 2023)
					constexpr auto RoyalHobartShow = offset_holiday{ &_FourthSaturdayInOctober, days{ -2 } }; // "Thursday preceding fourth Saturday in October"

					const auto rules_not_moved = annual_holiday_storage{
						&RoyalHobartRegatta,
						&EightHoursDay,
						&GoodFriday, // (d)
						&EasterMonday, // (e)
						&AnzacDay,
						&SovereignsBirthday,
						&RoyalHobartShow,
					};

					return cal1.get_schedule() | s | make_holiday_schedule(period, rules_not_moved);
				}

				// 0 - before the Statutory Holidays Amendment Act 2026
				static auto _make_generated_schedule_0(const years_period& period) -> schedule
				{
					return _make_common_schedule(period);
				}

				// 1 - as 0, with Easter Sunday (from 2027)
				static auto _make_generated_schedule_1(const years_period& period) -> schedule
				{
					return _make_common_schedule(period) | make_holiday_schedule(period, annual_holiday_storage{ &EasterSunday }); // (da)
				}

			}


			// Tasmania's statutory holidays by law, in Hobart, from 2012
			auto make_Hobart_calendar_versions() -> calendar_versions
			{
				const auto until = Epoch.get_until().year();

				auto cal0 = calendar{ SaturdaySundayWeekend, Hobart::_make_known_schedule_0() + Hobart::_make_generated_schedule_0(years_period{ 2013y, until }) };
				auto cal1 = calendar{ SaturdaySundayWeekend, Hobart::_make_known_schedule_1() + Hobart::_make_generated_schedule_0(years_period{ 2023y, until }) };
				auto cal2 = calendar{ SaturdaySundayWeekend, Hobart::_make_known_schedule_2() + Hobart::_make_generated_schedule_1(years_period{ 2030y, until }) };

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2022y / September / 11d, std::move(cal1) }, // National Day of Mourning announced by the Prime Minister (as for Sydney)
					{ 2026y / September / 1d, std::move(cal2) }, // the Statutory Holidays Amendment Act 2026 passed
				};
			}


		}

	}

}
