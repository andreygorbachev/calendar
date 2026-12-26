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


namespace gregorian
{

	namespace astronomy
	{

		// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 7 "Julian Day"
		// (internal, shared by equinoxes_solstices.h and moon_phases.h)


		namespace _julian_day
		{

			// a JDE as a point in time (the Julian Day of 1970-01-01 00:00, the epoch of sys_days, is 2440587.5)
			// (in the proleptic Gregorian calendar, as std::chrono - not in the Julian calendar before 15 October 1582, as the date in Meeus's chapter 7 is)
			inline constexpr auto to_sys_seconds(const double JDE) noexcept -> std::chrono::sys_seconds
			{
				const auto s = std::llround((JDE - 2'440'587.5) * 86'400.0);
				return std::chrono::sys_seconds{ std::chrono::seconds{ s } };
			}

		}

	}

}
