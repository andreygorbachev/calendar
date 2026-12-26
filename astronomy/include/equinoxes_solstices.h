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

#include "julian_day.h"
#include "angles.h"

#include <chrono>
#include <cmath>
#include <ranges>


namespace gregorian
{

	namespace astronomy // we can replace these with just a lookup table for the Epoch at least (if we want things to be constexpr and as std::cos is not yet constexpr)
	{

		// from "Astronomical Algorithms" second edition 1998
		// by J.Meeus, chapter 27 "Equinoxes and Solstices" (chapter 7 "Julian Day" is in julian_day.h)
		//
		// march_equinox, june_solstice, september_equinox and december_solstice are the interface (below),
		// the rest is internal (in _equinoxes_solstices, named after the symbols in the book)


		namespace _equinoxes_solstices
		{

			inline constexpr auto Y(const int year) noexcept -> double
			{
				return (static_cast<double>(year) - 2'000.0) / 1'000.0;
			}


			inline constexpr auto T(const double JDE0) noexcept -> double
			{
				return (JDE0 - 2'451'545.0) / 36'525.0;
			}


			inline constexpr auto W(const double T) noexcept -> double
			{
				return _angles::radians(35'999.373 * T - 2.47);
			}


			inline constexpr auto delta_lambda(const double W) noexcept -> double
			{
				return 1.0 + 0.0334 * std::cos(W) + 0.0007 * std::cos(2.0 * W); // are these noexcept? should we handle (assert) errors from there
			}


			inline constexpr auto S(const double T) noexcept -> double
			{
				const auto A_values = {
					485.0,
					203.0,
					199.0,
					182.0,
					156.0,
					136.0,
					77.0,
					74.0,
					70.0,
					58.0,
					52.0,
					50.0,
					45.0,
					44.0,
					29.0,
					18.0,
					17.0,
					16.0,
					14.0,
					12.0,
					12.0,
					12.0,
					9.0,
					8.0
				};

				const auto B_values = {
					324.96,
					337.23,
					342.08,
					27.85,
					73.14,
					171.52,
					222.54,
					296.72,
					243.58,
					119.81,
					297.17,
					21.02,
					247.54,
					325.15,
					60.93,
					155.12,
					288.79,
					198.04,
					199.76,
					95.39,
					287.11,
					320.81,
					227.73,
					15.45
				};

				const auto C_values = {
					1'934.136,
					32'964.467,
					20.186,
					445'267.112,
					45'036.886,
					22'518.443,
					65'928.934,
					3'034.906,
					9'037.513,
					33'718.147,
					150.678,
					2'281.226,
					29'929.562,
					31'555.956,
					4'443.417,
					67'555.328,
					4'562.452,
					62'894.029,
					31'436.921,
					14'577.848,
					31'931.756,
					34'777.259,
					1'222.114,
					16'859.074
				};

				auto S = 0.0;
				for (const auto [A, B, C] : std::views::zip(A_values, B_values, C_values))
				{
					const auto b = _angles::radians(B);
					const auto c = _angles::radians(C);

					S += A * std::cos(b + c * T); // are these noexcept? should we handle (assert) errors from there
				}

				return S; // do we need to convert this to int?
			}


			inline constexpr auto JDE(const double JDE0, const double delta_lambda, const double S) noexcept -> double
			{
				return JDE0 + 0.00001 * S / delta_lambda;
			}



			// the instant (in TD) of an equinox or a solstice
			template<const double C0, const double C1, const double C2, const double C3, const double C4>
			constexpr auto equinox_solstice(const std::chrono::year& y) noexcept -> std::chrono::sys_seconds
			{
				const auto Y = _equinoxes_solstices::Y(static_cast<int>(y));

				const auto JDE0 = C0 + C1 * Y + C2 * Y * Y + C3 * Y * Y * Y + C4 * Y * Y * Y * Y; // use std::pow?

				const auto T = _equinoxes_solstices::T(JDE0);

				const auto W = _equinoxes_solstices::W(T);

				const auto delta_lambda = _equinoxes_solstices::delta_lambda(W);

				const auto S = _equinoxes_solstices::S(T);

				const auto JDE = _equinoxes_solstices::JDE(JDE0, delta_lambda, S);

				return _julian_day::to_sys_seconds(JDE);
			}

		}



		// the instants of the equinoxes and solstices of a year (in Dynamical Time, TD, not in Universal Time, UT - as the phases of the moon in moon_phases.h;
		// std::chrono has no clock for TD, so sys_seconds is used to hold it - to get UT, subtract delta T, which is 1 to 3 minutes from 2001 to 2100)

		inline constexpr auto march_equinox(const std::chrono::year& y) noexcept -> std::chrono::sys_seconds
		{
			return _equinoxes_solstices::equinox_solstice<2'451'623.80984, 365'242.37404, 0.05169, -0.00411, -0.00057>(y);
		}

		inline constexpr auto june_solstice(const std::chrono::year& y) noexcept -> std::chrono::sys_seconds
		{
			return _equinoxes_solstices::equinox_solstice<2'451'716.56767, 365241.62603, 0.00325, 0.00888, -0.00030>(y);
		}

		inline constexpr auto september_equinox(const std::chrono::year& y) noexcept -> std::chrono::sys_seconds
		{
			return _equinoxes_solstices::equinox_solstice<2'451'810.21715, 365'242.01767, -0.11575, 0.00337, 0.00078>(y);
		}

		inline constexpr auto december_solstice(const std::chrono::year& y) noexcept -> std::chrono::sys_seconds
		{
			return _equinoxes_solstices::equinox_solstice<2'451'900.05952, 365'242.74049, -0.06223, -0.00823, 0.00032>(y);
		}

	}

}
