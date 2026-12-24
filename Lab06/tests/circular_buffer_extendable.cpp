#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "circular_buffer.h"
#include <vector>


using testing::ElementsAre;

using Buffer = circular_buffer<int, true>;



TEST(CircularBufferExtendableTest, DefaultConstructor) {
    Buffer cb;
    EXPECT_TRUE(cb.empty());
    EXPECT_EQ(cb.size(), 0);
}

TEST(CircularBufferExtendableTest, CapacityConstructor) {
    Buffer cb(5);
    EXPECT_EQ(cb.size(), 0);
    EXPECT_GE(cb.max_size(), 5);
}

TEST(CircularBufferExtendableTest, FillConstructorOverflowExpands) {
    Buffer cb(2, 7);
    EXPECT_EQ(cb.size(), 2);
    EXPECT_THAT(cb, ElementsAre(7,7));
}

TEST(CircularBufferExtendableTest, InitializerListExpands) {
    Buffer cb = {1,2,3,4,5,6};
    EXPECT_EQ(cb.size(), 6);
    EXPECT_THAT(cb, ElementsAre(1,2,3,4,5,6));
}

TEST(CircularBufferExtendableTest, RangeConstructorExpands) {
    std::vector<int> v = {1,2,3,4,5,6,7,8};
    Buffer cb(v.begin(), v.end());
    EXPECT_EQ(cb.size(), 8);
    EXPECT_THAT(cb, ElementsAre(1,2,3,4,5,6,7,8));
}



TEST(CircularBufferExtendableTest, PushBackTriggersExpansion) {
    Buffer cb(2);
    cb.push_back(1);
    cb.push_back(2);
    auto old_cap = cb.max_size();
    cb.push_back(3);

    EXPECT_EQ(cb.size(), 3);
    EXPECT_GT(cb.max_size(), old_cap);
    EXPECT_THAT(cb, ElementsAre(1,2,3));
}

TEST(CircularBufferExtendableTest, MultipleExpansionsPreserveOrder) {
    Buffer cb(1);
    for (int i = 0; i < 20; ++i)
        cb.push_back(i);

    EXPECT_EQ(cb.size(), 20);
    for (int i = 0; i < 20; ++i)
        EXPECT_EQ(cb[i], i);
}

TEST(CircularBufferExtendableTest, PushBackAfterWrapThenExpand) {
    Buffer cb(3);
    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);
    cb.pop_front();
    cb.push_back(4);
    cb.push_back(5);
    EXPECT_THAT(cb, ElementsAre(2,3,4,5));
}

TEST(CircularBufferExtendableTest, PushBackLargeSequence) {
    Buffer cb(2);
    for (int i = 0; i < 100; ++i)
        cb.push_back(i);

    EXPECT_EQ(cb.size(), 100);
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 99);
}



TEST(CircularBufferExtendableTest, PushFrontTriggersExpansion) {
    Buffer cb(2);
    cb.push_front(1);
    cb.push_front(2);
    auto old_cap = cb.max_size();
    cb.push_front(3);

    EXPECT_GT(cb.max_size(), old_cap);
    EXPECT_THAT(cb, ElementsAre(3,2,1));
}

TEST(CircularBufferExtendableTest, PushFrontMultipleExpansion) {
    Buffer cb(1);
    for (int i = 0; i < 10; ++i)
        cb.push_front(i);

    EXPECT_EQ(cb.size(), 10);
    for (int i = 0; i < 10; ++i)
        EXPECT_EQ(cb[i], 9 - i);
}



TEST(CircularBufferExtendableTest, InsertSingleMiddle) {
    Buffer cb = {1,2,4,5};
    cb.insert(cb.begin() + 2, 3);

    EXPECT_EQ(cb.size(), 5);
    EXPECT_THAT(cb, ElementsAre(1,2,3,4,5));
}

TEST(CircularBufferExtendableTest, InsertSingleBeginning) {
    Buffer cb = {2,3,4};
    cb.insert(cb.begin(), 1);

    EXPECT_THAT(cb, ElementsAre(1,2,3,4));
}

TEST(CircularBufferExtendableTest, InsertSingleEnd) {
    Buffer cb = {1,2,3};
    cb.insert(cb.end(), 4);

    EXPECT_THAT(cb, ElementsAre(1,2,3,4));
}

TEST(CircularBufferExtendableTest, InsertCount) {
    Buffer cb = {1,4};
    cb.insert(cb.begin()+1, 3, 2);

    EXPECT_EQ(cb.size(), 5);
    EXPECT_THAT(cb, ElementsAre(1,2,2,2,4));
}

TEST(CircularBufferExtendableTest, InsertRange) {
    Buffer cb = {1,5};
    std::vector<int> v = {2,3,4};

    cb.insert(cb.begin()+1, v.begin(), v.end());

    EXPECT_THAT(cb, ElementsAre(1,2,3,4,5));
}

TEST(CircularBufferExtendableTest, InsertRangeTriggersExpansion) {
    Buffer cb(2);
    cb.push_back(1);

    std::vector<int> v = {2,3,4,5,6};
    cb.insert(cb.end(), v.begin(), v.end());

    EXPECT_EQ(cb.size(), 6);
    EXPECT_THAT(cb, ElementsAre(1,2,3,4,5,6));
}



TEST(CircularBufferExtendableTest, EraseSingleMiddle) {
    Buffer cb = {1,2,3,4,5};
    cb.erase(cb.begin()+2);

    EXPECT_THAT(cb, ElementsAre(1,2,4,5));
}

TEST(CircularBufferExtendableTest, EraseFirst) {
    Buffer cb = {1,2,3};
    cb.erase(cb.begin());

    EXPECT_THAT(cb, ElementsAre(2,3));
}

TEST(CircularBufferExtendableTest, EraseLast) {
    Buffer cb = {1,2,3};
    cb.erase(cb.end()-1);

    EXPECT_THAT(cb, ElementsAre(1,2));
}

TEST(CircularBufferExtendableTest, EraseRangeMiddle) {
    Buffer cb = {1,2,3,4,5,6};
    cb.erase(cb.begin()+2, cb.begin()+5);

    EXPECT_THAT(cb, ElementsAre(1,2,6));
}

TEST(CircularBufferExtendableTest, EraseAll) {
    Buffer cb = {1,2,3};
    cb.erase(cb.begin(), cb.end());

    EXPECT_TRUE(cb.empty());
}



TEST(CircularBufferExtendableTest, AssignCountExpand) {
    Buffer cb(2);
    cb.assign(10, 7);

    EXPECT_EQ(cb.size(), 10);
    EXPECT_THAT(cb, ElementsAre(7,7,7,7,7,7,7,7,7,7));
}

TEST(CircularBufferExtendableTest, AssignRangeExpand) {
    Buffer cb(2);
    std::vector<int> v(15, 3);

    cb.assign(v.begin(), v.end());

    EXPECT_EQ(cb.size(), 15);
    EXPECT_THAT(cb, ElementsAre(3,3,3,3,3,3,3,3,3,3,3,3,3,3,3));
}

TEST(CircularBufferExtendableTest, AssignInitializerList) {
    Buffer cb = {1,2,3};
    cb.assign({4,5,6,7});

    EXPECT_THAT(cb, ElementsAre(4,5,6,7));
}



TEST(CircularBufferExtendableTest, MixedOperationsStress1) {
    Buffer cb;
    for (int i = 0; i < 50; ++i)
        cb.push_back(i);

    cb.erase(cb.begin()+10, cb.begin()+20);
    cb.insert(cb.begin()+5, 100);
    cb.push_front(-1);

    EXPECT_EQ(cb.front(), -1);
    EXPECT_EQ(cb[6], 100);
}

TEST(CircularBufferExtendableTest, MixedOperationsStress2) {
    Buffer cb = {1,2,3,4,5};

    cb.pop_front();
    cb.pop_back();
    cb.insert(cb.begin()+1, {7,8,9});
    cb.erase(cb.begin());

    EXPECT_THAT(cb, ElementsAre(7,8,9,3,4));
}



TEST(CircularBufferExtendableTest, LargeInsertEraseStress) {
    Buffer cb;
    for (int i = 0; i < 200; ++i)
        cb.push_back(i);

    cb.erase(cb.begin()+50, cb.begin()+150);
    EXPECT_EQ(cb.size(), 100);
}

TEST(CircularBufferExtendableTest, LargeAssignThenInsert) {
    Buffer cb;
    cb.assign(100, 1);
    cb.insert(cb.begin()+50, 25, 2);

    EXPECT_EQ(cb.size(), 125);
}

TEST(CircularBufferExtendableTest, ClearAfterGrowth) {
    Buffer cb;
    for (int i = 0; i < 100; ++i)
        cb.push_back(i);

    cb.clear();
    EXPECT_TRUE(cb.empty());
}

TEST(CircularBufferExtendableTest, GrowthPreservesFrontBack) {
    Buffer cb(1);
    cb.push_back(10);
    cb.push_back(20);

    EXPECT_EQ(cb.front(), 10);
    EXPECT_EQ(cb.back(), 20);
}

TEST(CircularBufferExtendableTest, StabilityAfterManyResizes) {
    Buffer cb;
    for (int i = 0; i < 300; ++i)
        cb.push_back(i);

    for (int i = 0; i < 150; ++i)
        cb.pop_front();

    EXPECT_EQ(cb.front(), 150);
}



TEST(CircularBufferExtendableTest, VeryVeryBigTest) {
    Buffer cb;
    for (int i = 1; i < 10; ++i) {
        cb.push_back(i);
        if (i % 3 == 0) {
            cb.push_front(-i);
        }
    }

    EXPECT_THAT(cb, ElementsAre(-9,-6,-3,1,2,3,4,5,6,7,8,9));
    EXPECT_EQ(cb.size(), 12);


    auto it1 = cb.insert(cb.begin() + 3, {10,20,30,40,50,60,70,80,90});
    
    EXPECT_THAT(cb, ElementsAre(-9,-6,-3,10,20,30,40,50,60,70,80,90,1,2,3,4,5,6,7,8,9));
    EXPECT_EQ(cb.size(), 21);
    EXPECT_EQ(it1, cb.begin() + 3);


    auto it2 = cb.erase(cb.begin() + 10, cb.begin() + 17);
    EXPECT_THAT(cb, ElementsAre(-9,-6,-3,10,20,30,40,50,60,70,6,7,8,9));
    EXPECT_EQ(cb.size(), 14);
    EXPECT_EQ(it2, cb.begin() + 10);


    auto it3 = cb.insert(cb.end(), 5, 0);
    EXPECT_THAT(cb, ElementsAre(-9,-6,-3,10,20,30,40,50,60,70,6,7,8,9,0,0,0,0,0));
    EXPECT_EQ(cb.size(), 19);
    EXPECT_EQ(it3, cb.end() - 5);


    auto it4 = cb.insert(cb.end() - 5, 100);
    EXPECT_THAT(cb, ElementsAre(-9,-6,-3,10,20,30,40,50,60,70,6,7,8,9,100,0,0,0,0,0));
    EXPECT_EQ(cb.size(), 20);
    EXPECT_EQ(it4, cb.end() - 6);

    auto it5 = cb.erase(cb.begin() + 4);
    EXPECT_THAT(cb, ElementsAre(-9,-6,-3,10,30,40,50,60,70,6,7,8,9,100,0,0,0,0,0));
    EXPECT_EQ(cb.size(), 19);
    EXPECT_EQ(it5, cb.begin() + 4);

    auto it6 = cb.erase(cb.begin(), cb.end() - 1);
    EXPECT_THAT(cb, ElementsAre(0));
    EXPECT_EQ(cb.size(), 1);
    EXPECT_EQ(it6, cb.begin());
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 0);
    


    cb.push_back(1);
    EXPECT_THAT(cb, ElementsAre(0, 1));
    EXPECT_EQ(cb.size(), 2);
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 1);

    cb.push_back(2);
    EXPECT_THAT(cb, ElementsAre(0,1,2));
    EXPECT_EQ(cb.size(), 3);
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 2);

    cb.push_front(-1);
    EXPECT_THAT(cb, ElementsAre(-1,0,1,2));
    EXPECT_EQ(cb.size(), 4);
    EXPECT_EQ(cb.front(), -1);
    EXPECT_EQ(cb.back(), 2);

    cb.push_front(-2);
    EXPECT_THAT(cb, ElementsAre(-2,-1,0,1,2));
    EXPECT_EQ(cb.size(), 5);
    EXPECT_EQ(cb.front(), -2);
    EXPECT_EQ(cb.back(), 2);

    cb.push_back(3);
    EXPECT_THAT(cb, ElementsAre(-2,-1,0,1,2,3));
    EXPECT_EQ(cb.size(), 6);
    EXPECT_EQ(cb.front(), -2);
    EXPECT_EQ(cb.back(), 3);

    cb.push_front(-3);
    EXPECT_THAT(cb, ElementsAre(-3,-2,-1,0,1,2,3));
    EXPECT_EQ(cb.size(), 7);
    EXPECT_EQ(cb.front(), -3);
    EXPECT_EQ(cb.back(), 3);

    cb.push_back(4);
    EXPECT_THAT(cb, ElementsAre(-3,-2,-1,0,1,2,3,4));
    EXPECT_EQ(cb.size(), 8);
    EXPECT_EQ(cb.front(), -3);
    EXPECT_EQ(cb.back(), 4);

    cb.push_front(-4);
    EXPECT_THAT(cb, ElementsAre(-4,-3,-2,-1,0,1,2,3,4));
    EXPECT_EQ(cb.size(), 9);
    EXPECT_EQ(cb.front(), -4);
    EXPECT_EQ(cb.back(), 4);

    auto it7 = cb.erase(cb.begin(), cb.end());
    EXPECT_THAT(cb, ElementsAre());
    EXPECT_EQ(cb.size(), 0);
    EXPECT_TRUE(cb.empty());

    cb = {1,2,3,4,5,6,7,8,9,10};
    EXPECT_THAT(cb, ElementsAre(1,2,3,4,5,6,7,8,9,10));
    EXPECT_EQ(cb.size(), 10);
    EXPECT_EQ(cb.front(), 1);
    EXPECT_EQ(cb.back(), 10);

    cb.assign({2,3,4,5,6});
    EXPECT_THAT(cb, ElementsAre(2,3,4,5,6));
    EXPECT_EQ(cb.size(), 5);
    EXPECT_EQ(cb.front(), 2);
    EXPECT_EQ(cb.back(), 6);


    int value1 = 0;
    int value2 = 52;
    cb.push_back(value2);
    cb.push_front(value1);
    EXPECT_THAT(cb, ElementsAre(0,2,3,4,5,6,52));
    EXPECT_EQ(cb.size(), 7);
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 52);


    cb.clear();
    EXPECT_THAT(cb, ElementsAre());
    EXPECT_EQ(cb.size(), 0);
    EXPECT_TRUE(cb.empty());

    std::vector<int> v = {10,20,30,40,50,60,70,80,90,100,110,120,130,140,150,160,170,180,190,200,210,220,230,240,250,260,270,280,290,300,310,320,330};
    cb.insert(cb.begin(), v.begin(), v.end());
    EXPECT_THAT(cb, ElementsAre(10,20,30,40,50,60,70,80,90,100,110,120,130,140,150,160,170,180,190,200,210,220,230,240,250,260,270,280,290,300,310,320,330));
    EXPECT_EQ(cb.size(), 33);
    EXPECT_EQ(cb.front(), 10);
    EXPECT_EQ(cb.back(), 330);


    cb.assign(v.begin() + 3, v.end() - 3);
    EXPECT_THAT(cb, ElementsAre(40,50,60,70,80,90,100,110,120,130,140,150,160,170,180,190,200,210,220,230,240,250,260,270,280,290,300));
    EXPECT_EQ(cb.size(), 27);
    EXPECT_EQ(cb.front(), 40);
    EXPECT_EQ(cb.back(), 300);


    cb.assign(10, 0);
    EXPECT_THAT(cb, ElementsAre(0,0,0,0,0,0,0,0,0,0));
    EXPECT_EQ(cb.size(), 10);
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 0);
    
    
    cb.erase(cb.begin() + 2, cb.begin() + 7);
    EXPECT_THAT(cb, ElementsAre(0,0,0,0,0));
    EXPECT_EQ(cb.size(), 5);
    EXPECT_EQ(cb.front(), 0);
    EXPECT_EQ(cb.back(), 0);


    cb.erase(cb.begin(), cb.end());
    EXPECT_THAT(cb, ElementsAre());
    EXPECT_EQ(cb.size(), 0);
    EXPECT_TRUE(cb.empty());


    cb.insert(cb.begin(), 1000, -20);
}