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

#pragma once

#include <chrono>
#include <cmath>
#include <cassert>


namespace gregorian
{

	namespace astronomy
	{

		// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 7 "Julian Day"
		// (internal, shared by equinoxes_solstices.h and moon_phases.h)


		namespace _julian_day
		{

			// a JDE as a point in time (the Julian Day of 1970-01-01 00:00, the epoch of sys_days, is 2440587.5)
			inline auto to_sys_seconds(const double JDE) noexcept -> std::chrono::sys_seconds
			{
				const auto s = std::llround((JDE - 2'440'587.5) * 86'400.0);
				return std::chrono::sys_seconds{ std::chrono::seconds{ s } };
			}


			// a JD as a date (Meeus's algorithm, which gives a date in the Julian calendar before 15 October 1582, JD 2299161)

			inline auto alfa(const int Z) noexcept -> int
			{
				return static_cast<int>((static_cast<double>(Z) - 1'867'216.25) / 36'524.25);
			}

			inline auto A(const int Z) noexcept -> int
			{
				const auto alfa = _julian_day::alfa(Z);

				return Z + 1 + alfa - static_cast<int>(static_cast<double>(alfa) / 4.0);
			}

			inline auto B(const int A) noexcept -> int
			{
				return A + 1524;
			}

			inline auto C(const int B) noexcept -> int
			{
				return static_cast<int>((static_cast<double>(B) - 122.1) / 365.25);
			}

			inline auto D(const int C) noexcept -> int
			{
				return static_cast<int>(365.25 * static_cast<double>(C));
			}

			inline auto E(const int B, const int D) noexcept -> int
			{
				return static_cast<int>((static_cast<double>(B - D)) / 30.6001);
			}

			struct day_month_year
			{
				double day;
				int month;
				int year;
			};

			inline auto calculate_date(double JD) noexcept -> day_month_year
			{
				assert(JD > 0.0);

				JD += 0.5;

				auto integral = double{};
				const auto F = std::modf(JD, &integral);
				const auto Z = static_cast<int>(integral);

				const auto A = Z < 2'299'161 ? Z : _julian_day::A(Z);

				const auto B = _julian_day::B(A);

				const auto C = _julian_day::C(B);

				const auto D = _julian_day::D(C);

				const auto E = _julian_day::E(B, D);

				const auto day = static_cast<double>(B - D - static_cast<int>(30.6001 * static_cast<double>(E))) + F;

				const auto month = E < 14 ? E - 1 : E - 13;

				const auto year = month > 2 ? C - 4716 : C - 4715;

				return { day, month, year };
			}

		}

	}

}
