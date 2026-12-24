#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "circular_buffer.h"

#include <vector>
#include <stdexcept>
#include <numeric>

using Buffer = circular_buffer<int, false>;


// ===================== Constructors =======================

TEST(CircularBufferFixedTest, DefaultConstructor) {
    Buffer cb;
    ASSERT_TRUE(cb.empty());
    ASSERT_EQ(cb.size(), 0);
}

TEST(CircularBufferFixedTest, CapacityConstructor) {
    Buffer cb(5);
    ASSERT_TRUE(cb.empty());
    ASSERT_EQ(cb.size(), 0);
}

TEST(CircularBufferFixedTest, FillConstructor) {
    Buffer cb(4, 7);
    ASSERT_EQ(cb.size(), 4);
    ASSERT_THAT(cb, testing::ElementsAre(7,7,7,7));
}

TEST(CircularBufferFixedTest, InitializerListConstructor) {
    Buffer cb = {1,2,3};
    ASSERT_EQ(cb.size(), 3);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3));
}

TEST(CircularBufferFixedTest, RangeConstructor) {
    std::vector<int> v = {1,2,3,4};
    Buffer cb(v.begin(), v.end());
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3,4));
}


// ===================== push_back =======================

TEST(CircularBufferFixedTest, PushBackSimple) {
    Buffer cb(5);
    cb.push_back(1);
    cb.push_back(2);
    ASSERT_THAT(cb, testing::ElementsAre(1,2));
}

TEST(CircularBufferFixedTest, PushBackOverflowOverwrite) {
    Buffer cb(3);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.push_back(4);
    ASSERT_THAT(cb, testing::ElementsAre(2,3,4));
}

TEST(CircularBufferFixedTest, PushBackWrapAround) {
    Buffer cb(3);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.pop_front();
    cb.push_back(4);
    ASSERT_THAT(cb, testing::ElementsAre(2,3,4));
}


// ===================== push_front =======================

TEST(CircularBufferFixedTest, PushFrontSimple) {
    Buffer cb(5);
    cb.push_front(1);
    cb.push_front(2);
    ASSERT_THAT(cb, testing::ElementsAre(2,1));
}

TEST(CircularBufferFixedTest, PushFrontOverflowOverwrite) {
    Buffer cb(3);
    cb.push_front(1);
    cb.push_front(2);
    cb.push_front(3);
    cb.push_front(4);
    ASSERT_THAT(cb, testing::ElementsAre(4,3,2));
}


// ===================== pop =======================

TEST(CircularBufferFixedTest, PopFront) {
    Buffer cb = {1,2,3};
    cb.pop_front();
    ASSERT_THAT(cb, testing::ElementsAre(2,3));
}

TEST(CircularBufferFixedTest, PopBack) {
    Buffer cb = {1,2,3};
    cb.pop_back();
    ASSERT_THAT(cb, testing::ElementsAre(1,2));
}

TEST(CircularBufferFixedTest, PopFrontEmptyThrows) {
    Buffer cb(3);
    ASSERT_THROW(cb.pop_front(), std::logic_error);
}

TEST(CircularBufferFixedTest, PopBackEmptyThrows) {
    Buffer cb(3);
    ASSERT_THROW(cb.pop_back(), std::logic_error);
}


// ===================== front / back =======================

TEST(CircularBufferFixedTest, FrontBack) {
    Buffer cb = {1,2,3};
    ASSERT_EQ(cb.front(), 1);
    ASSERT_EQ(cb.back(), 3);
}

TEST(CircularBufferFixedTest, FrontEmptyThrows) {
    Buffer cb(3);
    ASSERT_THROW(cb.front(), std::logic_error);
}


// ===================== erase =======================

TEST(CircularBufferFixedTest, EraseMiddle) {
    Buffer cb = {1,2,3,4,5};
    cb.erase(cb.begin()+2);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,4,5));
}

TEST(CircularBufferFixedTest, EraseRange) {
    Buffer cb = {1,2,3,4,5};
    cb.erase(cb.begin()+1, cb.begin()+4);
    ASSERT_THAT(cb, testing::ElementsAre(1,5));
}

TEST(CircularBufferFixedTest, EraseAll) {
    Buffer cb = {1,2,3};
    cb.erase(cb.begin(), cb.end());
    ASSERT_TRUE(cb.empty());
}


// ===================== insert =======================

TEST(CircularBufferFixedTest, InsertMiddle) {
    Buffer cb = {1,2,4,5};
    cb.insert(cb.begin()+2, 3);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3,4,5));
}

TEST(CircularBufferFixedTest, InsertInitializerList) {
    Buffer cb = {1,4};
    cb.insert(cb.begin()+1, {2,3});
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3,4));
}


// ===================== assign =======================

TEST(CircularBufferFixedTest, AssignSizeValue) {
    Buffer cb(5);
    cb.assign(4, 9);
    ASSERT_THAT(cb, testing::ElementsAre(9,9,9,9));
}

TEST(CircularBufferFixedTest, AssignRange) {
    std::vector<int> v = {1,2,3};
    Buffer cb(5);
    cb.assign(v.begin(), v.end());
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3));
}


// ===================== resize =======================

TEST(CircularBufferFixedTest, ResizeGrowWithinCapacity) {
    Buffer cb(5);
    cb.push_back(1);
    cb.push_back(2);
    cb.resize(4, 7);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,7,7));
}

TEST(CircularBufferFixedTest, ResizeShrink) {
    Buffer cb = {1,2,3,4};
    cb.resize(2);
    ASSERT_THAT(cb, testing::ElementsAre(1,2));
}


// ===================== copy / assignment =======================

TEST(CircularBufferFixedTest, CopyConstructor) {
    Buffer cb = {1,2,3};
    Buffer copy(cb);
    ASSERT_THAT(copy, testing::ElementsAre(1,2,3));
}

TEST(CircularBufferFixedTest, CopyAssignment) {
    Buffer cb = {1,2,3};
    Buffer other(5);
    other = cb;
    ASSERT_THAT(other, testing::ElementsAre(1,2,3));
}

TEST(CircularBufferFixedTest, SelfAssignment) {
    Buffer cb = {1,2,3};
    cb = cb;
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3));
}


// ===================== swap =======================

TEST(CircularBufferFixedTest, SwapBasic) {
    Buffer a = {1,2};
    Buffer b = {3,4,5};
    swap(a,b);
    ASSERT_THAT(a, testing::ElementsAre(3,4,5));
    ASSERT_THAT(b, testing::ElementsAre(1,2));
}


// ===================== at =======================

TEST(CircularBufferFixedTest, AtValid) {
    Buffer cb = {1,2,3};
    ASSERT_EQ(cb.at(1), 2);
}

TEST(CircularBufferFixedTest, AtThrows) {
    Buffer cb = {1,2,3};
    ASSERT_THROW(cb.at(5), std::out_of_range);
}


// ===================== iterators =======================

TEST(CircularBufferFixedTest, IteratorForward) {
    Buffer cb = {1,2,3};
    std::vector<int> v(cb.begin(), cb.end());
    ASSERT_THAT(v, testing::ElementsAre(1,2,3));
}

TEST(CircularBufferFixedTest, ReverseIterator) {
    Buffer cb = {1,2,3};
    std::vector<int> v(cb.rbegin(), cb.rend());
    ASSERT_THAT(v, testing::ElementsAre(3,2,1));
}



// ===================== Capacity Edge Cases =====================
TEST(CircularBufferFixedTest, CapacityOnePushBack) {
    Buffer cb(1);
    cb.push_back(1);
    cb.push_back(2);
    ASSERT_THAT(cb, testing::ElementsAre(2));
}

TEST(CircularBufferFixedTest, CapacityOnePushFront) {
    Buffer cb(1);
    cb.push_front(1);
    cb.push_front(2);
    ASSERT_THAT(cb, testing::ElementsAre(2));
}

TEST(CircularBufferFixedTest, CapacityOnePop) {
    Buffer cb(1);
    cb.push_back(5);
    cb.pop_back();
    ASSERT_TRUE(cb.empty());
}

// ===================== Massive Overwrites =====================
TEST(CircularBufferFixedTest, ManyPushBackOverwrites) {
    Buffer cb(5);
    for (int i = 0; i < 100; ++i)
        cb.push_back(i);

    ASSERT_EQ(cb.size(), 5);
    ASSERT_THAT(cb, testing::ElementsAre(95,96,97,98,99));
}

TEST(CircularBufferFixedTest, ManyPushFrontOverwrites) {
    Buffer cb(5);
    for (int i = 0; i < 100; ++i)
        cb.push_front(i);

    ASSERT_EQ(cb.size(), 5);
}

// ===================== Alternating Push/Pop =====================
TEST(CircularBufferFixedTest, AlternatingPushPopFront) {
    Buffer cb(5);

    for (int i = 0; i < 50; ++i) {
        cb.push_back(i);
        cb.pop_front();
    }

    ASSERT_TRUE(cb.empty());
}

TEST(CircularBufferFixedTest, AlternatingPushPopBack) {
    Buffer cb(5);

    for (int i = 0; i < 50; ++i) {
        cb.push_front(i);
        cb.pop_back();
    }

    ASSERT_TRUE(cb.empty());
}

// ===================== Heavy Wrap Cycles =====================
TEST(CircularBufferFixedTest, HeavyWrapCycle) {
    Buffer cb(7);

    for (int i = 0; i < 1000; ++i) {
        cb.push_back(i);
        if (i % 3 == 0)
            cb.pop_front();
    }

    ASSERT_LE(cb.size(), 7);
}

// ===================== Insert At All Positions =====================
TEST(CircularBufferFixedTest, InsertAtBegin) {
    Buffer cb = {2,3,4};
    cb.insert(cb.begin(), 1);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3,4));
}

TEST(CircularBufferFixedTest, InsertAtEnd) {
    Buffer cb = {1,2,3};
    cb.insert(cb.end(), 4);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3,4));
}

TEST(CircularBufferFixedTest, InsertMultipleFrontOverflow) {
    Buffer cb(3);
    cb.insert(cb.begin(), {1,2,3,4});
    ASSERT_EQ(cb.size(), 4);
}

// ===================== Erase At Boundaries =====================
TEST(CircularBufferFixedTest, EraseFirst) {
    Buffer cb = {1,2,3,4};
    cb.erase(cb.begin());
    ASSERT_THAT(cb, testing::ElementsAre(2,3,4));
}

TEST(CircularBufferFixedTest, EraseLast) {
    Buffer cb = {1,2,3,4};
    cb.erase(cb.end()-1);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3));
}

// ===================== Iterator Stability Checks =====================
TEST(CircularBufferFixedTest, IteratorDistance) {
    Buffer cb = {1,2,3,4,5};
    ASSERT_EQ(std::distance(cb.begin(), cb.end()), 5);
}

TEST(CircularBufferFixedTest, IteratorIncrement) {
    Buffer cb = {1,2,3};
    auto it = cb.begin();
    ++it;
    ASSERT_EQ(*it, 2);
}

// ===================== Resize Edge =====================
TEST(CircularBufferFixedTest, ResizeToZero) {
    Buffer cb = {1,2,3};
    cb.resize(0);
    ASSERT_TRUE(cb.empty());
}

TEST(CircularBufferFixedTest, ResizeExactCapacity) {
    Buffer cb(5);
    cb.resize(5, 7);
    ASSERT_EQ(cb.size(), 5);
}

// ===================== Assign Edge =====================
TEST(CircularBufferFixedTest, AssignMoreThanCapacity) {
    Buffer cb(3);
    cb.assign({1,2,3,4,5});
    ASSERT_EQ(cb.size(), 5);
}

// ===================== Swap Edge =====================
TEST(CircularBufferFixedTest, SwapWithEmpty) {
    Buffer a = {1,2,3};
    Buffer b(5);
    swap(a,b);
    ASSERT_TRUE(a.empty());
    ASSERT_THAT(b, testing::ElementsAre(1,2,3));
}

// ===================== Complex Operation Sequences =====================
TEST(CircularBufferFixedTest, ComplexSequence1) {
    Buffer cb(5);

    cb.push_back(1);
    cb.push_back(2);
    cb.push_front(0);
    cb.pop_back();
    cb.push_back(3);
    cb.push_back(4);
    cb.push_back(5);

    ASSERT_LE(cb.size(), 5);
}

TEST(CircularBufferFixedTest, ComplexSequence2) {
    Buffer cb(4);

    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.pop_front();
    cb.push_back(4);
    cb.push_front(9);
    cb.pop_back();

    ASSERT_LE(cb.size(), 4);
}


// ===================== Front/Back After Many Ops =====================
TEST(CircularBufferFixedTest, FrontAfterWrap) {
    Buffer cb(3);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.push_back(4);
    ASSERT_EQ(cb.front(), 2);
}

TEST(CircularBufferFixedTest, BackAfterWrap) {
    Buffer cb(3);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.push_back(4);
    ASSERT_EQ(cb.back(), 4);
}

struct CountingObject {
    static int constructions;
    static int destructions;

    int value;

    CountingObject(int v = 0) : value(v) {
        ++constructions;
    }

    CountingObject(const CountingObject& other) : value(other.value) {
        ++constructions;
    }

    ~CountingObject() {
        ++destructions;
    }

    bool operator==(const CountingObject& other) const {
        return value == other.value;
    }
};

int CountingObject::constructions = 0;
int CountingObject::destructions = 0;


TEST(CircularBufferFixedTest, NoMemoryLeakOnDestruction) {
    CountingObject::constructions = 0;
    CountingObject::destructions = 0;

    {
        circular_buffer<CountingObject, false> cb(5);
        for (int i = 0; i < 10; ++i)
            cb.push_back(CountingObject(i));
    }

    ASSERT_EQ(CountingObject::constructions,
              CountingObject::destructions);
}



TEST(CircularBufferFixedTest, NoDoubleDestroyOnOverwrite) {
    CountingObject::constructions = 0;
    CountingObject::destructions = 0;

    {
        circular_buffer<CountingObject, false> cb(3);
        for (int i = 0; i < 100; ++i)
            cb.push_back(CountingObject(i));
    }

    ASSERT_EQ(CountingObject::constructions,
              CountingObject::destructions);
}



TEST(CircularBufferFixedTest, ResizeBeyondCapacityExpands) {
    Buffer cb(3);
    cb.resize(10, 5);
    ASSERT_EQ(cb.size(), 10);
    ASSERT_GE(cb.max_size(), 10);
}



TEST(CircularBufferFixedTest, AssignBeyondCapacityExpands) {
    Buffer cb(3);
    cb.assign(8, 42);
    ASSERT_EQ(cb.size(), 8);
    ASSERT_GE(cb.max_size(), 8);
}


TEST(CircularBufferFixedTest, SelfInsertRange) {
    Buffer cb = {1,2,3};
    cb.insert(cb.end(), cb.begin(), cb.end());
    ASSERT_EQ(cb.size(), 6);
    ASSERT_THAT(cb, testing::ElementsAre(1,2,3,1,2,3));
}


TEST(CircularBufferFixedTest, InsertAfterWrap) {
    Buffer cb(4);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.push_back(4);
    cb.push_back(5);

    cb.insert(cb.begin()+1, 99);

    ASSERT_GE(cb.size(), 4);
    ASSERT_THAT(cb, testing::ElementsAre(2,99,3,4,5));
}



TEST(CircularBufferFixedTest, RandomLikeStress) {
    Buffer cb(5);

    for (int i = 0; i < 1000; ++i) {
        cb.push_back(i);
        if (i % 2 == 0 && !cb.empty())
            cb.pop_front();
        if (i % 3 == 0)
            cb.push_front(i);
    }

    ASSERT_LE(cb.size(), cb.max_size());
}




TEST(CircularBufferFixedTest, MultipleResizeCycles) {
    Buffer cb(2);

    for (int i = 0; i < 50; ++i) {
        cb.resize(i + 5, i);
        cb.resize(1);
    }

    ASSERT_LE(cb.size(), cb.max_size());
}



TEST(CircularBufferFixedTest, IteratorAfterMultipleWraps) {
    Buffer cb(5);

    for (int i = 0; i < 20; ++i)
        cb.push_back(i);

    int sum = 0;
    for (auto it = cb.begin(); it != cb.end(); ++it)
        sum += *it;

    ASSERT_EQ(sum,
        std::accumulate(cb.begin(), cb.end(), 0));
}



TEST(CircularBufferFixedTest, ClearDestroysObjects) {
    CountingObject::constructions = 0;
    CountingObject::destructions = 0;

    {
        circular_buffer<CountingObject, false> cb(5);
        cb.resize(5);
        cb.clear();
    }

    ASSERT_EQ(CountingObject::constructions,
              CountingObject::destructions);
}



TEST(CircularBufferFixedTest, DeepCopyIndependence) {
    Buffer a = {1,2,3};
    Buffer b = a;

    b.push_back(4);

    ASSERT_THAT(a, testing::ElementsAre(1,2,3));
}



TEST(CircularBufferFixedTest, AssignmentDestroysOldData) {
    CountingObject::constructions = 0;
    CountingObject::destructions = 0;

    {
        circular_buffer<CountingObject, false> a(5);
        a.resize(5);

        circular_buffer<CountingObject, false> b(3);
        b = a;
    }

    ASSERT_EQ(CountingObject::constructions,
              CountingObject::destructions);
}




TEST(CircularBufferFixedTest, ResizeShrinkThenGrow) {
    Buffer cb(3);
    cb.resize(3, 1);
    cb.resize(1);
    cb.resize(5, 2);

    ASSERT_EQ(cb.size(), 5);
}



TEST(CircularBufferFixedTest, ThousandOperations) {
    Buffer cb(10);

    for (int i = 0; i < 5000; ++i) {
        cb.push_back(i);
        if (i % 5 == 0)
            cb.pop_front();
    }

    ASSERT_LE(cb.size(), cb.max_size());
}
