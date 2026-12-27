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

#include <annual_holiday_interface.h>
#include <annual_holidays.h>
#include <schedule.h>
#include <period.h>
#include <schedule.h>

#include <gtest/gtest.h>

#include <chrono>
#include <vector>

using namespace std::chrono;

using namespace gregorian::util;


namespace gregorian
{

	TEST(named_holiday, make_holiday_1)
	{
		static_assert(2023y / FirstDayOfJanuary == NewYearsDay.make_holiday(2023y));
	}

	TEST(named_holiday, make_holiday_2)
	{
		static_assert(2023y / LastDayOfDecember == NewYearsEve.make_holiday(2023y));
	}


	TEST(_easter_holiday, make_holiday_1)
	{
		static_assert(1961y / April / 2d == _Easter.make_holiday(1961y));
		static_assert(2023y / April / 9d == _Easter.make_holiday(2023y));

		// Earliest Easter
		static_assert(2285y / March / 22d == _Easter.make_holiday(2285y));

		// Latest Easter
		static_assert(2038y / April / 25d == _Easter.make_holiday(2038y));
	}

	TEST(_easter_holiday, make_holiday_2)
	{
		// U.S. Census Bureau, Easter dates from 1600 to 2099 - https://www.census.gov/data/software/x13as/genhol/easter-dates-frequency.html
		// (all 35 possible dates are here, and so are the years where m in the calculation is not 0: 1609, 1954, 1981, 2049 and 2076)
		const auto easters = std::vector<year_month_day>{
			1600y / April / 2d, 1601y / April / 22d, 1602y / April / 7d, 1603y / March / 30d, 1604y / April / 18d,
			1605y / April / 10d, 1606y / March / 26d, 1607y / April / 15d, 1608y / April / 6d, 1609y / April / 19d,
			1610y / April / 11d, 1611y / April / 3d, 1612y / April / 22d, 1613y / April / 7d, 1614y / March / 30d,
			1615y / April / 19d, 1616y / April / 3d, 1617y / March / 26d, 1618y / April / 15d, 1619y / March / 31d,
			1620y / April / 19d, 1621y / April / 11d, 1622y / March / 27d, 1623y / April / 16d, 1624y / April / 7d,
			1625y / March / 30d, 1626y / April / 12d, 1627y / April / 4d, 1628y / April / 23d, 1629y / April / 15d,
			1630y / March / 31d, 1631y / April / 20d, 1632y / April / 11d, 1633y / March / 27d, 1634y / April / 16d,
			1635y / April / 8d, 1636y / March / 23d, 1637y / April / 12d, 1638y / April / 4d, 1639y / April / 24d,
			1640y / April / 8d, 1641y / March / 31d, 1642y / April / 20d, 1643y / April / 5d, 1644y / March / 27d,
			1645y / April / 16d, 1646y / April / 1d, 1647y / April / 21d, 1648y / April / 12d, 1649y / April / 4d,
			1650y / April / 17d, 1651y / April / 9d, 1652y / March / 31d, 1653y / April / 13d, 1654y / April / 5d,
			1655y / March / 28d, 1656y / April / 16d, 1657y / April / 1d, 1658y / April / 21d, 1659y / April / 13d,
			1660y / March / 28d, 1661y / April / 17d, 1662y / April / 9d, 1663y / March / 25d, 1664y / April / 13d,
			1665y / April / 5d, 1666y / April / 25d, 1667y / April / 10d, 1668y / April / 1d, 1669y / April / 21d,
			1670y / April / 6d, 1671y / March / 29d, 1672y / April / 17d, 1673y / April / 2d, 1674y / March / 25d,
			1675y / April / 14d, 1676y / April / 5d, 1677y / April / 18d, 1678y / April / 10d, 1679y / April / 2d,
			1680y / April / 21d, 1681y / April / 6d, 1682y / March / 29d, 1683y / April / 18d, 1684y / April / 2d,
			1685y / April / 22d, 1686y / April / 14d, 1687y / March / 30d, 1688y / April / 18d, 1689y / April / 10d,
			1690y / March / 26d, 1691y / April / 15d, 1692y / April / 6d, 1693y / March / 22d, 1694y / April / 11d,
			1695y / April / 3d, 1696y / April / 22d, 1697y / April / 7d, 1698y / March / 30d, 1699y / April / 19d,

			1700y / April / 11d, 1701y / March / 27d, 1702y / April / 16d, 1703y / April / 8d, 1704y / March / 23d,
			1705y / April / 12d, 1706y / April / 4d, 1707y / April / 24d, 1708y / April / 8d, 1709y / March / 31d,
			1710y / April / 20d, 1711y / April / 5d, 1712y / March / 27d, 1713y / April / 16d, 1714y / April / 1d,
			1715y / April / 21d, 1716y / April / 12d, 1717y / March / 28d, 1718y / April / 17d, 1719y / April / 9d,
			1720y / March / 31d, 1721y / April / 13d, 1722y / April / 5d, 1723y / March / 28d, 1724y / April / 16d,
			1725y / April / 1d, 1726y / April / 21d, 1727y / April / 13d, 1728y / March / 28d, 1729y / April / 17d,
			1730y / April / 9d, 1731y / March / 25d, 1732y / April / 13d, 1733y / April / 5d, 1734y / April / 25d,
			1735y / April / 10d, 1736y / April / 1d, 1737y / April / 21d, 1738y / April / 6d, 1739y / March / 29d,
			1740y / April / 17d, 1741y / April / 2d, 1742y / March / 25d, 1743y / April / 14d, 1744y / April / 5d,
			1745y / April / 18d, 1746y / April / 10d, 1747y / April / 2d, 1748y / April / 14d, 1749y / April / 6d,
			1750y / March / 29d, 1751y / April / 11d, 1752y / April / 2d, 1753y / April / 22d, 1754y / April / 14d,
			1755y / March / 30d, 1756y / April / 18d, 1757y / April / 10d, 1758y / March / 26d, 1759y / April / 15d,
			1760y / April / 6d, 1761y / March / 22d, 1762y / April / 11d, 1763y / April / 3d, 1764y / April / 22d,
			1765y / April / 7d, 1766y / March / 30d, 1767y / April / 19d, 1768y / April / 3d, 1769y / March / 26d,
			1770y / April / 15d, 1771y / March / 31d, 1772y / April / 19d, 1773y / April / 11d, 1774y / April / 3d,
			1775y / April / 16d, 1776y / April / 7d, 1777y / March / 30d, 1778y / April / 19d, 1779y / April / 4d,
			1780y / March / 26d, 1781y / April / 15d, 1782y / March / 31d, 1783y / April / 20d, 1784y / April / 11d,
			1785y / March / 27d, 1786y / April / 16d, 1787y / April / 8d, 1788y / March / 23d, 1789y / April / 12d,
			1790y / April / 4d, 1791y / April / 24d, 1792y / April / 8d, 1793y / March / 31d, 1794y / April / 20d,
			1795y / April / 5d, 1796y / March / 27d, 1797y / April / 16d, 1798y / April / 8d, 1799y / March / 24d,

			1800y / April / 13d, 1801y / April / 5d, 1802y / April / 18d, 1803y / April / 10d, 1804y / April / 1d,
			1805y / April / 14d, 1806y / April / 6d, 1807y / March / 29d, 1808y / April / 17d, 1809y / April / 2d,
			1810y / April / 22d, 1811y / April / 14d, 1812y / March / 29d, 1813y / April / 18d, 1814y / April / 10d,
			1815y / March / 26d, 1816y / April / 14d, 1817y / April / 6d, 1818y / March / 22d, 1819y / April / 11d,
			1820y / April / 2d, 1821y / April / 22d, 1822y / April / 7d, 1823y / March / 30d, 1824y / April / 18d,
			1825y / April / 3d, 1826y / March / 26d, 1827y / April / 15d, 1828y / April / 6d, 1829y / April / 19d,
			1830y / April / 11d, 1831y / April / 3d, 1832y / April / 22d, 1833y / April / 7d, 1834y / March / 30d,
			1835y / April / 19d, 1836y / April / 3d, 1837y / March / 26d, 1838y / April / 15d, 1839y / March / 31d,
			1840y / April / 19d, 1841y / April / 11d, 1842y / March / 27d, 1843y / April / 16d, 1844y / April / 7d,
			1845y / March / 23d, 1846y / April / 12d, 1847y / April / 4d, 1848y / April / 23d, 1849y / April / 8d,
			1850y / March / 31d, 1851y / April / 20d, 1852y / April / 11d, 1853y / March / 27d, 1854y / April / 16d,
			1855y / April / 8d, 1856y / March / 23d, 1857y / April / 12d, 1858y / April / 4d, 1859y / April / 24d,
			1860y / April / 8d, 1861y / March / 31d, 1862y / April / 20d, 1863y / April / 5d, 1864y / March / 27d,
			1865y / April / 16d, 1866y / April / 1d, 1867y / April / 21d, 1868y / April / 12d, 1869y / March / 28d,
			1870y / April / 17d, 1871y / April / 9d, 1872y / March / 31d, 1873y / April / 13d, 1874y / April / 5d,
			1875y / March / 28d, 1876y / April / 16d, 1877y / April / 1d, 1878y / April / 21d, 1879y / April / 13d,
			1880y / March / 28d, 1881y / April / 17d, 1882y / April / 9d, 1883y / March / 25d, 1884y / April / 13d,
			1885y / April / 5d, 1886y / April / 25d, 1887y / April / 10d, 1888y / April / 1d, 1889y / April / 21d,
			1890y / April / 6d, 1891y / March / 29d, 1892y / April / 17d, 1893y / April / 2d, 1894y / March / 25d,
			1895y / April / 14d, 1896y / April / 5d, 1897y / April / 18d, 1898y / April / 10d, 1899y / April / 2d,

			1900y / April / 15d, 1901y / April / 7d, 1902y / March / 30d, 1903y / April / 12d, 1904y / April / 3d,
			1905y / April / 23d, 1906y / April / 15d, 1907y / March / 31d, 1908y / April / 19d, 1909y / April / 11d,
			1910y / March / 27d, 1911y / April / 16d, 1912y / April / 7d, 1913y / March / 23d, 1914y / April / 12d,
			1915y / April / 4d, 1916y / April / 23d, 1917y / April / 8d, 1918y / March / 31d, 1919y / April / 20d,
			1920y / April / 4d, 1921y / March / 27d, 1922y / April / 16d, 1923y / April / 1d, 1924y / April / 20d,
			1925y / April / 12d, 1926y / April / 4d, 1927y / April / 17d, 1928y / April / 8d, 1929y / March / 31d,
			1930y / April / 20d, 1931y / April / 5d, 1932y / March / 27d, 1933y / April / 16d, 1934y / April / 1d,
			1935y / April / 21d, 1936y / April / 12d, 1937y / March / 28d, 1938y / April / 17d, 1939y / April / 9d,
			1940y / March / 24d, 1941y / April / 13d, 1942y / April / 5d, 1943y / April / 25d, 1944y / April / 9d,
			1945y / April / 1d, 1946y / April / 21d, 1947y / April / 6d, 1948y / March / 28d, 1949y / April / 17d,
			1950y / April / 9d, 1951y / March / 25d, 1952y / April / 13d, 1953y / April / 5d, 1954y / April / 18d,
			1955y / April / 10d, 1956y / April / 1d, 1957y / April / 21d, 1958y / April / 6d, 1959y / March / 29d,
			1960y / April / 17d, 1961y / April / 2d, 1962y / April / 22d, 1963y / April / 14d, 1964y / March / 29d,
			1965y / April / 18d, 1966y / April / 10d, 1967y / March / 26d, 1968y / April / 14d, 1969y / April / 6d,
			1970y / March / 29d, 1971y / April / 11d, 1972y / April / 2d, 1973y / April / 22d, 1974y / April / 14d,
			1975y / March / 30d, 1976y / April / 18d, 1977y / April / 10d, 1978y / March / 26d, 1979y / April / 15d,
			1980y / April / 6d, 1981y / April / 19d, 1982y / April / 11d, 1983y / April / 3d, 1984y / April / 22d,
			1985y / April / 7d, 1986y / March / 30d, 1987y / April / 19d, 1988y / April / 3d, 1989y / March / 26d,
			1990y / April / 15d, 1991y / March / 31d, 1992y / April / 19d, 1993y / April / 11d, 1994y / April / 3d,
			1995y / April / 16d, 1996y / April / 7d, 1997y / March / 30d, 1998y / April / 12d, 1999y / April / 4d,

			2000y / April / 23d, 2001y / April / 15d, 2002y / March / 31d, 2003y / April / 20d, 2004y / April / 11d,
			2005y / March / 27d, 2006y / April / 16d, 2007y / April / 8d, 2008y / March / 23d, 2009y / April / 12d,
			2010y / April / 4d, 2011y / April / 24d, 2012y / April / 8d, 2013y / March / 31d, 2014y / April / 20d,
			2015y / April / 5d, 2016y / March / 27d, 2017y / April / 16d, 2018y / April / 1d, 2019y / April / 21d,
			2020y / April / 12d, 2021y / April / 4d, 2022y / April / 17d, 2023y / April / 9d, 2024y / March / 31d,
			2025y / April / 20d, 2026y / April / 5d, 2027y / March / 28d, 2028y / April / 16d, 2029y / April / 1d,
			2030y / April / 21d, 2031y / April / 13d, 2032y / March / 28d, 2033y / April / 17d, 2034y / April / 9d,
			2035y / March / 25d, 2036y / April / 13d, 2037y / April / 5d, 2038y / April / 25d, 2039y / April / 10d,
			2040y / April / 1d, 2041y / April / 21d, 2042y / April / 6d, 2043y / March / 29d, 2044y / April / 17d,
			2045y / April / 9d, 2046y / March / 25d, 2047y / April / 14d, 2048y / April / 5d, 2049y / April / 18d,
			2050y / April / 10d, 2051y / April / 2d, 2052y / April / 21d, 2053y / April / 6d, 2054y / March / 29d,
			2055y / April / 18d, 2056y / April / 2d, 2057y / April / 22d, 2058y / April / 14d, 2059y / March / 30d,
			2060y / April / 18d, 2061y / April / 10d, 2062y / March / 26d, 2063y / April / 15d, 2064y / April / 6d,
			2065y / March / 29d, 2066y / April / 11d, 2067y / April / 3d, 2068y / April / 22d, 2069y / April / 14d,
			2070y / March / 30d, 2071y / April / 19d, 2072y / April / 10d, 2073y / March / 26d, 2074y / April / 15d,
			2075y / April / 7d, 2076y / April / 19d, 2077y / April / 11d, 2078y / April / 3d, 2079y / April / 23d,
			2080y / April / 7d, 2081y / March / 30d, 2082y / April / 19d, 2083y / April / 4d, 2084y / March / 26d,
			2085y / April / 15d, 2086y / March / 31d, 2087y / April / 20d, 2088y / April / 11d, 2089y / April / 3d,
			2090y / April / 16d, 2091y / April / 8d, 2092y / March / 30d, 2093y / April / 12d, 2094y / April / 4d,
			2095y / April / 24d, 2096y / April / 15d, 2097y / March / 31d, 2098y / April / 20d, 2099y / April / 12d,
		};

		EXPECT_EQ(500u, easters.size());

		for (const auto& e : easters)
			EXPECT_EQ(e, _Easter.make_holiday(e.year()));
	}


	TEST(offset_holiday, make_holiday_1)
	{
		static_assert(2023y / April / 7d == GoodFriday.make_holiday(2023y));
	}

	TEST(offset_holiday, make_holiday_2)
	{
		static_assert(2023y / April / 10d == EasterMonday.make_holiday(2023y));
	}

	TEST(offset_holiday, make_holiday_3)
	{
		static_assert(2022y / May / 26d == AscensionDay.make_holiday(2022y));
		static_assert(2023y / May / 18d == AscensionDay.make_holiday(2023y));
		static_assert(2024y / May / 9d == AscensionDay.make_holiday(2024y));
		static_assert(2025y / May / 29d == AscensionDay.make_holiday(2025y));
	}

	TEST(offset_holiday, make_holiday_4)
	{
		static_assert(2022y / June / 6d == WhitMonday.make_holiday(2022y));
		static_assert(2023y / May / 29d == WhitMonday.make_holiday(2023y));
		static_assert(2024y / May / 20d == WhitMonday.make_holiday(2024y));
		static_assert(2025y / June / 9d == WhitMonday.make_holiday(2025y));
	}

	TEST(offset_holiday, make_holiday_5)
	{
		// Easter Sunday is April 5 in 2026
		static_assert(2026y / April / 2d == MaundyThursday.make_holiday(2026y));
		static_assert(2026y / April / 4d == HolySaturday.make_holiday(2026y));
		static_assert(2026y / April / 5d == EasterSunday.make_holiday(2026y));
		static_assert(2026y / May / 24d == WhitSunday.make_holiday(2026y));
		static_assert(2026y / June / 4d == CorpusChristi.make_holiday(2026y));
	}


	TEST(weekday_indexed_holiday, make_holiday)
	{
		constexpr auto h = weekday_indexed_holiday{ May / Monday[1] }; // Early May Bank Holiday

		static_assert(2023y / May / 1d == h.make_holiday(2023y));
	}


	TEST(weekday_last_holiday, make_holiday)
	{
		constexpr auto h = weekday_last_holiday{ May / Monday[last] }; // Spring Bank Holiday

		static_assert(2023y / May / 29d == h.make_holiday(2023y));
	}


	TEST(weekday_on_or_after_holiday, make_holiday_1)
	{
		static constexpr auto June20 = named_holiday{ June / 20d };
		constexpr auto h = weekday_on_or_after_holiday{ &June20, Saturday }; // Midsummer Day in Sweden

		static_assert(2026y / June / 20d == h.make_holiday(2026y)); // June 20 itself is a Saturday
		static_assert(2025y / June / 21d == h.make_holiday(2025y));
		static_assert(2027y / June / 26d == h.make_holiday(2027y)); // June 20 is a Sunday, so the latest day
	}

	TEST(weekday_on_or_after_holiday, make_holiday_2)
	{
		static constexpr auto October31 = named_holiday{ October / 31d };
		constexpr auto h = weekday_on_or_after_holiday{ &October31, Saturday }; // All Saints' Day in Sweden

		static_assert(2026y / October / 31d == h.make_holiday(2026y));
		static_assert(2025y / November / 1d == h.make_holiday(2025y)); // into the next month
		static_assert(2027y / November / 6d == h.make_holiday(2027y));
	}

	TEST(weekday_on_or_after_holiday, make_holiday_3)
	{
		static constexpr auto December29 = named_holiday{ December / 29d };
		constexpr auto h = weekday_on_or_after_holiday{ &December29, Saturday };

		static_assert(2023y / December / 30d == h.make_holiday(2023y));
		static_assert(2025y / January / 4d == h.make_holiday(2024y)); // into the next year
	}

	TEST(weekday_on_or_after_holiday, nearest_monday)
	{
		// the Monday nearest to a day is the first Monday on or after 3 days before it (never more than 3 days away, never a tie),
		// as for a New Zealand anniversary day
		static constexpr auto January22 = named_holiday{ January / 22d }; // Wellington
		static constexpr auto from = offset_holiday{ &January22, days{ -3 } };
		constexpr auto h = weekday_on_or_after_holiday{ &from, Monday };

		// 22 January on each day of the week
		static_assert(2018y / January / 22d == h.make_holiday(2018y)); // Monday - the same day
		static_assert(2013y / January / 21d == h.make_holiday(2013y)); // Tuesday - the Monday before
		static_assert(2014y / January / 20d == h.make_holiday(2014y)); // Wednesday - the Monday before
		static_assert(2015y / January / 19d == h.make_holiday(2015y)); // Thursday - the Monday before
		static_assert(2010y / January / 25d == h.make_holiday(2010y)); // Friday - the Monday after
		static_assert(2011y / January / 24d == h.make_holiday(2011y)); // Saturday - the Monday after
		static_assert(2012y / January / 23d == h.make_holiday(2012y)); // Sunday - the Monday after
	}

	TEST(weekday_on_or_after_holiday, nearest_monday_next_month)
	{
		static constexpr auto February1 = named_holiday{ February / 1d }; // Nelson
		static constexpr auto from = offset_holiday{ &February1, days{ -3 } }; // into the previous month
		constexpr auto h = weekday_on_or_after_holiday{ &from, Monday };

		static_assert(2027y / February / 1d == h.make_holiday(2027y)); // Monday - the same day
		static_assert(2025y / February / 3d == h.make_holiday(2025y)); // Saturday - the Monday after
		static_assert(2024y / January / 29d == h.make_holiday(2024y)); // Thursday - the Monday before, in January
	}


	TEST(weekday_on_or_before_holiday, make_holiday_1)
	{
		// Victoria Day in Canada (the Holidays Act, section 4: "The first Monday immediately preceding May 25")
		static constexpr auto May24 = named_holiday{ May / 24d };
		constexpr auto h = weekday_on_or_before_holiday{ &May24, Monday };

		static_assert(2026y / May / 18d == h.make_holiday(2026y)); // May 25 is a Monday, so the Monday immediately preceding it is May 18
		static_assert(2020y / May / 18d == h.make_holiday(2020y)); // the same (no CORRA was published on May 18, 2020)
		static_assert(2023y / May / 22d == h.make_holiday(2023y)); // May 25 is a Thursday
		static_assert(2024y / May / 20d == h.make_holiday(2024y)); // May 25 is a Saturday
		static_assert(2025y / May / 19d == h.make_holiday(2025y)); // May 25 is a Sunday
		static_assert(2027y / May / 24d == h.make_holiday(2027y)); // May 25 is a Tuesday, so May 24 itself (Bank of Canada holiday schedule)
	}

	TEST(weekday_on_or_before_holiday, make_holiday_2)
	{
		static constexpr auto June2 = named_holiday{ June / 2d };
		constexpr auto h = weekday_on_or_before_holiday{ &June2, Friday };

		static_assert(2026y / May / 29d == h.make_holiday(2026y)); // into the previous month
	}

	TEST(weekday_on_or_before_holiday, make_holiday_3)
	{
		static constexpr auto January2 = named_holiday{ January / 2d };
		constexpr auto h = weekday_on_or_before_holiday{ &January2, Saturday };

		static_assert(2027y / January / 2d == h.make_holiday(2027y)); // the day itself
		static_assert(2025y / December / 27d == h.make_holiday(2026y)); // into the previous year
	}


	TEST(vernal_equinox, make_holiday)
	{
		EXPECT_EQ(2024y / March / 20d, MarchEquinox.make_holiday(2024y)); // the dates themselves are tested in astronomy (equinoxes_solstices.cpp)
	}

	TEST(summer_solstice, make_holiday)
	{
		EXPECT_EQ(2024y / June / 20d, JuneSolstice.make_holiday(2024y));
	}

	TEST(autumnal_equinox, make_holiday)
	{
		EXPECT_EQ(2024y / September / 22d, SeptemberEquinox.make_holiday(2024y));
	}

	TEST(winter_solstice, make_holiday)
	{
		EXPECT_EQ(2024y / December / 21d, DecemberSolstice.make_holiday(2024y));
	}

	TEST(vernal_equinox, utc_offset)
	{
		// the March equinox of 2014 was on 20 March in UTC but on 21 March in Japan (UTC+9), where Vernal Equinox Day was 21 March
		// (the Cabinet Office list, https://www8.cao.go.jp/chosei/shukujitsu/syukujitsu.csv)
		EXPECT_EQ(2014y / March / 20d, vernal_equinox{}.make_holiday(2014y));
		EXPECT_EQ(2014y / March / 21d, vernal_equinox{ 9h }.make_holiday(2014y));
	}

	TEST(autumnal_equinox, utc_offset)
	{
		// the September equinox of 2013: 22 September in UTC, 23 September in Japan (Autumnal Equinox Day was 23 September)
		EXPECT_EQ(2013y / September / 22d, autumnal_equinox{}.make_holiday(2013y));
		EXPECT_EQ(2013y / September / 23d, autumnal_equinox{ 9h }.make_holiday(2013y));
	}

	TEST(annual_holiday, make_holiday_schedule_1)
	{
		const auto p = years_period{ 2023y, 2023y };

		const auto no_rules = annual_holiday_storage{};

		const auto s = make_holiday_schedule(p, no_rules);

		const auto no_holidays = schedule{
			days_period{ p.get_from() / FirstDayOfJanuary, p.get_until() / LastDayOfDecember },
			{}
		};

		EXPECT_EQ(no_holidays, s);
	}

	TEST(annual_holiday, make_holiday_schedule_2)
	{
		const auto p = years_period{ 2023y, 2023y };

		const auto r = annual_holiday_storage{ &NewYearsDay };

		const auto s = make_holiday_schedule(p, r);

		const auto expected = schedule{
			days_period{ p.get_from() / FirstDayOfJanuary, p.get_until() / LastDayOfDecember },
			{ 2023y / January / 1d }
		};

		EXPECT_EQ(expected, s);
	}

	TEST(annual_holiday, make_holiday_schedule_3)
	{
		const auto p = years_period{ 2023y, 2023y };

		const auto r = annual_holiday_storage{ &NewYearsDay, &NewYearsDay }; // duplicated holiday will be ignored

		const auto s = make_holiday_schedule(p, r);

		const auto expected = schedule{
			days_period{ p.get_from() / FirstDayOfJanuary, p.get_until() / LastDayOfDecember },
			{ 2023y / January / 1d }
		};

		EXPECT_EQ(expected, s);
	}

}
