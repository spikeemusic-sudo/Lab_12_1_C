#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>
#include <cmath>
#include "../Lab_12_1_C/FileProcessor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab121C
{
	TEST_CLASS(UnitTestLab121C)
	{
	public:
		// Тест 1: змішаний набір дійсних чисел (додатні, нуль та від'ємні)
		TEST_METHOD(TestMixedRealNumbers)
		{
			const char* srcFile = "test_mixed_in.dat";
			const char* dstFile = "test_mixed_out.dat";

			FILE* f = fopen(srcFile, "wb");
			double input[] = { 4.0, -4.5, 0.0, -0.01, 9.25, -100.25 };
			fwrite(input, sizeof(double), 6, f);
			fclose(f);

			int count = ProcessBIN(srcFile, dstFile);
			Assert::AreEqual(3, count);

			FILE* g = fopen(dstFile, "rb");
			double output[3] = { 0 };
			size_t readCount = fread(output, sizeof(double), 3, g);
			fclose(g);

			Assert::AreEqual((size_t)3, readCount);
			Assert::AreEqual(-4.5, output[0], -9);
			Assert::AreEqual(-0.01, output[1], -9);
			Assert::AreEqual(-100.25, output[2], -9);

			remove(srcFile);
			remove(dstFile);
		}
