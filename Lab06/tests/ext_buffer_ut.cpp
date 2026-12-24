#include <circular_buffer.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <vector>

using ::testing::ElementsAre;

// Объявляем тестовый сьют для расширяемого буфера
class ExtendableBufferTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// Обычные TEST (не TYPED_TEST) для конкретного типа
TEST_F(ExtendableBufferTest, simpleTest) {
    circular_buffer<int, true> cb(5);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.push_back(4);
    cb.push_back(5);
    cb.push_back(6);
    ASSERT_THAT(cb, ElementsAre(1, 2, 3, 4, 5, 6));
}

TEST_F(ExtendableBufferTest, insertInTheMiddle) {
    circular_buffer<int, true> cb(5);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.push_back(4);
    cb.push_back(5);

    cb.insert(cb.begin() + 2, {6, 7, 8});
    ASSERT_THAT(cb, ElementsAre(1, 2, 6, 7, 8, 3, 4, 5));
}

TEST_F(ExtendableBufferTest, expand) {
    circular_buffer<int, true> cb = {1, 2, 3, 4, 5};
    cb.resize(7, 6);

    ASSERT_THAT(cb, ElementsAre(1, 2, 3, 4, 5, 6, 6));
}

TEST_F(ExtendableBufferTest, shrink) {
    circular_buffer<int, true> cb = {1, 2, 3, 4, 5};
    cb.resize(3);

    ASSERT_THAT(cb, ElementsAre(1, 2, 3));
}

TEST_F(ExtendableBufferTest, insertValue) {
    circular_buffer<int, true> cb(5);
    for (int i = 0; i < 5; ++i) {
        if (i % 2 == 0) {
            cb.push_back(i);
        } else {
            cb.push_front(i);
        }
    }
    // После цикла: push_front добавляет в начало, push_back в конец
    // i=0 push_back -> [0]
    // i=1 push_front -> [1,0]
    // i=2 push_back -> [1,0,2]
    // i=3 push_front -> [3,1,0,2]
    // i=4 push_back -> [3,1,0,2,4]
    cb.insert(cb.begin() + 2, 10);

    ASSERT_THAT(cb, ElementsAre(3, 1, 10, 0, 2, 4));
}

TEST_F(ExtendableBufferTest, insertNValues) {
    circular_buffer<int, true> cb(7);
    for (int i = 0; i < 5; ++i) {
        if (i % 2 == 0) {
            cb.push_back(i);
        } else {
            cb.push_front(i);
        }
    }
    // После цикла: [3,1,0,2,4] (как выше)
    cb.insert(cb.begin() + 2, 2, 8);

    ASSERT_THAT(cb, ElementsAre(3, 1, 8, 8, 0, 2, 4));
}

TEST_F(ExtendableBufferTest, insertIterators) {
    circular_buffer<int, true> cb(8);
    std::vector<int> v = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; ++i) {
        if (i % 2 == 0) {
            cb.push_back(i);
        } else {
            cb.push_front(i);
        }
    }
    // После цикла: [3,1,0,2,4]
    cb.insert(cb.begin() + 2, v.begin() + 1, v.end() - 1);

    ASSERT_THAT(cb, ElementsAre(3, 1, 2, 3, 4, 0, 2, 4));
}

TEST_F(ExtendableBufferTest, insertInitializerList) {
    circular_buffer<int, true> cb(8);
    for (int i = 0; i < 5; ++i) {
        if (i % 2 == 0) {
            cb.push_back(i);
        } else {
            cb.push_front(i);
        }
    }
    // После цикла: [3,1,0,2,4]
    cb.insert(cb.begin() + 2, {2, 3, 4});

    ASSERT_THAT(cb, ElementsAre(3, 1, 2, 3, 4, 0, 2, 4));
}