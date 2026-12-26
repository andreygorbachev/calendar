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

#include <numbers>
#include <cmath>


namespace gregorian
{

	namespace astronomy
	{

		// angles (internal, shared by equinoxes_solstices.h and moon_phases.h)


		namespace _angles
		{

			// reduced to the interval 0-360 degrees
			inline constexpr auto reduce_degrees(const double degrees) noexcept -> double
			{
				const auto d = std::fmod(degrees, 360.0);
				return d < 0.0 ? d + 360.0 : d;
			}

			inline constexpr auto radians(const double degrees) noexcept -> double
			{
				return degrees * std::numbers::pi / 180.0;
			}

		}

	}

}
