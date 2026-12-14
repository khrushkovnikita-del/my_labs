#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <stdexcept>
#include "List.h" 
#include <random>
#include <algorithm>


// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ 
// Создает список из std::vector
template <typename T>
List<T> createList(const std::vector<T>& elements) {
    List<T> list;
    typename List<T>::Iterator tail = list.end();
    bool isFirst = true;
    for (const auto& val : elements) {
        if (isFirst) {
            list.insert_front(val);
            tail = list.begin();
            isFirst = false;
        }
        else {
            list.insert(tail.getNode(), val);
            ++tail;
        }
    }
    return list;
}

// Преобразует список в вектор для удобного сравнения
template <typename T>
std::vector<T> listToVector(const List<T>& list) {
    std::vector<T> result;
    for (const auto& val : list) {
        result.push_back(val);
    }
    return result;
}


// 1. БАЗОВЫЕ ТЕСТЫ


TEST(ListBasicTest, DefaultConstructor) {
    List<int> lst;
    EXPECT_EQ(lst.begin(), lst.end()); // Список пуст
}

TEST(ListBasicTest, ParametrizedConstructor) {
    List<int> lst(4, 7); // 4 элемента со значением 7
    std::vector<int> expected = { 7, 7, 7, 7 };
    EXPECT_EQ(listToVector(lst), expected);
}

TEST(ListBasicTest, InsertAndEraseFront) {
    List<int> lst = createList<int>({ 10, 20, 30 });
    std::vector<int> expected_before = { 10, 20, 30 };
    EXPECT_EQ(listToVector(lst), expected_before);

    lst.erase_front();
    std::vector<int> expected_after = { 20, 30 };
    EXPECT_EQ(listToVector(lst), expected_after);
}

TEST(ListBasicTest, InsertAndEraseMiddle) {
    List<int> lst = createList<int>({ 1, 2, 3 });

    // Вставляем 99 после первого элемента 
    auto it = lst.begin();
    lst.insert(it.getNode(), 99);
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 1, 99, 2, 3 }));

    // Удаляем 99 
    lst.erase(it.getNode());
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 1, 2, 3 }));
}


// 2. ТЕСТЫ ОПЕРАТОРА [] И ИСКЛЮЧЕНИЙ


TEST(ListIndexTest, ReadAndWrite) {
    List<int> lst = createList<int>({ 10, 20, 30 });

    EXPECT_EQ(lst[0], 10);
    lst[1] = 99; // Проверка записи
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 10, 99, 30 }));
}

TEST(ListIndexTest, OutOfBoundsThrows) {
    List<int> lst = createList<int>({ 1, 2 });

    // Проверка, что бросается правильное исключение
    EXPECT_THROW(lst[5], std::out_of_range);
    EXPECT_THROW(lst[2], std::out_of_range);
}


// 3. ТЕСТЫ ПРАВИЛА ТРЕХ (Копирование и Присваивание)


TEST(ListRuleOfThreeTest, CopyConstructorDeepCopy) {
    List<int> original = createList<int>({ 1, 2, 3 });
    List<int> copy = original; // Конструктор копирования

    copy[0] = 99; // Меняем копию
    EXPECT_EQ(original[0], 1); // Оригинал не изменился
    EXPECT_EQ(copy[0], 99);
}

TEST(ListRuleOfThreeTest, AssignmentOperatorDeepCopy) {
    List<int> original = createList<int>({ 1, 2, 3 });
    List<int> assigned;
    assigned = original; // Оператор присваивания

    assigned[1] = 99;
    EXPECT_EQ(original[1], 2);
    EXPECT_EQ(assigned[1], 99);
}


// 4. ПАРАМЕТРИЗОВАННЫЙ ТЕСТ ДЛЯ ЗАДАЧИ 9 (reverse)


class ListReverseTest : public ::testing::TestWithParam<std::vector<int>> {};

TEST_P(ListReverseTest, ReverseArray) {
    std::vector<int> input = GetParam();

    List<int> lst = createList(input);
    lst.reverse();

    std::vector<int> expected(input.rbegin(), input.rend());
    EXPECT_EQ(listToVector(lst), expected);
}

INSTANTIATE_TEST_SUITE_P(
    ReverseCases,
    ListReverseTest,
    ::testing::Values(
        std::vector<int>{},     
        std::vector<int>{1},                
        std::vector<int>{1, 2},          
        std::vector<int>{1, 2, 3},         
        std::vector<int>{5, 4, 3, 2, 1},
        std::vector<int>{-1, 0, 1}           
    )
);


// 5. ТЕСТЫ НА КРАЙНИЕ СЛУЧАИ И БЕЗОПАСНОСТЬ (NULLPTR)


TEST(ListEdgeCasesTest, NullPointersSafety) {
    List<int> lst;

    // 1. Проверка insert с nullptr
    EXPECT_EQ(lst.insert(nullptr, 10), nullptr);

    // 2. Проверка erase с nullptr
    EXPECT_EQ(lst.erase(nullptr), nullptr);

    // 3. Проверка erase, когда после узла ничего нет
    lst.insert_front(5);
    auto it = lst.begin();
    EXPECT_EQ(lst.erase(it.getNode()), nullptr);

    // 4. Удаление из пустого списка
    List<int> emptyList;
    EXPECT_EQ(emptyList.erase_front(), nullptr);
}


// 6. ТЕСТЫ КОНСТАНТНОСТИ (const)


TEST(ListConstCorrectnessTest, ConstListAccess) {
    List<int> normalList = createList<int>({ 10, 20, 30 });

    // Приводим к константной ссылке
    const List<int>& constList = normalList;

    // Проверяем чтение через const версию operator[]
    EXPECT_EQ(constList[0], 10);
    EXPECT_EQ(constList[2], 30);

    // Проверяем работу const версии итераторов
    std::vector<int> result;
    for (auto it = constList.begin(); it != constList.end(); ++it) {
        result.push_back(*it);
    }
    EXPECT_EQ(result, std::vector<int>({ 10, 20, 30 }));
}


// 7. ТЕСТ ШАБЛОННОСТИ (Проверка работы не только с int)


TEST(ListTemplateTest, WorksWithStrings) {
    List<std::string> strList;
    strList.insert_front("World");
    strList.insert_front("Hello");

    EXPECT_EQ(strList[0], "Hello");
    EXPECT_EQ(strList[1], "World");

    strList.reverse(); // Проверяем инверсию строк

    EXPECT_EQ(strList[0], "World");
    EXPECT_EQ(strList[1], "Hello");
}



// 8. СТРЕСС-ТЕСТЫ 

TEST(ListStressTest, LargeReverse) {
    const int N = 1000000;
    std::vector<int> input(N);
    for (int i = 0; i < N; ++i) input[i] = i;

    List<int> lst = createList(input);
    lst.reverse();

    std::vector<int> expected(input.rbegin(), input.rend());
    EXPECT_EQ(listToVector(lst), expected);

    lst.reverse();
    EXPECT_EQ(listToVector(lst), input);
}

TEST(ListStressTest, RepeatedReverse) {
    const int N = 2000;
    std::mt19937 gen(123);

    std::vector<int> input(N);
    for (auto& x : input) x = static_cast<int>(gen());

    List<int> lst = createList(input);
    std::vector<int> expected = input;

    for (int k = 1; k <= 2000; k++) {
        lst.reverse();
        std::reverse(expected.begin(), expected.end());

        if (k % 200 == 0) {
            EXPECT_EQ(listToVector(lst), expected);
        }
    }

    EXPECT_EQ(listToVector(lst), expected);
}

TEST(ListStressTest, RandomOperationsAgainstVector) {
    std::mt19937 gen(2024);

    List<int> lst;
    std::vector<int> ref;

    const int STEPS = 200000;
    const size_t MAX_SIZE = 5000;

    auto itAt = [&](int pos) {
        auto it = lst.begin();
        for (int i = 0; i < pos; ++i) ++it;
        return it;
        };

    for (int step = 0; step < STEPS; ++step) {
        int op = static_cast<int>(gen() % 7);
        if (ref.empty()) op = 0;
        if (ref.size() > MAX_SIZE) op = 1; 

        int value = static_cast<int>(gen() % 100000);

        switch (op) {
        case 0: { 
            lst.insert_front(value);
            ref.insert(ref.begin(), value);
            break;
        }
        case 1: { 
            if (!ref.empty()) {
                lst.erase_front();
                ref.erase(ref.begin());
            }
            break;
        }
        case 2: { 
            int pos = static_cast<int>(gen() % ref.size());
            auto it = itAt(pos);
            lst.insert(it.getNode(), value);
            ref.insert(ref.begin() + pos + 1, value);
            break;
        }
        case 3: { 
            if (ref.size() >= 2) {
                int pos = static_cast<int>(gen() % (ref.size() - 1));
                auto it = itAt(pos);
                lst.erase(it.getNode());
                ref.erase(ref.begin() + pos + 1);
            }
            break;
        }
        case 4: { 
            lst.reverse();
            std::reverse(ref.begin(), ref.end());
            break;
        }
        case 5: { 
            if (!ref.empty()) {
                int idx = static_cast<int>(gen() % ref.size());
                EXPECT_EQ(lst[idx], ref[idx]);
            }
            break;
        }
        case 6: { 
            if (!ref.empty()) {
                int idx = static_cast<int>(gen() % ref.size());
                lst[idx] = value;
                ref[idx] = value;
            }
            break;
        }
        }

        if (step % 1000 == 0) {
            EXPECT_EQ(listToVector(lst), ref);
        }
    }

    EXPECT_EQ(listToVector(lst), ref);
}

TEST(ListStressTest, CopyAssignStress) {
    const int N = 1000;
    std::mt19937 gen(7);

    std::vector<int> input(N);
    for (auto& x : input) x = static_cast<int>(gen());

    List<int> a = createList(input);
    std::vector<int> reversed(input.rbegin(), input.rend());

    for (int k = 0; k < 500; ++k) {
        List<int> b = a;
        b.reverse();
        a = b;

        if (k % 2 == 0) {
            EXPECT_EQ(listToVector(a), reversed);
        }
        else {
            EXPECT_EQ(listToVector(a), input);
        }
    }
}

TEST(ListStressTest, ManyListsLifecycle) {
    for (int k = 0; k < 500; ++k) {
        List<int> lst(2000, k);
        lst.reverse();
        EXPECT_EQ(lst[0], k);
    }

    SUCCEED();
}

TEST(ListStressTest, EmptyListCopyAndAssign) {
    List<int> empty;
    List<int> nonEmpty = createList<int>({ 1, 2, 3 });

    List<int> copyEmpty = empty;
    EXPECT_EQ(copyEmpty.begin(), copyEmpty.end());

    nonEmpty = empty;
    EXPECT_EQ(nonEmpty.begin(), nonEmpty.end());

    List<int> anotherEmpty;
    anotherEmpty = createList<int>({ 10, 20 });
    EXPECT_EQ(listToVector(anotherEmpty), std::vector<int>({ 10, 20 }));
}

TEST(ListStressTest, SelfAssignment) {
    List<int> lst = createList<int>({ 1, 2, 3, 4, 5 });
    lst = lst;
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 1, 2, 3, 4, 5 }));
}

TEST(ListStressTest, ParametrizedConstructorStress) {
    const int N = 50000;
    List<int> lst(N, 42);

    size_t count = 0;
    for (auto it = lst.begin(); it != lst.end(); ++it) {
        EXPECT_EQ(*it, 42);
        ++count;
    }
    EXPECT_EQ(count, static_cast<size_t>(N));
}

TEST(ListStressTest, EraseAllToEmpty) {
    const int N = 50000;
    List<int> lst(N, 1);

    for (int i = 0; i < N; ++i) {
        lst.erase_front();
    }

    EXPECT_EQ(lst.begin(), lst.end());
    EXPECT_EQ(lst.erase_front(), nullptr);
    EXPECT_THROW(lst[0], std::out_of_range);
}