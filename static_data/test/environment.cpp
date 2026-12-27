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

#include <static_data.h>

#include <gtest/gtest.h>


namespace gregorian
{

	namespace static_data
	{

		// testing strategy for static_data (for now):
		// - the tests here test only the code (e.g. cyclical holidays, Matariki, citizens' holidays, locate_calendar), not the data:
		//   there are no tests of which days are holidays in a particular calendar (a test of the code can still use a calendar as an example)
		// - the current exception is London (UK_test.cpp), which also describes a future idea for testing the data of all the calendars
		// - the data can be tested with the published fixings of the RFRs (outside this project), as there should be one on each business day of the calendar
		//   (this cannot check dates before an RFR started, future rule-generated years, or calendars no RFR uses)
		// - checks of the data against its sources (e.g. that a generated part gives every published year) are one-off exercises,
		//   with the result recorded in a comment next to the data

		class Environment : public testing::Environment
		{
		public:
			~Environment() override
			{
			}

			// Override this to define how to set up the environment.
			void SetUp() override
			{
				static_cast<void>(locate_calendar("Europe/London", Epoch.get_from())); // any calendar, to initialise all of them
			}

			// Override this to define how to tear down the environment.
			void TearDown() override
			{
			}
		};

		const auto* const env =
			testing::AddGlobalTestEnvironment(new gregorian::static_data::Environment);

	}

}
