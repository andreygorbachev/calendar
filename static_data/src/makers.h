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

// this header is in src and not in include, because only the .cpp files of this library need it:
// the users of the library (and its tests) should not see it (include is for the public headers)

#include <calendar_versions.h>


namespace gregorian
{

	namespace static_data
	{

		// calendar names, the namespaces and make_..._calendar_versions functions below and the file names follow the naming conventions in static_data.h

		// the functions which make the calendars in the registry (makers.cpp); the sources of the data are in the .cpp file of each country

		using _registry::calendar_versions;


		namespace UK
		{

			[[nodiscard]] auto make_London_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Cardiff_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Edinburgh_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Belfast_calendar_versions() -> calendar_versions;

		}

		namespace Switzerland
		{

			[[nodiscard]] auto make_Zurich_calendar_versions() -> calendar_versions;

		}

		namespace Poland
		{

			[[nodiscard]] auto make_Warsaw_calendar_versions() -> calendar_versions;

		}

		namespace Sweden
		{

			[[nodiscard]] auto make_Stockholm_calendar_versions() -> calendar_versions;

		}

		namespace Norway
		{

			[[nodiscard]] auto make_Oslo_calendar_versions() -> calendar_versions;

		}

		namespace France
		{

			[[nodiscard]] auto make_Paris_calendar_versions() -> calendar_versions;

		}

		namespace Netherlands
		{

			[[nodiscard]] auto make_Amsterdam_calendar_versions() -> calendar_versions;

		}

		namespace USA
		{

			[[nodiscard]] auto make_USA_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Washington_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_New_York_calendar_versions() -> calendar_versions;

		}

		namespace Canada
		{

			[[nodiscard]] auto make_Canada_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Toronto_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Montreal_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Vancouver_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Edmonton_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Winnipeg_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Moncton_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Regina_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Halifax_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Charlottetown_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_St_Johns_calendar_versions() -> calendar_versions;

		}

		namespace Japan
		{

			[[nodiscard]] auto make_Tokyo_calendar_versions() -> calendar_versions;

		}

		namespace South_Africa
		{

			[[nodiscard]] auto make_Johannesburg_calendar_versions() -> calendar_versions;

		}

		namespace Australia
		{

			[[nodiscard]] auto make_Sydney_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Melbourne_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Brisbane_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Adelaide_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Perth_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Canberra_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Darwin_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Hobart_calendar_versions() -> calendar_versions;

		}

		namespace New_Zealand
		{

			[[nodiscard]] auto make_New_Zealand_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Wellington_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_Auckland_calendar_versions() -> calendar_versions;

		}

	}

}
