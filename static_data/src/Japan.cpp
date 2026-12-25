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
#include <weekend.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <business_day_adjusters.h>

#include "citizens_holiday.h"

#include <utility>
#include <chrono>
#include <cassert>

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

			const auto _NewYearsDay2 = named_holiday{ January / 2d }; // for Asia/BOJ, not a national holiday
			const auto _NewYearsDay3 = named_holiday{ January / 3d }; // for Asia/BOJ, not a national holiday

			// Vernal Equinox Day and Autumnal Equinox Day: "the day of the vernal equinox" (春分日) and "the day of the autumnal equinox" (秋分日) in Article 2,
			// that is the date of the equinox in Japan - Japan Standard Time, UTC+9 (with no daylight saving time since 1952, so no time zone database is needed;
			// the equinoxes are in TD rather than UT, but delta T, under 3 minutes in these years, does not change any date from 1955 to 2112,
			// as no equinox is that close to midnight in Japan - the closest are September 2012, 9.8 minutes before midnight, and September 2074, 5.7 minutes after)
			// the law gives no dates for them: the National Astronomical Observatory of Japan calculates them and announces them in the Official Gazette
			// in February of the year before (in its Rekiyoko, https://eco.mtk.nao.ac.jp/koyomi/yoko/), so the generated dates are our best guess
			// (they match all 146 official dates from 1955 to 2027 in the Cabinet Office list, and the Python holidays package from 2028 to 2099)
			const auto _VernalEquinoxDay = vernal_equinox{ std::chrono::hours{ 9 } };
			const auto _AutumnalEquinoxDay = autumnal_equinox{ std::chrono::hours{ 9 } };



			// each announcement makes a new version of the calendar, numbered in the order of the announcements (0 is before any of them, see static_data.h):
			// the National Astronomical Observatory of Japan's Rekiyoko for the next year, which confirms its equinoxes (so its national holidays),
			// published in the first Official Gazette of February (https://eco.mtk.nao.ac.jp/koyomi/yoko/archives.html; the dates are from each year's PDF there - its Gazette line
			// to 2018, its header from 2022 - or, for 2019 to 2021, from the archives page),
			// and the changes to the law; a Rekiyoko which confirms what was generated makes the same calendar, so the registry drops it (see makers.cpp)
			// 1 - Rekiyoko for 2012 (_2012) - published on 1 February 2011 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2012.pdf
			// 2 - Rekiyoko for 2013 (_2013) - published on 1 February 2012 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2013.pdf
			// 3 - Rekiyoko for 2014 (_2014) - published on 1 February 2013 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2014.pdf
			// 4 - Rekiyoko for 2015 (_2015) - published on 3 February 2014 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2015.pdf
			// 5 - Mountain Day, 11 August from 2016 (Act No. 43 of 2014) - passed on 23 May 2014 - https://www.sangiin.go.jp/japanese/joho1/kousei/gian/186/meisai/m186090186009.htm
			// 6 - Rekiyoko for 2016 (_2016) - published on 2 February 2015 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2016.pdf
			// 7 - Rekiyoko for 2017 (_2017) - published on 1 February 2016 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2017.pdf
			// 8 - Rekiyoko for 2018 (_2018) - published on 1 February 2017 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2018.pdf
			// 9 - the Emperor's Birthday on 23 February from 1 May 2019 (Act No. 63 of 2017, Supplementary Provisions Articles 1 and 10, from the day after the abdication),
			//     as Cabinet Order No. 302 of 2017 set the abdication for 30 April 2019 - published on 13 December 2017
			//     (the act was passed on 9 June 2017, https://www.shugiin.go.jp/internet/itdb_housei.nsf/html/housei/19320170616063.htm,
			//     but it left the date to the Cabinet Order, so it is not a version, see static_data.h)
			// 10 - Rekiyoko for 2019 (_2019a) - published on 1 February 2018 - https://eco.mtk.nao.ac.jp/koyomi/yoko/archives.html
			//      (yoko2019.pdf there is its revised web version, see _2019a)
			// 11 - the 2020 Olympic moves (_2020): Marine Day on 23 July, Sports Day on 24 July and Mountain Day on 10 August 2020 (Act No. 55 of 2018,
			//      amending the Tokyo 2020 special measures act) - passed on 13 June 2018 - https://www.sangiin.go.jp/japanese/joho1/kousei/gian/196/meisai/m196090196027.htm
			//      (with it Act No. 57 of 2018, renaming Health and Sports Day as Sports Day from 2020, on the same day, so not a new rule, see _make_generated_schedule_9)
			// 12 - the enthronement holidays (_2019b): 1 May and 22 October 2019, treated as national holidays for Article 3(2) and (3), so also 30 April and 2 May
			//      (Act No. 99 of 2018) - passed on 8 December 2018 - https://www.sangiin.go.jp/japanese/joho1/kousei/gian/197/meisai/m197080197013.htm
			// 13 - Rekiyoko for 2020 (_2020, known already from the version 11) - published on 1 February 2019 - https://eco.mtk.nao.ac.jp/koyomi/yoko/archives.html
			// 14 - Rekiyoko for 2021 (_2021a) - published on 3 February 2020 - https://eco.mtk.nao.ac.jp/koyomi/yoko/archives.html
			//      (yoko2021.pdf there is its revised web version, see _2021a)
			// 15 - the 2021 Olympic moves (_2021b): Marine Day on 22 July, Sports Day on 23 July and Mountain Day on 8 August 2021, so 9 August a substitute holiday
			//      (Act No. 68 of 2020, amending the Tokyo 2020 special measures act; in force from 28 December 2020, but the dates are in the act itself)
			//      - passed on 27 November 2020 - https://www.sangiin.go.jp/japanese/joho1/kousei/gian/203/meisai/m203080201056.htm
			// 16 - Rekiyoko for 2022 (_2022) - published on 1 February 2021 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2022.pdf
			// 17 - Rekiyoko for 2023 (_2023) - published on 1 February 2022 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2023.pdf
			// 18 - Rekiyoko for 2024 (_2024) - published on 1 February 2023 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2024.pdf
			// 19 - Rekiyoko for 2025 (_2025) - published on 1 February 2024 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2025.pdf
			// 20 - Rekiyoko for 2026 (_2026) - published on 3 February 2025 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2026.pdf
			// 21 - Rekiyoko for 2027 (_2027) - published on 2 February 2026 - https://eco.mtk.nao.ac.jp/koyomi/yoko/pdf/yoko2027.pdf
			//
			// the known schedule of a version ends with the year of its latest Rekiyoko, or with a later year which has a one-off change,
			// and the later years are generated (see static_data.h);
			// a year which has different lists in the known schedules of different versions has a list for each of them (a, then b)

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

			const auto _2019a = schedule::dates
			{
				// the Rekiyoko for 2019 as in the Official Gazette of 1 February 2018 (its 15 national holidays and the 3 days it says become holidays),
				// that is yoko2019.pdf without the note its web version of 14 December 2018 added on 30 April, 1 May, 2 May and 22 October (Act No. 99 of 2018, see _2019b)
				// (the archives page lists the revisions); the names are as in the Cabinet Office list, but for 14 October, named as in the Rekiyoko
				2019y / January / 1d, // 元日 (New Year's Day)
				2019y / January / 14d, // 成人の日 (Coming of Age Day)
				2019y / February / 11d, // 建国記念の日 (National Foundation Day)
				2019y / March / 21d, // 春分の日 (Vernal Equinox Day)
				2019y / April / 29d, // 昭和の日 (Showa Day)
				2019y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2019y / May / 4d, // みどりの日 (Greenery Day)
				2019y / May / 5d, // こどもの日 (Children's Day)
				2019y / May / 6d, // 休日 (substitute holiday, Article 3(2))
				2019y / July / 15d, // 海の日 (Marine Day)
				2019y / August / 11d, // 山の日 (Mountain Day)
				2019y / August / 12d, // 休日 (substitute holiday, Article 3(2))
				2019y / September / 16d, // 敬老の日 (Respect for the Aged Day)
				2019y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2019y / October / 14d, // 体育の日 (Health and Sports Day)
				2019y / November / 3d, // 文化の日 (Culture Day)
				2019y / November / 4d, // 休日 (substitute holiday, Article 3(2))
				2019y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2019b = schedule::dates
			{
				// the Cabinet Office list, with the days of Act No. 99 of 2018 (1 May and 22 October 2019, treated as national holidays, and so 30 April and 2 May)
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
				// known from the version 11 (the Olympic moves), so before the Rekiyoko for 2020 confirmed its equinoxes, as generated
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

			const auto _2021a = schedule::dates
			{
				// the Rekiyoko for 2021 as in the Official Gazette of 3 February 2020, with the usual days for Marine Day, Mountain Day and Sports Day,
				// that is yoko2021.pdf without the change its web version of 4 December 2020 made for the 2021 Olympic moves (see _2021b)
				// (the archives page lists the revisions); the names are as in the Cabinet Office list
				2021y / January / 1d, // 元日 (New Year's Day)
				2021y / January / 11d, // 成人の日 (Coming of Age Day)
				2021y / February / 11d, // 建国記念の日 (National Foundation Day)
				2021y / February / 23d, // 天皇誕生日 (The Emperor's Birthday)
				2021y / March / 20d, // 春分の日 (Vernal Equinox Day)
				2021y / April / 29d, // 昭和の日 (Showa Day)
				2021y / May / 3d, // 憲法記念日 (Constitution Memorial Day)
				2021y / May / 4d, // みどりの日 (Greenery Day)
				2021y / May / 5d, // こどもの日 (Children's Day)
				2021y / July / 19d, // 海の日 (Marine Day)
				2021y / August / 11d, // 山の日 (Mountain Day)
				2021y / September / 20d, // 敬老の日 (Respect for the Aged Day)
				2021y / September / 23d, // 秋分の日 (Autumnal Equinox Day)
				2021y / October / 11d, // スポーツの日 (Sports Day)
				2021y / November / 3d, // 文化の日 (Culture Day)
				2021y / November / 23d, // 勤労感謝の日 (Labour Thanksgiving Day)
			};

			const auto _2021b = schedule::dates
			{
				// the Cabinet Office list, with the 2021 Olympic moves (Act No. 68 of 2020)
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


			static auto _make_known_schedule_0() -> schedule // before the Rekiyoko for 2012
			{
				return _make_known_schedule({
					_2011,
				});
			}

			static auto _make_known_schedule_1() -> schedule // after the Rekiyoko for 2012
			{
				return _make_known_schedule({
					_2011, _2012,
				});
			}

			static auto _make_known_schedule_2() -> schedule // after the Rekiyoko for 2013
			{
				return _make_known_schedule({
					_2011, _2012, _2013,
				});
			}

			static auto _make_known_schedule_3() -> schedule // after the Rekiyoko for 2014
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014,
				});
			}

			static auto _make_known_schedule_4() -> schedule // after the Rekiyoko for 2015
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015,
				});
			}

			static auto _make_known_schedule_6() -> schedule // after the Rekiyoko for 2016
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016,
				});
			}

			static auto _make_known_schedule_7() -> schedule // after the Rekiyoko for 2017
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017,
				});
			}

			static auto _make_known_schedule_8() -> schedule // after the Rekiyoko for 2018
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018,
				});
			}

			static auto _make_known_schedule_10() -> schedule // after the Rekiyoko for 2019
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019a,
				});
			}

			static auto _make_known_schedule_11() -> schedule // after the 2020 Olympic moves
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019a, _2020,
				});
			}

			static auto _make_known_schedule_12() -> schedule // after the enthronement holidays
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
				});
			}

			static auto _make_known_schedule_14() -> schedule // after the Rekiyoko for 2021
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021a,
				});
			}

			static auto _make_known_schedule_15() -> schedule // after the 2021 Olympic moves
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b,
				});
			}

			static auto _make_known_schedule_16() -> schedule // after the Rekiyoko for 2022
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b, _2022,
				});
			}

			static auto _make_known_schedule_17() -> schedule // after the Rekiyoko for 2023
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b, _2022, _2023,
				});
			}

			static auto _make_known_schedule_18() -> schedule // after the Rekiyoko for 2024
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b, _2022, _2023, _2024,
				});
			}

			static auto _make_known_schedule_19() -> schedule // after the Rekiyoko for 2025
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b, _2022, _2023, _2024, _2025,
				});
			}

			static auto _make_known_schedule_20() -> schedule // after the Rekiyoko for 2026
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b, _2022, _2023, _2024, _2025, _2026,
				});
			}

			static auto _make_known_schedule_21() -> schedule // after the Rekiyoko for 2027
			{
				return _make_known_schedule({
					_2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019b, _2020,
					_2021b, _2022, _2023, _2024, _2025, _2026, _2027,
				});
			}

			// the national holidays (Article 2), with the substitute and citizens' holidays (Article 3) in their wording since 2007
			static auto _make_generated_schedule(const schedule& national) -> schedule
			{
				// substitute holidays (Article 3(2), in this wording since 2007): when a national holiday falls on a Sunday,
				// the nearest following day which is not a national holiday is a holiday - and the Sunday remains a holiday, so add_substitutes (not substitute)
				auto cal = calendar{ SaturdaySundayWeekend, national };
				cal.add_substitutes(SundayFollowing); // (Following would also skip a Saturday, but that could only matter after 5 national holidays in a row from a Monday)

				return cal.get_schedule() | make_citizens_holidays_2007(national); // citizens' holidays (Article 3(3), see citizens_holiday.h)
			}

			// the same, with the national holidays from the rules
			static auto _make_generated_schedule(const years_period& period, const annual_holiday_storage& rules) -> schedule
			{
				return _make_generated_schedule(make_holiday_schedule(period, rules));
			}

			// 0 - the rules before any of the announcements: as in force since 1 January 2007 (Act No. 43 of 2005 made 29 April Showa Day,
			// moved Greenery Day to 4 May, and gave Article 3 its present wording), used by the versions 0 to 4, as the Rekiyoko changes no rule
			static auto _make_generated_schedule_0(const years_period& period) -> schedule
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_ComingOfAgeDay,
					&_NationalFoundationDay,
					&_VernalEquinoxDay,
					&_ShowaDay,
					&_ConstitutionDay,
					&_GreeneryDay,
					&_ChildrensDay,
					&_MarineDay,
					&_RespectForTheAgedDay,
					&_AutumnalEquinoxDay,
					&_SportsDay, // Health and Sports Day then, on the same day
					&_CultureDay,
					&_LaborThanksgivingDay,
					&_EmperorAkihitoBirthday
				};

				return _make_generated_schedule(period, rules);
			}

			// 5 - with Mountain Day (Act No. 43 of 2014, in force from 1 January 2016), used by the versions 5 to 8
			static auto _make_generated_schedule_5(const years_period& period) -> schedule
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_ComingOfAgeDay,
					&_NationalFoundationDay,
					&_VernalEquinoxDay,
					&_ShowaDay,
					&_ConstitutionDay,
					&_GreeneryDay,
					&_ChildrensDay,
					&_MarineDay,
					&_MountainDay,
					&_RespectForTheAgedDay,
					&_AutumnalEquinoxDay,
					&_SportsDay, // Health and Sports Day then, on the same day
					&_CultureDay,
					&_LaborThanksgivingDay,
					&_EmperorAkihitoBirthday
				};

				return _make_generated_schedule(period, rules);
			}

			// 9 - the Emperor's Birthday on 23 February from 2020 (Act No. 63 of 2017 moved it from 23 December, from 1 May 2019, so 2019 has none),
			// used by the versions 9 to 21;
			// Act No. 57 of 2018 renamed Health and Sports Day as Sports Day from 2020, on the same day, so it is not a new rule
			static auto _make_generated_schedule_9(const years_period& period) -> schedule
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

				if (period.get_from() > 2019y)
					return _make_generated_schedule(period, rules);

				assert(period.get_from() == 2019y); // the rules before 2019 are in the earlier generated schedules

				// 2019: no Emperor's Birthday (23 December was the last in 2018, 23 February is the first in 2020)
				const auto rules_2019 = annual_holiday_storage{
					&NewYearsDay,
					&_ComingOfAgeDay,
					&_NationalFoundationDay,
					&_VernalEquinoxDay,
					&_ShowaDay,
					&_ConstitutionDay,
					&_GreeneryDay,
					&_ChildrensDay,
					&_MarineDay,
					&_MountainDay,
					&_RespectForTheAgedDay,
					&_AutumnalEquinoxDay,
					&_SportsDay, // Health and Sports Day then, on the same day
					&_CultureDay,
					&_LaborThanksgivingDay
				};

				return _make_generated_schedule( // Article 3 once, over both parts
					make_holiday_schedule(years_period{ 2019y, 2019y }, rules_2019) +
					make_holiday_schedule(years_period{ 2020y, period.get_until() }, rules)
				);
			}


			auto make_Tokyo_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0() +
					_make_generated_schedule_0(years_period{ 2012y, Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_1() +
					_make_generated_schedule_0(years_period{ 2013y, Epoch.get_until().year() })
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_2() +
					_make_generated_schedule_0(years_period{ 2014y, Epoch.get_until().year() })
				};

				auto cal3 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_3() +
					_make_generated_schedule_0(years_period{ 2015y, Epoch.get_until().year() })
				};

				auto cal4 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_4() +
					_make_generated_schedule_0(years_period{ 2016y, Epoch.get_until().year() })
				};

				auto cal5 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_4() + // a law adds no known year
					_make_generated_schedule_5(years_period{ 2016y, Epoch.get_until().year() })
				};

				auto cal6 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_6() +
					_make_generated_schedule_5(years_period{ 2017y, Epoch.get_until().year() })
				};

				auto cal7 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_7() +
					_make_generated_schedule_5(years_period{ 2018y, Epoch.get_until().year() })
				};

				auto cal8 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_8() +
					_make_generated_schedule_5(years_period{ 2019y, Epoch.get_until().year() })
				};

				auto cal9 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_8() + // a decree adds no known year
					_make_generated_schedule_9(years_period{ 2019y, Epoch.get_until().year() })
				};

				auto cal10 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_10() +
					_make_generated_schedule_9(years_period{ 2020y, Epoch.get_until().year() })
				};

				auto cal11 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_11() +
					_make_generated_schedule_9(years_period{ 2021y, Epoch.get_until().year() })
				};

				auto cal12 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_12() +
					_make_generated_schedule_9(years_period{ 2021y, Epoch.get_until().year() })
				};

				auto cal13 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_12() + // the Rekiyoko for 2020 adds no known year, as 2020 was known from the version 11
					_make_generated_schedule_9(years_period{ 2021y, Epoch.get_until().year() })
				};

				auto cal14 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_14() +
					_make_generated_schedule_9(years_period{ 2022y, Epoch.get_until().year() })
				};

				auto cal15 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_15() +
					_make_generated_schedule_9(years_period{ 2022y, Epoch.get_until().year() })
				};

				auto cal16 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_16() +
					_make_generated_schedule_9(years_period{ 2023y, Epoch.get_until().year() })
				};

				auto cal17 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_17() +
					_make_generated_schedule_9(years_period{ 2024y, Epoch.get_until().year() })
				};

				auto cal18 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_18() +
					_make_generated_schedule_9(years_period{ 2025y, Epoch.get_until().year() })
				};

				auto cal19 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_19() +
					_make_generated_schedule_9(years_period{ 2026y, Epoch.get_until().year() })
				};

				auto cal20 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_20() +
					_make_generated_schedule_9(years_period{ 2027y, Epoch.get_until().year() })
				};

				auto cal21 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_21() +
					_make_generated_schedule_9(years_period{ 2028y, Epoch.get_until().year() })
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2011y / February / 1d, std::move(cal1) },
					{ 2012y / February / 1d, std::move(cal2) },
					{ 2013y / February / 1d, std::move(cal3) },
					{ 2014y / February / 3d, std::move(cal4) },
					{ 2014y / May / 23d, std::move(cal5) },
					{ 2015y / February / 2d, std::move(cal6) },
					{ 2016y / February / 1d, std::move(cal7) },
					{ 2017y / February / 1d, std::move(cal8) },
					{ 2017y / December / 13d, std::move(cal9) },
					{ 2018y / February / 1d, std::move(cal10) },
					{ 2018y / June / 13d, std::move(cal11) },
					{ 2018y / December / 8d, std::move(cal12) },
					{ 2019y / February / 1d, std::move(cal13) },
					{ 2020y / February / 3d, std::move(cal14) },
					{ 2020y / November / 27d, std::move(cal15) },
					{ 2021y / February / 1d, std::move(cal16) },
					{ 2022y / February / 1d, std::move(cal17) },
					{ 2023y / February / 1d, std::move(cal18) },
					{ 2024y / February / 1d, std::move(cal19) },
					{ 2025y / February / 3d, std::move(cal20) },
					{ 2026y / February / 2d, std::move(cal21) },
				};
			}


			// the Bank of Japan's holidays (Statement of Business Procedures, Article 4(1), in force since 1 April 1998, https://www.boj.or.jp/about/boj_law/ghousyo.htm):
			// the holidays of the Act on National Holidays (so the national holidays of Asia/Tokyo, with its versions), 31 December to 3 January,
			// and Saturdays and Sundays; the banks' holidays (Banking Act, Article 15, and its Enforcement Order, Article 5) are the same days,
			// so one calendar for both for now (they are in different rules, so they might need separate calendars one day);
			// Article 4(4) lets the Bank close on other days too, announced at its offices - none from 2011, as TONA was published on every other weekday
			auto make_BOJ_calendar_versions() -> _calendar_versions
			{
				const auto year_end = annual_holiday_storage{
					&NewYearsEve,
					&_NewYearsDay2,
					&_NewYearsDay3
				};

				auto result = _calendar_versions{};
				for (const auto& [date, cal] : make_Tokyo_calendar_versions())
				{
					const auto& s = cal.get_schedule();
					const auto& p = s.get_period();

					result.emplace(
						date,
						calendar{
							SaturdaySundayWeekend,
							s | make_holiday_schedule(years_period{ p.get_from().year(), p.get_until().year() }, year_end)
						}
					);
				}

				return result;
			}

		}

	}

}