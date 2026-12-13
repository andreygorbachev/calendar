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

#pragma once

#include <chrono>
#include <numbers>
#include <cmath>
#include <ranges>


namespace gregorian
{

	namespace static_data
	{

		// Matariki public holiday (New Zealand) - to be added: the Friday closest to the Tangaroa lunar period of the lunar month Pipiri
		// (see the Matariki Advisory Committee, "Matariki Dates 2022 - 2052", Final Report V2, 21 May 2021)
		//
		// internal functions used by it:


		// the instant of the last quarter moon (the Tangaroa lunar period starts with it)
		//
		// from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 49 "Phases of the Moon"
		// (as equinoxes_solstices.h, which is from the same book - the same style is followed here,
		// the functions are named after the symbols in the book, and are in static_data, so they do not clash with the ones for equinoxes)
		//
		// the results are in Dynamical Time (TD), not in Universal Time (UT), as Meeus calculates them
		// (std::chrono has no clock for TD, so sys_seconds is used to hold it - to get UT, subtract delta T, which is 1 to 3 minutes from 2001 to 2100)
		//
		// Meeus gives the accuracy (for 1980 to mid-2020, compared with ELP-2000/82 and VSOP87) of a last quarter as 3.8 seconds (mean) and 13.0 seconds (maximum)
		//
		// ToDo: only the last quarter is needed for Matariki, but if we ever consider moving this out of static_data and making it more generic
		// (e.g. next to equinoxes_solstices.h), we might want to add the other phases of the moon (new moon, first quarter and full moon),
		// which are in the same chapter of Meeus (and in the same NASA tables as the test data)


		// (49.2) approximate k for a year with decimals - an integer k gives a new moon, an integer + 0.75 gives a last quarter
		inline auto _k_approximate(const double year) noexcept -> double
		{
			return (year - 2'000.0) * 12.3685;
		}

		// the nearest last quarter to an approximate k (an integer + 0.75, as "any other value for k will give meaningless results")
		inline auto _k_last_quarter(const double k_approximate) noexcept -> double
		{
			return std::round(k_approximate - 0.75) + 0.75;
		}


		// (49.3) time in Julian centuries since the epoch 2000.0
		inline auto _T(const double k) noexcept -> double
		{
			return k / 1'236.85;
		}


		// (49.1) the mean phase
		inline auto _JDE0(const double k, const double T) noexcept -> double
		{
			return
				2'451'550.09766 +
				29.530588861 * k +
				0.00015437 * T * T -
				0.000000150 * T * T * T +
				0.00000000073 * T * T * T * T;
		}


		// (47.6) for the eccentricity of the Earth's orbit around the Sun
		inline auto _E(const double T) noexcept -> double
		{
			return 1.0 - 0.002516 * T - 0.0000074 * T * T;
		}


		// reduced to the interval 0-360 degrees
		inline auto _reduce_degrees(const double degrees) noexcept -> double
		{
			const auto d = std::fmod(degrees, 360.0);
			return d < 0.0 ? d + 360.0 : d;
		}

		inline auto _radians(const double degrees) noexcept -> double
		{
			return degrees * std::numbers::pi / 180.0;
		}


		// (49.4) Sun's mean anomaly, in degrees
		inline auto _M(const double k, const double T) noexcept -> double
		{
			return _reduce_degrees(
				2.5534 +
				29.10535670 * k -
				0.0000014 * T * T -
				0.00000011 * T * T * T
			);
		}

		// (49.5) Moon's mean anomaly, in degrees
		inline auto _M_prime(const double k, const double T) noexcept -> double
		{
			return _reduce_degrees(
				201.5643 +
				385.81693528 * k +
				0.0107582 * T * T +
				0.00001238 * T * T * T -
				0.000000058 * T * T * T * T
			);
		}

		// (49.6) Moon's argument of latitude, in degrees
		inline auto _F(const double k, const double T) noexcept -> double
		{
			return _reduce_degrees(
				160.7108 +
				390.67050284 * k -
				0.0016118 * T * T -
				0.00000227 * T * T * T +
				0.000000011 * T * T * T * T
			);
		}

		// (49.7) longitude of the ascending node of the lunar orbit, in degrees
		inline auto _Omega(const double k, const double T) noexcept -> double
		{
			return _reduce_degrees(
				124.7746 -
				1.56375588 * k +
				0.0020672 * T * T +
				0.00000215 * T * T * T
			);
		}


		// the periodic terms for the first and last quarters
		// (each term is coefficient * E^power * sin(a * M' + b * M + c * F + d * Omega))
		inline auto _quarter_periodic_terms(const double E, const double M, const double M_prime, const double F, const double Omega) noexcept -> double
		{
			struct term final
			{
				double coefficient;
				int E_power;
				int M_prime;
				int M;
				int F;
				int Omega;
			};

			const auto terms = {
				term{ -0.62801, 0, 1, 0, 0, 0 }, // sin M'
				term{ +0.17172, 1, 0, 1, 0, 0 }, // E sin M
				term{ -0.01183, 1, 1, 1, 0, 0 }, // E sin(M' + M)
				term{ +0.00862, 0, 2, 0, 0, 0 }, // sin 2M'
				term{ +0.00804, 0, 0, 0, 2, 0 }, // sin 2F
				term{ +0.00454, 1, 1, -1, 0, 0 }, // E sin(M' - M)
				term{ +0.00204, 2, 0, 2, 0, 0 }, // E^2 sin 2M
				term{ -0.00180, 0, 1, 0, -2, 0 }, // sin(M' - 2F)
				term{ -0.00070, 0, 1, 0, 2, 0 }, // sin(M' + 2F)
				term{ -0.00040, 0, 3, 0, 0, 0 }, // sin 3M'
				term{ -0.00034, 1, 2, -1, 0, 0 }, // E sin(2M' - M)
				term{ +0.00032, 1, 0, 1, 2, 0 }, // E sin(M + 2F)
				term{ +0.00032, 1, 0, 1, -2, 0 }, // E sin(M - 2F)
				term{ -0.00028, 2, 1, 2, 0, 0 }, // E^2 sin(M' + 2M)
				term{ +0.00027, 1, 2, 1, 0, 0 }, // E sin(2M' + M)
				term{ -0.00017, 0, 0, 0, 0, 1 }, // sin Omega
				term{ -0.00005, 0, 1, -1, -2, 0 }, // sin(M' - M - 2F)
				term{ +0.00004, 0, 2, 0, 2, 0 }, // sin(2M' + 2F)
				term{ -0.00004, 0, 1, 1, 2, 0 }, // sin(M' + M + 2F)
				term{ +0.00004, 0, 1, -2, 0, 0 }, // sin(M' - 2M)
				term{ +0.00003, 0, 1, 1, -2, 0 }, // sin(M' + M - 2F)
				term{ +0.00003, 0, 0, 3, 0, 0 }, // sin 3M
				term{ +0.00002, 0, 2, 0, -2, 0 }, // sin(2M' - 2F)
				term{ +0.00002, 0, 1, -1, 2, 0 }, // sin(M' - M + 2F)
				term{ -0.00002, 0, 3, 1, 0, 0 }, // sin(3M' + M)
			};

			auto sum = 0.0;
			for (const auto& t : terms)
			{
				const auto argument = t.M_prime * M_prime + t.M * M + t.F * F + t.Omega * Omega;
				sum += t.coefficient * std::pow(E, t.E_power) * std::sin(_radians(argument)); // are these noexcept? should we handle (assert) errors from there
			}

			return sum;
		}


		// the additional correction for the quarters (+W for the first quarter, -W for the last quarter)
		inline auto _W(const double E, const double M, const double M_prime, const double F) noexcept -> double
		{
			return
				0.00306 -
				0.00038 * E * std::cos(_radians(M)) +
				0.00026 * std::cos(_radians(M_prime)) -
				0.00002 * std::cos(_radians(M_prime - M)) +
				0.00002 * std::cos(_radians(M_prime + M)) +
				0.00002 * std::cos(_radians(2.0 * F));
		}


		// the additional corrections for all phases (from the planetary arguments A1 to A14)
		inline auto _additional_corrections(const double k, const double T) noexcept -> double
		{
			const auto A = {
				299.77 + 0.107408 * k - 0.009173 * T * T, // A1
				251.88 + 0.016321 * k, // A2
				251.83 + 26.651886 * k, // A3
				349.42 + 36.412478 * k, // A4
				84.66 + 18.206239 * k, // A5
				141.74 + 53.303771 * k, // A6
				207.14 + 2.453732 * k, // A7
				154.84 + 7.306860 * k, // A8
				34.52 + 27.261239 * k, // A9
				207.19 + 0.121824 * k, // A10
				291.34 + 1.844379 * k, // A11
				161.72 + 24.198154 * k, // A12
				239.56 + 25.513099 * k, // A13
				331.55 + 3.592518 * k // A14
			};

			const auto coefficients = {
				0.000325,
				0.000165,
				0.000164,
				0.000126,
				0.000110,
				0.000062,
				0.000060,
				0.000056,
				0.000047,
				0.000042,
				0.000040,
				0.000037,
				0.000035,
				0.000023
			};

			auto sum = 0.0;
			for (const auto [a, c] : std::views::zip(A, coefficients))
				sum += c * std::sin(_radians(a));

			return sum;
		}


		// the JDE (in TD) of the last quarter for k (an integer + 0.75)
		inline auto _last_quarter_JDE(const double k) noexcept -> double
		{
			const auto T = _T(k);
			const auto E = _E(T);
			const auto M = _M(k, T);
			const auto M_prime = _M_prime(k, T);
			const auto F = _F(k, T);
			const auto Omega = _Omega(k, T);

			return
				_JDE0(k, T) +
				_quarter_periodic_terms(E, M, M_prime, F, Omega) -
				_W(E, M, M_prime, F) +
				_additional_corrections(k, T);
		}


		// a JDE as a point in time (the Julian Day of 1970-01-01 00:00, the epoch of sys_days, is 2440587.5)
		inline auto _to_sys_seconds(const double JDE) noexcept -> std::chrono::sys_seconds
		{
			const auto s = std::llround((JDE - 2'440'587.5) * 86'400.0);
			return std::chrono::sys_seconds{ std::chrono::seconds{ s } };
		}


		// the instant of the last quarter moon nearest to the given day (in TD)
		inline auto _last_quarter_moon(const std::chrono::sys_days& d) noexcept -> std::chrono::sys_seconds
		{
			// (49.2) needs the year with decimals, so take it from the day
			const auto ymd = std::chrono::year_month_day{ d };
			const auto year_start = std::chrono::sys_days{ ymd.year() / std::chrono::January / 1 };
			const auto next_year_start = std::chrono::sys_days{ (ymd.year() + std::chrono::years{ 1 }) / std::chrono::January / 1 };
			const auto year =
				static_cast<double>(static_cast<int>(ymd.year())) +
				static_cast<double>((d - year_start).count()) / static_cast<double>((next_year_start - year_start).count());

			const auto k = _k_last_quarter(_k_approximate(year));

			return _to_sys_seconds(_last_quarter_JDE(k));
		}

	}

}
