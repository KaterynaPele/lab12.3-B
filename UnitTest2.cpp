#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12.3 B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest2
{
	TEST_CLASS(UnitTest2)
	{
	public:

		// Тест фізичного сортування
		TEST_METHOD(TestPhysicalSort)
		{
			const char* filename = "test.dat";

			// Створюємо тестові дані без використання createFile()
			Student st[3] = {
				{"Ivanov", 2, KN, 4, 5, {10}},
				{"Petrov", 1, INF, 5, 4, {15}},
				{"Sidorov", 1, MEN, 3, 5, {12}}
			};

			ofstream f(filename, ios::binary);
			f.write((char*)st, sizeof(st));
			f.close();

			physicalSort(filename);

			ifstream fin(filename, ios::binary);
			Student s[3];
			fin.read((char*)s, sizeof(s));
			fin.close();

			// Перевірка правильності сортування (по курсу та прізвищу)
			Assert::IsTrue(strcmp(s[0].surname, "Petrov") == 0);
			Assert::IsTrue(strcmp(s[1].surname, "Sidorov") == 0);
			Assert::IsTrue(strcmp(s[2].surname, "Ivanov") == 0);
		}

		// Тест побудови індексного файлу
		TEST_METHOD(TestBuildIndexFile)
		{
			const char* datafile = "test.dat";
			const char* indexfile = "test.idx";

			// Створюємо дані
			Student st[2] = {
				{"Aaa", 1, KN, 5,5,{10}},
				{"Bbb", 2, INF, 4,4,{11}}
			};
			ofstream f(datafile, ios::binary);
			f.write((char*)st, sizeof(st));
			f.close();

			buildIndexFile(datafile, indexfile);

			ifstream idx(indexfile, ios::binary);
			IndexRec rec[2];
			idx.read((char*)rec, sizeof(rec));
			idx.close();

			Assert::IsTrue(strcmp(rec[0].key.surname, "Aaa") == 0);
			Assert::IsTrue(strcmp(rec[1].key.surname, "Bbb") == 0);
		}

		// Тест бінарного пошуку
		TEST_METHOD(TestBinarySearch)
		{
			const char* filename = "test.dat";

			Student st[2] = {
				{"Aaa", 1, KN, 5,5,{10}},
				{"Bbb", 2, INF, 4,4,{11}}
			};
			ofstream f(filename, ios::binary);
			f.write((char*)st, sizeof(st));
			f.close();

			Assert::IsTrue(binarySearch(filename, "Aaa", 1, KN));
			Assert::IsTrue(binarySearch(filename, "Bbb", 2, INF));
			Assert::IsFalse(binarySearch(filename, "Ccc", 1, KN));
		}
	};
}