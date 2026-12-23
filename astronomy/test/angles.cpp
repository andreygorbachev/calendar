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

#include <angles.h>

#include <gtest/gtest.h>

#include <numbers>


namespace gregorian
{

	namespace astronomy
	{

		TEST(reduce_degrees, reduce_degrees)
		{
			EXPECT_DOUBLE_EQ(45.0, _angles::reduce_degrees(45.0));
			EXPECT_DOUBLE_EQ(5.0, _angles::reduce_degrees(725.0));
			EXPECT_DOUBLE_EQ(350.0, _angles::reduce_degrees(-10.0));
			EXPECT_DOUBLE_EQ(0.0, _angles::reduce_degrees(360.0));
		}

		TEST(radians, radians)
		{
			EXPECT_DOUBLE_EQ(std::numbers::pi, _angles::radians(180.0));
			EXPECT_DOUBLE_EQ(-std::numbers::pi / 2.0, _angles::radians(-90.0));
		}

	}

}
