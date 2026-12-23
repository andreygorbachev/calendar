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
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <weekend.h>
#include <business_day_adjusters.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace gregorian
{

	using namespace util;

	namespace static_data
	{

		namespace Australia
		{

			// Sydney (New South Wales)
			//
			// from https://www.nsw.gov.au/about-nsw/public-holidays
			// (Bank Holiday - first Monday in August - is from Part 3A of the Retail Trading Act 2008, it is not a public holiday, so it is not included,
			// it is in a separate Australia/NSWBankHoliday calendar below)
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
					//2011y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2011y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2012y / August / 6d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2013y / August / 5d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2014y / August / 4d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2015y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2016y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2017y / August / 7d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2018y / August / 6d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2019y / August / 5d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2020y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2021y / August / 2d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2022y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2022y / August / 1d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2023y / August / 7d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2024y / August / 5d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2025y / August / 4d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2026y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2026y / August / 3d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2027y / August / 2d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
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
					//2027y / August / 2d, // Bank Holiday // not a public holiday (only retail bank branches and certain financial institutions are closed), see Australia/NSWBankHoliday below
					2027y / October / 4d, // Labour Day
					2027y / December / 25d, // Christmas Day
					2027y / December / 26d, // Boxing Day
					2027y / December / 27d, // Additional Day (for Christmas Day)
					2027y / December / 28d, // Additional Day (for Boxing Day)
				};


				static auto _make_known_schedule_0() -> schedule // before additional public holiday for 25 December 2011
				{
					return _make_known_schedule({
						_2011a, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023, _2024, _2025, _2026a, _2027a,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after additional public holiday for 25 December 2011
				{
					return _make_known_schedule({
						_2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023, _2024, _2025, _2026a, _2027a,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return _make_known_schedule({
						_2011b, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026a, _2027a,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after additional days for Anzac Day in 2026 and 2027
				{
					return _make_known_schedule({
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

					const auto s1 = make_holiday_schedule(
						period,
						rules_with_additional_day
					);

					// substitute moves weekend holidays to the following business day,
					// so the original (weekend) holidays are added back to keep them as holidays
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						s1
					};
					cal1.substitute(Following);

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					const auto AustraliaDay = named_holiday{ January / 26d }; // https://en.wikipedia.org/wiki/Australia_Day - official national day of Australia, marks the 1788 landing of the First Fleet at Sydney Cove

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
					const auto EasterSaturday = offset_holiday{ &_Easter, days{ -1 } };
					const auto EasterSunday = offset_holiday{ &_Easter, days{ 0 } };
					const auto AnzacDay = named_holiday{ April / 25d }; // https://en.wikipedia.org/wiki/Anzac_Day - national day of remembrance, marks the anniversary of the 1915 landing at Gallipoli
					const auto KingsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // https://en.wikipedia.org/wiki/King's_Official_Birthday - most Australian states and territories (but not Western Australia and Queensland) observe it on the second Monday in June // was Queen's Birthday until the accession of King Charles III in September 2022
					// the same rule is used in all calendar versions, including the ones from before September 2022 (when it was Queen's Birthday):
					// the date did not change, only the name - section 4(h) of Public Holidays Act 2010 was "Queen's Birthday" (second Monday in June)
					// in the versions before 13 January 2023 (https://legislation.nsw.gov.au/view/whole/pdf/inforce/2011-01-01/act-2010-115) and "King's Birthday" (second Monday in June) after,
					// so the generated dates are the same either way and no separate rule (or calendar version) is needed
					const auto LabourDay = weekday_indexed_holiday{ October / Monday[1] }; // https://en.wikipedia.org/wiki/Labour_Day#Australia - date varies between states and territories, it is the first Monday in October in New South Wales (as well as in Australian Capital Territory and South Australia) // the original celebration of the eight-hour day in NSW was on 1 October 1855 (https://en.wikipedia.org/wiki/Eight-hour_day_movement)

					const auto rules_not_moved = annual_holiday_storage{
						&GoodFriday, // (c) the Friday publicly observed as Good Friday
						&EasterSaturday, // (d) the day after Good Friday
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

					// s1 (before substitution) and cal1 (after substitution) are both included, because in NSW an additional public holiday is created
					// (the weekend day remains a public holiday), rather than the holiday being moved to the substitute day
					return s1 | cal1.get_schedule() | cal2.get_schedule() | s3;
				}

			}


			auto make_Sydney_calendar_versions() -> _calendar_versions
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



			// NSW Bank Holiday (Sydney banks)
			//
			// the Bank Holiday is not a public holiday in NSW, so it is not in the Sydney calendar above:
			// from https://www.nsw.gov.au/about-nsw/public-holidays - "The Bank Holiday is not a declared public holiday",
			// "Only retail bank branches and certain financial institutions are required to remain closed"
			// (Part 3A of the Retail Trading Act 2008, before 2012 Banks and Bank Holidays Act 1912)
			//
			// this calendar has only the Bank Holidays (and no weekend), so it is meant to be combined with the Sydney calendar
			// (e.g. Australia/Sydney | Australia/NSWBankHoliday for the days when Sydney banks are closed, as for SOFIA publication)

			namespace NSW_Bank_Holiday
			{

				// one day a year, so they are in one list
				const auto _bank_holidays = schedule::dates
				{
					// from the same sources as the Sydney calendar above
					// (each Bank Holiday is also listed, commented out, in the Sydney list for its year)

					2011y / August / 1d, // Bank Holiday
					2012y / August / 6d, // Bank Holiday
					2013y / August / 5d, // Bank Holiday
					2014y / August / 4d, // Bank Holiday
					2015y / August / 3d, // Bank Holiday
					2016y / August / 1d, // Bank Holiday
					2017y / August / 7d, // Bank Holiday
					2018y / August / 6d, // Bank Holiday
					2019y / August / 5d, // Bank Holiday
					2020y / August / 3d, // Bank Holiday
					2021y / August / 2d, // Bank Holiday
					2022y / August / 1d, // Bank Holiday
					2023y / August / 7d, // Bank Holiday
					2024y / August / 5d, // Bank Holiday
					2025y / August / 4d, // Bank Holiday
					2026y / August / 3d, // Bank Holiday
					2027y / August / 2d, // Bank Holiday
				};


				static auto _make_known_schedule_0() -> schedule
				{
					return schedule{ _bank_holidays }; // the period is made from the dates
				}

				static auto _make_generated_schedule_0() -> schedule
				{
					const auto BankHoliday = weekday_indexed_holiday{ August / Monday[1] }; // the first Monday in August

					const auto rules = annual_holiday_storage{
						&BankHoliday,
					};

					return make_holiday_schedule(
						years_period{ 2028y, Epoch.get_until().year() },
						rules
					);
				}

			}


			auto make_NSW_Bank_Holiday_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					NoWeekend,
					NSW_Bank_Holiday::_make_known_schedule_0() +
					NSW_Bank_Holiday::_make_generated_schedule_0()
				};

				// a single version, as the Bank Holiday was the first Monday in August in all the years covered
				// (and, as for the Sydney calendar above, the known part is available from the start)
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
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
					return _make_known_schedule({
						_2011,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Easter Sunday 2015
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015a,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the Friday before the AFL Grand Final and Easter Sunday every year
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b,
					});
				}

				static auto _make_known_schedule_3() -> schedule // after the AFL Grand Final date for 2016
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016,
					});
				}

				static auto _make_known_schedule_4() -> schedule // after the AFL Grand Final date for 2017
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017,
					});
				}

				static auto _make_known_schedule_5() -> schedule // after the AFL Grand Final date for 2018
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018,
					});
				}

				static auto _make_known_schedule_6() -> schedule // after the AFL Grand Final date for 2019
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
					});
				}

				static auto _make_known_schedule_7() -> schedule // after Public Holidays Amendment Act 2019
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
					});
				}

				static auto _make_known_schedule_8() -> schedule // after the AFL Grand Final date for 2020
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020a,
					});
				}

				static auto _make_known_schedule_9() -> schedule // after the new AFL Grand Final date for 2020
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b,
					});
				}

				static auto _make_known_schedule_10() -> schedule // after the AFL Grand Final date for 2021
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021,
					});
				}

				static auto _make_known_schedule_11() -> schedule // after the AFL Grand Final date for 2022
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022a,
					});
				}

				static auto _make_known_schedule_12() -> schedule // after National Day of Mourning for Queen Elizabeth II
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b,
					});
				}

				static auto _make_known_schedule_13() -> schedule // after the AFL Grand Final date for 2023
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023,
					});
				}

				static auto _make_known_schedule_14() -> schedule // after the AFL Grand Final date for 2024
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024,
					});
				}

				static auto _make_known_schedule_15() -> schedule // after the AFL Grand Final date for 2025
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024, _2025,
					});
				}

				static auto _make_known_schedule_16() -> schedule // after the AFL Grand Final date for 2026
				{
					return _make_known_schedule({
						_2011, _2012, _2013, _2014, _2015b, _2016, _2017, _2018, _2019,
						_2020b, _2021, _2022b, _2023, _2024, _2025, _2026,
					});
				}

				static auto _make_known_schedule_17() -> schedule // after the AFL Grand Final date for 2027
				{
					return _make_known_schedule({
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

					const auto s2 = make_holiday_schedule(
						period,
						rules_with_additional_day
					);

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						s2
					};
					cal2.substitute(Following);

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					const auto AustraliaDay = named_holiday{ January / 26d };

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
					const auto LabourDay = weekday_indexed_holiday{ March / Monday[2] };
					const auto EasterSaturday = offset_holiday{ &_Easter, days{ -1 } };
					const auto AnzacDay = named_holiday{ April / 25d };
					const auto QueensBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the same rule as KingsBirthday in _make_generated_schedule_7 below
					const auto MelbourneCup = weekday_indexed_holiday{ November / Tuesday[1] };

					const auto rules_not_moved = annual_holiday_storage{
						&LabourDay, // (d) the second Monday in March (Labour Day)
						&GoodFriday, // (e) Good Friday
						&EasterSaturday, // (f) the Saturday before Easter Sunday
						&EasterMonday, // (g) Easter Monday
						&AnzacDay, // (h) 25 April (ANZAC Day)
						&QueensBirthday, // (i) the second Monday in June (the day on which the anniversary of the birthday of the Sovereign is observed)
						&MelbourneCup, // (j) the first Tuesday in November (Melbourne Cup Day)
					};

					const auto s4 = make_holiday_schedule(
						period,
						rules_not_moved
					);

					return cal1.get_schedule() | s1 | s2 | cal2.get_schedule() | cal3.get_schedule() | s4;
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

					const auto s2 = make_holiday_schedule(
						period,
						rules_with_additional_day
					);

					auto cal2 = calendar{
						SaturdaySundayWeekend,
						s2
					};
					cal2.substitute(Following);

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					const auto AustraliaDay = named_holiday{ January / 26d };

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
					const auto LabourDay = weekday_indexed_holiday{ March / Monday[2] };
					const auto EasterSaturday = offset_holiday{ &_Easter, days{ -1 } };
					const auto EasterSunday = offset_holiday{ &_Easter, days{ 0 } };
					const auto GrandFinalFriday = weekday_last_holiday{ September / Friday[last] }; // an approximation - see _make_generated_schedule_7 below
					const auto AnzacDay = named_holiday{ April / 25d };
					const auto QueensBirthday = weekday_indexed_holiday{ June / Monday[2] }; // the same rule as KingsBirthday in _make_generated_schedule_7 below
					const auto MelbourneCup = weekday_indexed_holiday{ November / Tuesday[1] };

					const auto rules_not_moved = annual_holiday_storage{
						&LabourDay, // (d) the second Monday in March (Labour Day)
						&GoodFriday, // (e) Good Friday
						&EasterSaturday, // (f) the Saturday before Easter Sunday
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

					return cal1.get_schedule() | s1 | s2 | cal2.get_schedule() | cal3.get_schedule() | s4;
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

					const auto s1 = make_holiday_schedule(
						period,
						rules_with_additional_day
					);

					// substitute moves weekend holidays to the following business day,
					// so the original (weekend) holidays are added back to keep them as holidays
					auto cal1 = calendar{
						SaturdaySundayWeekend,
						s1
					};
					cal1.substitute(Following);

					// holidays which are moved to the following Monday if they fall on a Saturday or Sunday
					const auto AustraliaDay = named_holiday{ January / 26d }; // https://en.wikipedia.org/wiki/Australia_Day - official national day of Australia, marks the 1788 landing of the First Fleet at Sydney Cove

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
					const auto LabourDay = weekday_indexed_holiday{ March / Monday[2] }; // https://en.wikipedia.org/wiki/Labour_Day#Australia - date varies between states and territories, it is the second Monday in March in Victoria (as well as in Tasmania, where it is called Eight Hours Day) // Melbourne stonemasons won the eight-hour day in 1856 (https://en.wikipedia.org/wiki/Eight-hour_day_movement)
					const auto EasterSaturday = offset_holiday{ &_Easter, days{ -1 } };
					const auto EasterSunday = offset_holiday{ &_Easter, days{ 0 } };
					const auto AnzacDay = named_holiday{ April / 25d }; // https://en.wikipedia.org/wiki/Anzac_Day - national day of remembrance, marks the anniversary of the 1915 landing at Gallipoli
					const auto KingsBirthday = weekday_indexed_holiday{ June / Monday[2] }; // https://en.wikipedia.org/wiki/King's_Official_Birthday - most Australian states and territories (but not Western Australia and Queensland) observe it on the second Monday in June // was Queen's Birthday until the accession of King Charles III in September 2022
					// the same rule is used in all calendar versions, including the ones from before September 2022 (when it was Queen's Birthday):
					// section 6(i) of Public Holidays Act 1993 does not name the Sovereign ("the second Monday in June (the day on which the anniversary of the birthday of the Sovereign is observed)"),
					// so neither the date nor the Act changed - the generated dates are the same either way and no separate rule (or calendar version) is needed
					const auto GrandFinalFriday = weekday_last_holiday{ September / Friday[last] }; // https://en.wikipedia.org/wiki/AFL_Grand_Final - the Grand Final is traditionally played on the last Saturday in September at the MCG
					// the Act has no rule for the date (it follows the AFL schedule, which is published one season at a time, and the date cannot be accurately predicted -
					// https://en.wikipedia.org/wiki/Public_holidays_in_Australia), so the last Friday in September is used as an approximation:
					// "Friday before AFL Grand Final typically falls on the last Friday in September" (https://business.vic.gov.au/business-information/public-holidays/victorian-public-holidays-2028,
					// the same note is on the Business Victoria pages for 2018, 2019, 2024, 2025, 2026 and 2027);
					// the actual date replaces the approximation in the known part when announced
					const auto MelbourneCup = weekday_indexed_holiday{ November / Tuesday[1] }; // https://en.wikipedia.org/wiki/Melbourne_Cup - "the race that stops the nation", run at Flemington Racecourse // a non-metropolitan council can arrange a local holiday instead, but this calendar is for Melbourne

					const auto rules_not_moved = annual_holiday_storage{
						&LabourDay, // (d) the second Monday in March - always a Monday, so never on a weekend
						&GoodFriday, // (e) Good Friday
						&EasterSaturday, // (f) the Saturday before Easter Sunday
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

					// s1 (before substitution) and cal1 (after substitution) are both included, because in Victoria an additional public holiday is created
					// (the weekend day remains a public holiday), rather than the holiday being moved to the substitute day
					return s1 | cal1.get_schedule() | cal2.get_schedule() | s3;
				}

			}


			auto make_Melbourne_calendar_versions() -> _calendar_versions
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



			// to be added later:
			// Australia/Brisbane (Queensland)
			// Australia/Adelaide (South Australia)
			// Australia/Perth (Western Australia)
			// Australia/Hobart (Tasmania)
			// Australia/Darwin (Northern Territory)
			// Canberra (Australian Capital Territory) - Australia/Canberra and Australia/ACT are just links to Australia/Sydney in tzdata, but ACT has its own holidays, so it would need a different name

		}

	}

}
