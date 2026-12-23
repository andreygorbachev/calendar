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
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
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

		namespace Japan
		{

			const auto _ComingOfAgeDay = weekday_indexed_holiday{ January / Monday[2] };
			const auto _NationalFoundationDay = named_holiday{ February / 11d };
			const auto _EmperorNaruhitoBirthday = named_holiday{ February / 23d };
			const auto _ShowaDay = named_holiday{ April / 29d }; // established in 2007
			const auto _ConstitutionDay = named_holiday{ May / 3d };
			const auto _GreeneryDay = named_holiday{ May / 4d }; // In 2007, Greenery Day was moved to May 4, and April 29 took the name "Shōwa Day"
			const auto _ChildrensDay = named_holiday{ May / 5d };
			const auto _MarineDay = weekday_indexed_holiday{ July / Monday[3] }; // established in 1995 (first observed in 1996) 
			const auto _MountainDay = named_holiday{ August / 11d }; // established in 2014 (and first observed in 2016)
			const auto _RespectForTheAgedDay = weekday_indexed_holiday{ September / Monday[3] };
			const auto _SportsDay = weekday_indexed_holiday{ October / Monday[2] }; // formerly Health and Sports Day
			const auto _CultureDay = named_holiday{ November / 3d };
			const auto _LaborThanksgivingDay = named_holiday{ November / 23d };
			const auto _EmperorAkihitoBirthday = named_holiday{ December / 23d };

			// Vernal Equinox Day and Autumnal Equinox Day: "the day of the vernal equinox" (春分日) and "the day of the autumnal equinox" (秋分日) in Article 2,
			// that is the date of the equinox in Japan - Japan Standard Time, UTC+9 (with no daylight saving time since 1952, so no time zone database is needed;
			// the equinoxes are in TD rather than UT, but delta T, under 3 minutes in these years, does not change any date from 1955 to 2112,
			// as no equinox is that close to midnight in Japan - the closest are September 2012, 9.8 minutes before midnight, and September 2074, 5.7 minutes after)
			// the law gives no dates for them: the National Astronomical Observatory of Japan calculates them and announces them in the Official Gazette
			// in February of the year before (in its Rekiyoko, https://eco.mtk.nao.ac.jp/koyomi/yoko/), so the generated dates are our best guess
			// (they match all 146 official dates from 1955 to 2027 in the Cabinet Office list, and the Python holidays package from 2028 to 2099)
			const auto _VernalEquinoxDay = vernal_equinox{ std::chrono::hours{ 9 } };
			const auto _AutumnalEquinoxDay = autumnal_equinox{ std::chrono::hours{ 9 } };



			// the known dates are from the Cabinet Office list of national holidays and other holidays (国民の祝日・休日):
			// https://www8.cao.go.jp/chosei/shukujitsu/syukujitsu.csv ("昭和30年（1955年）から令和9年（2027年）国民の祝日", in Shift_JIS),
			// linked from https://www8.cao.go.jp/chosei/shukujitsu/gaiyou.html, retrieved on 20 December 2026
			// (Last-Modified 2 February 2026, 21,538 bytes, sha256 cec37a743c96995cdb9cb52b685c9003634682a9b0e1a640a6b9b96881fe964a);
			// the list covers 1955 to 2027 (here only from 2011); the names are the list's own, with a translation, and as the list calls both
			// a substitute holiday (Article 3(2) of the Act on National Holidays) and a citizens' holiday (Article 3(3)) 休日 (a holiday), which one it is is noted
			// (before 23 December 2026 the dates were from the Bank of Japan holiday schedule and Wayback Machine captures, commits ef677d6 and 5de56bf)

			const auto _2011 = schedule::dates
			{
				2011y / January / 1d, // 元日 (New Year's Day)
				2011y / January / 10d, // 成人の日 (Coming of Age Day)
				2011y / February / 11d, // 建国記念の日 (National Foundation Day)
				2011y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2011y / April / 29d, // 昭和の日 (Showa Day)
				2011y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2011y / May / 4d, // みどりの日 (Greenery Day)
				2011y / May / 5d, // こどもの日 (Children's Day)
				2011y / July / 18d, // 海の日 (Marine Day)
				2011y / September / 19d, // 敬老の日 (Respect for the Aged Day)
				2011y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2011y / October / 10d, // 体育の日 (Health and Sports Day)
				2011y / November / 3d, // 文化の日 (Culture Day)
				2011y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2011y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
			};

			const auto _2012 = schedule::dates
			{
				2012y / January / 1d, // 元日 (New Year's Day)
				2012y / January / 2d, // 休日 (substitute holiday, Article 3(2))
				2012y / January / 9d, // 成人の日 (Coming of Age Day)
				2012y / February / 11d, // 建国記念の日 (National Foundation Day)
				2012y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2012y / April / 29d, // 昭和の日 (Showa Day)
				2012y / April / 30d, // 休日 (substitute holiday, Article 3(2))
				2012y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2012y / May / 4d, // みどりの日 (Greenery Day)
				2012y / May / 5d, // こどもの日 (Children's Day)
				2012y / July / 16d, // 海の日 (Marine Day)
				2012y / September / 17d, // 敬老の日 (Respect for the Aged Day)
				2012y / September / 22d, // 秋分の日 (Autumnal Equinox Day)
				2012y / October / 8d, // 体育の日 (Health and Sports Day)
				2012y / November / 3d, // 文化の日 (Culture Day)
				2012y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2012y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2012y / December / 24d, // 休日 (substitute holiday, Article 3(2))
			};

			const auto _2013 = schedule::dates
			{
				2013y / January / 1d, // 元日 (New Year's Day)
				2013y / January / 14d, // 成人の日 (Coming of Age Day)
				2013y / February / 11d, // 建国記念の日 (National Foundation Day)
				2013y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2013y / April / 29d, // 昭和の日 (Showa Day)
				2013y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2013y / May / 4d, // みどりの日 (Greenery Day)
				2013y / May / 5d, // こどもの日 (Children's Day)
				2013y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2013y / July / 15d, // 海の日 (Marine Day)
				2013y / September / 16d, // 敬老の日 (Respect for the Aged Day)
				2013y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2013y / October / 14d, // 体育の日 (Health and Sports Day)
				2013y / November / 3d, // 文化の日 (Culture Day)
				2013y / November / 4d, // 休日 (substitute holiday, Article 3(2))
				2013y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2013y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
			};

			const auto _2014 = schedule::dates
			{
				2014y / January / 1d, // 元日 (New Year's Day)
				2014y / January / 13d, // 成人の日 (Coming of Age Day)
				2014y / February / 11d, // 建国記念の日 (National Foundation Day)
				2014y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2014y / April / 29d, // 昭和の日 (Showa Day)
				2014y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2014y / May / 4d, // みどりの日 (Greenery Day)
				2014y / May / 5d, // こどもの日 (Children's Day)
				2014y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2014y / July / 21d, // 海の日 (Marine Day)
				2014y / September / 15d, // 敬老の日 (Respect for the Aged Day)
				2014y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2014y / October / 13d, // 体育の日 (Health and Sports Day)
				2014y / November / 3d, // 文化の日 (Culture Day)
				2014y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2014y / November / 24d, // 休日 (substitute holiday, Article 3(2))
				2014y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
			};

			const auto _2015 = schedule::dates
			{
				2015y / January / 1d, // 元日 (New Year's Day)
				2015y / January / 12d, // 成人の日 (Coming of Age Day)
				2015y / February / 11d, // 建国記念の日 (National Foundation Day)
				2015y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2015y / April / 29d, // 昭和の日 (Showa Day)
				2015y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2015y / May / 4d, // みどりの日 (Greenery Day)
				2015y / May / 5d, // こどもの日 (Children's Day)
				2015y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2015y / July / 20d, // 海の日 (Marine Day)
				2015y / September / 21d, // 敬老の日 (Respect for the Aged Day)
				2015y / September / 22d, // 休日 (citizens' holiday, Article 3(3))
				2015y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2015y / October / 12d, // 体育の日 (Health and Sports Day)
				2015y / November / 3d, // 文化の日 (Culture Day)
				2015y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2015y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
			};

			const auto _2016 = schedule::dates
			{
				2016y / January / 1d, // 元日 (New Year's Day)
				2016y / January / 11d, // 成人の日 (Coming of Age Day)
				2016y / February / 11d, // 建国記念の日 (National Foundation Day)
				2016y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2016y / March / 21d, // 休日 (substitute holiday, Article 3(2))
				2016y / April / 29d, // 昭和の日 (Showa Day)
				2016y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2016y / May / 4d, // みどりの日 (Greenery Day)
				2016y / May / 5d, // こどもの日 (Children's Day)
				2016y / July / 18d, // 海の日 (Marine Day)
				2016y / August / 11d, // 山の日 (Mountain Day)
				2016y / September / 19d, // 敬老の日 (Respect for the Aged Day)
				2016y / September / 22d, // 秋分の日 (Autumnal Equinox Day)
				2016y / October / 10d, // 体育の日 (Health and Sports Day)
				2016y / November / 3d, // 文化の日 (Culture Day)
				2016y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2016y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
			};

			const auto _2017 = schedule::dates
			{
				2017y / January / 1d, // 元日 (New Year's Day)
				2017y / January / 2d, // 休日 (substitute holiday, Article 3(2))
				2017y / January / 9d, // 成人の日 (Coming of Age Day)
				2017y / February / 11d, // 建国記念の日 (National Foundation Day)
				2017y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2017y / April / 29d, // 昭和の日 (Showa Day)
				2017y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2017y / May / 4d, // みどりの日 (Greenery Day)
				2017y / May / 5d, // こどもの日 (Children's Day)
				2017y / July / 17d, // 海の日 (Marine Day)
				2017y / August / 11d, // 山の日 (Mountain Day)
				2017y / September / 18d, // 敬老の日 (Respect for the Aged Day)
				2017y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2017y / October / 9d, // 体育の日 (Health and Sports Day)
				2017y / November / 3d, // 文化の日 (Culture Day)
				2017y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2017y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
			};

			const auto _2018 = schedule::dates
			{
				2018y / January / 1d, // 元日 (New Year's Day)
				2018y / January / 8d, // 成人の日 (Coming of Age Day)
				2018y / February / 11d, // 建国記念の日 (National Foundation Day)
				2018y / February / 12d, // 休日 (substitute holiday, Article 3(2))
				2018y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2018y / April / 29d, // 昭和の日 (Showa Day)
				2018y / April / 30d, // 休日 (substitute holiday, Article 3(2))
				2018y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2018y / May / 4d, // みどりの日 (Greenery Day)
				2018y / May / 5d, // こどもの日 (Children's Day)
				2018y / July / 16d, // 海の日 (Marine Day)
				2018y / August / 11d, // 山の日 (Mountain Day)
				2018y / September / 17d, // 敬老の日 (Respect for the Aged Day)
				2018y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2018y / September / 24d, // 休日 (substitute holiday, Article 3(2))
				2018y / October / 8d, // 体育の日 (Health and Sports Day)
				2018y / November / 3d, // 文化の日 (Culture Day)
				2018y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2018y / December / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2018y / December / 24d, // 休日 (substitute holiday, Article 3(2))
			};

			const auto _2019 = schedule::dates
			{
				2019y / January / 1d, // 元日 (New Year's Day)
				2019y / January / 14d, // 成人の日 (Coming of Age Day)
				2019y / February / 11d, // 建国記念の日 (National Foundation Day)
				2019y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2019y / April / 29d, // 昭和の日 (Showa Day)
				2019y / April / 30d, // 休日 (citizens' holiday, Article 3(3))
				2019y / May / 1d, // 休日（祝日扱い） (treated as a national holiday)
				2019y / May / 2d, // 休日 (citizens' holiday, Article 3(3))
				2019y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2019y / May / 4d, // みどりの日 (Greenery Day)
				2019y / May / 5d, // こどもの日 (Children's Day)
				2019y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2019y / July / 15d, // 海の日 (Marine Day)
				2019y / August / 11d, // 山の日 (Mountain Day)
				2019y / August / 12d, // 休日 (substitute holiday, Article 3(2))
				2019y / September / 16d, // 敬老の日 (Respect for the Aged Day)
				2019y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2019y / October / 14d, // 体育の日（スポーツの日） (Health and Sports Day (Sports Day))
				2019y / October / 22d, // 休日（祝日扱い） (treated as a national holiday)
				2019y / November / 3d, // 文化の日 (Culture Day)
				2019y / November / 4d, // 休日 (substitute holiday, Article 3(2))
				2019y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2020 = schedule::dates
			{
				2020y / January / 1d, // 元日 (New Year's Day)
				2020y / January / 13d, // 成人の日 (Coming of Age Day)
				2020y / February / 11d, // 建国記念の日 (National Foundation Day)
				2020y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2020y / February / 24d, // 休日 (substitute holiday, Article 3(2))
				2020y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2020y / April / 29d, // 昭和の日 (Showa Day)
				2020y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2020y / May / 4d, // みどりの日 (Greenery Day)
				2020y / May / 5d, // こどもの日 (Children's Day)
				2020y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2020y / July / 23d, // 海の日 (Marine Day)
				2020y / July / 24d, // スポーツの日 (Sports Day)
				2020y / August / 10d, // 山の日 (Mountain Day)
				2020y / September / 21d, // 敬老の日 (Respect for the Aged Day)
				2020y / September / 22d, // 秋分の日 (Autumnal Equinox Day)
				2020y / November / 3d, // 文化の日 (Culture Day)
				2020y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2021 = schedule::dates
			{
				2021y / January / 1d, // 元日 (New Year's Day)
				2021y / January / 11d, // 成人の日 (Coming of Age Day)
				2021y / February / 11d, // 建国記念の日 (National Foundation Day)
				2021y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2021y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2021y / April / 29d, // 昭和の日 (Showa Day)
				2021y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2021y / May / 4d, // みどりの日 (Greenery Day)
				2021y / May / 5d, // こどもの日 (Children's Day)
				2021y / July / 22d, // 海の日 (Marine Day)
				2021y / July / 23d, // スポーツの日 (Sports Day)
				2021y / August / 8d, // 山の日 (Mountain Day)
				2021y / August / 9d, // 休日 (substitute holiday, Article 3(2))
				2021y / September / 20d, // 敬老の日 (Respect for the Aged Day)
				2021y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2021y / November / 3d, // 文化の日 (Culture Day)
				2021y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2022 = schedule::dates
			{
				2022y / January / 1d, // 元日 (New Year's Day)
				2022y / January / 10d, // 成人の日 (Coming of Age Day)
				2022y / February / 11d, // 建国記念の日 (National Foundation Day)
				2022y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2022y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2022y / April / 29d, // 昭和の日 (Showa Day)
				2022y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2022y / May / 4d, // みどりの日 (Greenery Day)
				2022y / May / 5d, // こどもの日 (Children's Day)
				2022y / July / 18d, // 海の日 (Marine Day)
				2022y / August / 11d, // 山の日 (Mountain Day)
				2022y / September / 19d, // 敬老の日 (Respect for the Aged Day)
				2022y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2022y / October / 10d, // スポーツの日 (Sports Day)
				2022y / November / 3d, // 文化の日 (Culture Day)
				2022y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2023 = schedule::dates
			{
				2023y / January / 1d, // 元日 (New Year's Day)
				2023y / January / 2d, // 休日 (substitute holiday, Article 3(2))
				2023y / January / 9d, // 成人の日 (Coming of Age Day)
				2023y / February / 11d, // 建国記念の日 (National Foundation Day)
				2023y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2023y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2023y / April / 29d, // 昭和の日 (Showa Day)
				2023y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2023y / May / 4d, // みどりの日 (Greenery Day)
				2023y / May / 5d, // こどもの日 (Children's Day)
				2023y / July / 17d, // 海の日 (Marine Day)
				2023y / August / 11d, // 山の日 (Mountain Day)
				2023y / September / 18d, // 敬老の日 (Respect for the Aged Day)
				2023y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2023y / October / 9d, // スポーツの日 (Sports Day)
				2023y / November / 3d, // 文化の日 (Culture Day)
				2023y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2024 = schedule::dates
			{
				2024y / January / 1d, // 元日 (New Year's Day)
				2024y / January / 8d, // 成人の日 (Coming of Age Day)
				2024y / February / 11d, // 建国記念の日 (National Foundation Day)
				2024y / February / 12d, // 休日 (substitute holiday, Article 3(2))
				2024y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2024y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2024y / April / 29d, // 昭和の日 (Showa Day)
				2024y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2024y / May / 4d, // みどりの日 (Greenery Day)
				2024y / May / 5d, // こどもの日 (Children's Day)
				2024y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2024y / July / 15d, // 海の日 (Marine Day)
				2024y / August / 11d, // 山の日 (Mountain Day)
				2024y / August / 12d, // 休日 (substitute holiday, Article 3(2))
				2024y / September / 16d, // 敬老の日 (Respect for the Aged Day)
				2024y / September / 22d, // 秋分の日 (Autumnal Equinox Day)
				2024y / September / 23d, // 休日 (substitute holiday, Article 3(2))
				2024y / October / 14d, // スポーツの日 (Sports Day)
				2024y / November / 3d, // 文化の日 (Culture Day)
				2024y / November / 4d, // 休日 (substitute holiday, Article 3(2))
				2024y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2025 = schedule::dates
			{
				2025y / January / 1d, // 元日 (New Year's Day)
				2025y / January / 13d, // 成人の日 (Coming of Age Day)
				2025y / February / 11d, // 建国記念の日 (National Foundation Day)
				2025y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2025y / February / 24d, // 休日 (substitute holiday, Article 3(2))
				2025y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2025y / April / 29d, // 昭和の日 (Showa Day)
				2025y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2025y / May / 4d, // みどりの日 (Greenery Day)
				2025y / May / 5d, // こどもの日 (Children's Day)
				2025y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2025y / July / 21d, // 海の日 (Marine Day)
				2025y / August / 11d, // 山の日 (Mountain Day)
				2025y / September / 15d, // 敬老の日 (Respect for the Aged Day)
				2025y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2025y / October / 13d, // スポーツの日 (Sports Day)
				2025y / November / 3d, // 文化の日 (Culture Day)
				2025y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
				2025y / November / 24d, // 休日 (substitute holiday, Article 3(2))
			};

			const auto _2026 = schedule::dates
			{
				2026y / January / 1d, // 元日 (New Year's Day)
				2026y / January / 12d, // 成人の日 (Coming of Age Day)
				2026y / February / 11d, // 建国記念の日 (National Foundation Day)
				2026y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2026y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2026y / April / 29d, // 昭和の日 (Showa Day)
				2026y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2026y / May / 4d, // みどりの日 (Greenery Day)
				2026y / May / 5d, // こどもの日 (Children's Day)
				2026y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2026y / July / 20d, // 海の日 (Marine Day)
				2026y / August / 11d, // 山の日 (Mountain Day)
				2026y / September / 21d, // 敬老の日 (Respect for the Aged Day)
				2026y / September / 22d, // 休日 (citizens' holiday, Article 3(3))
				2026y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2026y / October / 12d, // スポーツの日 (Sports Day)
				2026y / November / 3d, // 文化の日 (Culture Day)
				2026y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2027 = schedule::dates
			{
				2027y / January / 1d, // 元日 (New Year's Day)
				2027y / January / 11d, // 成人の日 (Coming of Age Day)
				2027y / February / 11d, // 建国記念の日 (National Foundation Day)
				2027y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2027y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2027y / March / 22d, // 休日 (substitute holiday, Article 3(2))
				2027y / April / 29d, // 昭和の日 (Showa Day)
				2027y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2027y / May / 4d, // みどりの日 (Greenery Day)
				2027y / May / 5d, // こどもの日 (Children's Day)
				2027y / July / 19d, // 海の日 (Marine Day)
				2027y / August / 11d, // 山の日 (Mountain Day)
				2027y / September / 20d, // 敬老の日 (Respect for the Aged Day)
				2027y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2027y / October / 11d, // スポーツの日 (Sports Day)
				2027y / November / 3d, // 文化の日 (Culture Day)
				2027y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};


			static auto _make_known_schedule_0() -> schedule
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020,
					_2021, _2022, _2023, _2024, _2025, _2026, _2027,
				});
			}

			// substitute holidays (Article 3(2), in this wording since 2007): when a national holiday falls on a Sunday,
			// the nearest following day which is not a national holiday is a holiday
			static auto _make_substitute_holidays(const schedule& national) -> schedule
			{
				auto cal = calendar{ SaturdaySundayWeekend, national };
				cal.substitute(SundayFollowing); // (Following would also skip a Saturday, but that could only matter after 5 national holidays in a row from a Monday)

				return cal.get_schedule() | national; // the national holidays on a Sunday stay as well (as in the Cabinet Office list)
			}

			// citizens' holidays (Article 3(3)): a day between two national holidays (which is not a national holiday itself) is a holiday
			// (from national holidays only, so not from substitute holidays)
			static auto _make_citizens_holidays(const schedule& national) -> schedule
			{
				auto citizens = schedule::dates{};
				for (const auto& d : national.get_dates())
				{
					const auto next = year_month_day{ sys_days{ d } + days{ 1 } };
					const auto after_next = year_month_day{ sys_days{ d } + days{ 2 } };
					if (!national.contains(next) && national.contains(after_next))
						citizens.insert(next);
				}

				return schedule{ national.get_period(), std::move(citizens) };
			}


			// the national holidays (Article 2), as in force since 1 January 2020 (Act No. 57 of 2018 renamed Health and Sports Day as Sports Day,
			// and Act No. 63 of 2017 moved the Emperor's Birthday to 23 February), with the substitute and citizens' holidays (Article 3)
			static auto _make_generated_schedule_0() -> schedule
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_ComingOfAgeDay,
					&_NationalFoundationDay,
					&_EmperorNaruhitoBirthday,
					&_VernalEquinoxDay,
					&_ShowaDay,
					&_ConstitutionDay,
					&_GreeneryDay,
					&_ChildrensDay,
					&_MarineDay,
					&_MountainDay,
					&_RespectForTheAgedDay,
					&_AutumnalEquinoxDay,
					&_SportsDay,
					&_CultureDay,
					&_LaborThanksgivingDay
				};

				const auto national = make_holiday_schedule(
					util::years_period{ 2028y, Epoch.get_until().year() },
					rules
				);

				return _make_substitute_holidays(national) | _make_citizens_holidays(national);
			}


			auto make_Tokyo_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0() +
					_make_generated_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}