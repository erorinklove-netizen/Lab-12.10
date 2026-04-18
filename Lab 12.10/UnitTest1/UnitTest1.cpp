#include "pch.h"
#include "CppUnitTest.h"
#include "D:\education\Lab 12.10\Lab 12.10.cpp" // Шлях до вашого файлу з логікою дерева

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TreeUnitTests
{
	TEST_CLASS(TreeUnitTests)
	{
	public:

		// Тест додавання вузла та пошуку
		TEST_METHOD(TestInsertAndSearch)
		{
			Node* root = nullptr;
			root = insertNode(root, 10);
			root = insertNode(root, 5);
			root = insertNode(root, 15);

			Assert::IsNotNull(findNode(root, 10));
			Assert::IsNotNull(findNode(root, 5));
			Assert::IsNull(findNode(root, 99)); // Числа 99 немає в дереві

			clearMemory(root);
		}

		// Тест логіки Варіанту 7 (підрахунок вузлів на рівні)
		TEST_METHOD(TestLevelCalculation)
		{
			Node* root = nullptr;
			// Створюємо структуру:
			//      7 (рівень 0)
			//    4   11 (рівень 1)
			root = insertNode(root, 7);
			root = insertNode(root, 4);
			root = insertNode(root, 11);

			int count = 0;
			std::vector<int> values;

			// Перевіряємо рівень 1
			processLevelN(root, 1, 0, count, values);

			Assert::AreEqual(2, count); // На 1-му рівні має бути 2 вузли
			Assert::AreEqual(4, values[0]);
			Assert::AreEqual(11, values[1]);

			clearMemory(root);
		}

		// Тест видалення вузла
		TEST_METHOD(TestDeletion)
		{
			Node* root = nullptr;
			root = insertNode(root, 50);
			root = insertNode(root, 30);
			root = insertNode(root, 70);

			root = deleteNode(root, 30);

			Assert::IsNull(findNode(root, 30)); // Вузол 30 має зникнути
			Assert::IsNotNull(findNode(root, 50)); // Корінь має залишитися

			clearMemory(root);
		}
	};
}