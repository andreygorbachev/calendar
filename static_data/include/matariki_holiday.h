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


namespace gregorian
{

	namespace static_data
	{

		// Matariki public holiday (New Zealand) - to be added: the Friday closest to the Tangaroa lunar period of the lunar month Pipiri
		// (see the Matariki Advisory Committee, "Matariki Dates 2022 - 2052", Final Report V2, 21 May 2021)
		//
		// internal functions used by it:


		// the instant of the last quarter moon nearest to the given day (the Tangaroa lunar period starts with it)
		//
		// to be from "Astronomical Algorithms" second edition 1998 by J.Meeus, chapter 49 "Phases of the Moon"
		// (as equinoxes_solstices.h, which is from the same book)
		//
		// the result is in Dynamical Time (TD), not in Universal Time (UT), as Meeus calculates it
		// (std::chrono has no clock for TD, so sys_seconds is used to hold it - to get UT, subtract delta T, which is 1 to 3 minutes from 2001 to 2100)
		//
		// ToDo: only the last quarter is needed for Matariki, but if we ever consider moving this out of static_data and making it more generic
		// (e.g. next to equinoxes_solstices.h), we might want to add the other phases of the moon (new moon, first quarter and full moon) -
		// Meeus calculates all 4 phases in the same way, with different corrections for the quarters and for new and full moon
		inline auto _last_quarter_moon(const std::chrono::sys_days& d) noexcept -> std::chrono::sys_seconds
		{
			// ToDo: a dummy to start with, so the test fails until Meeus is implemented
			return std::chrono::sys_seconds{ d };
		}

	}

}
