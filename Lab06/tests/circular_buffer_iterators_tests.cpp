#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "circular_buffer.h"

using testing::ElementsAre;

using Buffer = circular_buffer<int, true>;


TEST(CircularBufferIteratorTest, Dereference) {
    Buffer cb = {1,2,3,4};

    auto it = cb.begin();
    EXPECT_EQ(*it, 1);

    ++it;
    EXPECT_EQ(*it, 2);
}

TEST(CircularBufferIteratorTest, ArrowOperator) {
    struct X { int value; };

    circular_buffer<X, true> cb;
    cb.push_back({5});

    auto it = cb.begin();
    EXPECT_EQ(it->value, 5);
}


TEST(CircularBufferIteratorTest, PreIncrement) {
    Buffer cb = {1,2,3};

    auto it = cb.begin();
    ++it;

    EXPECT_EQ(*it, 2);
}

TEST(CircularBufferIteratorTest, PostIncrement) {
    Buffer cb = {1,2,3};

    auto it = cb.begin();
    auto old = it++;

    EXPECT_EQ(*old, 1);
    EXPECT_EQ(*it, 2);
}

TEST(CircularBufferIteratorTest, PreDecrement) {
    Buffer cb = {1,2,3};

    auto it = cb.end();
    --it;

    EXPECT_EQ(*it, 3);
}

TEST(CircularBufferIteratorTest, PostDecrement) {
    Buffer cb = {1,2,3};

    auto it = cb.end();
    auto old = it--;

    EXPECT_EQ(*it, 3);
}


TEST(CircularBufferIteratorTest, IteratorPlus) {
    Buffer cb = {1,2,3,4};

    auto it = cb.begin();
    auto it2 = it + 2;

    EXPECT_EQ(*it2, 3);
}

TEST(CircularBufferIteratorTest, IteratorMinus) {
    Buffer cb = {1,2,3,4};

    auto it = cb.begin() + 3;
    auto it2 = it - 2;

    EXPECT_EQ(*it2, 2);
}

TEST(CircularBufferIteratorTest, IteratorPlusEquals) {
    Buffer cb = {1,2,3,4};

    auto it = cb.begin();
    it += 3;

    EXPECT_EQ(*it, 4);
}

TEST(CircularBufferIteratorTest, IteratorMinusEquals) {
    Buffer cb = {1,2,3,4};

    auto it = cb.begin() + 3;
    it -= 2;

    EXPECT_EQ(*it, 2);
}

TEST(CircularBufferIteratorTest, DifferenceOperator) {
    Buffer cb = {1,2,3,4,5};

    auto a = cb.begin();
    auto b = cb.begin() + 4;

    EXPECT_EQ(b - a, 4);
    EXPECT_EQ(a - b, -4);
}



TEST(CircularBufferIteratorTest, IndexOperator) {
    Buffer cb = {10,20,30,40};

    auto it = cb.begin();

    EXPECT_EQ(it[0], 10);
    EXPECT_EQ(it[1], 20);
    EXPECT_EQ(it[2], 30);
}



TEST(CircularBufferIteratorTest, Equality) {
    Buffer cb = {1,2,3};

    auto a = cb.begin();
    auto b = cb.begin();

    EXPECT_TRUE(a == b);
}

TEST(CircularBufferIteratorTest, Inequality) {
    Buffer cb = {1,2,3};

    auto a = cb.begin();
    auto b = cb.begin() + 1;

    EXPECT_TRUE(a != b);
}

TEST(CircularBufferIteratorTest, Less) {
    Buffer cb = {1,2,3};

    auto a = cb.begin();
    auto b = cb.begin() + 2;

    EXPECT_TRUE(a < b);
}

TEST(CircularBufferIteratorTest, Greater) {
    Buffer cb = {1,2,3};

    auto a = cb.begin() + 2;
    auto b = cb.begin();

    EXPECT_TRUE(a > b);
}

TEST(CircularBufferIteratorTest, LessEqual) {
    Buffer cb = {1,2,3};

    auto a = cb.begin();
    auto b = cb.begin();

    EXPECT_TRUE(a <= b);
}

TEST(CircularBufferIteratorTest, GreaterEqual) {
    Buffer cb = {1,2,3};

    auto a = cb.begin();
    auto b = cb.begin();

    EXPECT_TRUE(a >= b);
}



TEST(CircularBufferIteratorTest, ConstIteratorBasic) {
    const Buffer cb = {1,2,3};

    auto it = cb.cbegin();

    EXPECT_EQ(*it, 1);
}

TEST(CircularBufferIteratorTest, ConstIteratorArithmetic) {
    const Buffer cb = {1,2,3,4};

    auto it = cb.cbegin();

    EXPECT_EQ(*(it + 2), 3);
}

TEST(CircularBufferIteratorTest, IteratorToConstIteratorConversion) {
    Buffer cb = {1,2,3};

    Buffer::iterator it = cb.begin();
    Buffer::const_iterator cit = it;

    EXPECT_EQ(*cit, 1);
}



TEST(CircularBufferIteratorTest, ReverseIteratorBasic) {
    Buffer cb = {1,2,3};

    auto it = cb.rbegin();

    EXPECT_EQ(*it, 3);
}

TEST(CircularBufferIteratorTest, ReverseIteratorIncrement) {
    Buffer cb = {1,2,3};

    auto it = cb.rbegin();
    ++it;

    EXPECT_EQ(*it, 2);
}

TEST(CircularBufferIteratorTest, ReverseIteratorArithmetic) {
    Buffer cb = {1,2,3,4};

    auto it = cb.rbegin();

    EXPECT_EQ(*(it + 2), 2);
}

TEST(CircularBufferIteratorTest, ReverseIteratorIndex) {
    Buffer cb = {1,2,3,4};

    auto it = cb.rbegin();

    EXPECT_EQ(it[0], 4);
    EXPECT_EQ(it[1], 3);
}



TEST(CircularBufferIteratorTest, ConstReverseIteratorBasic) {
    const Buffer cb = {1,2,3};

    auto it = cb.crbegin();

    EXPECT_EQ(*it, 3);
}

TEST(CircularBufferIteratorTest, ReverseConstComparison) {
    Buffer cb = {1,2,3};

    auto r = cb.rbegin();
    auto cr = cb.crbegin();

    EXPECT_TRUE(r == cr);
}



TEST(CircularBufferIteratorTest, IteratorWrapAroundTraversal) {
    Buffer cb(3);

    cb.push_back(1);
    cb.push_back(2);
    cb.push_back(3);

    cb.pop_front();
    cb.push_back(4);

    std::vector<int> result;

    for(auto it = cb.begin(); it != cb.end(); ++it)
        result.push_back(*it);

    EXPECT_THAT(result, ElementsAre(2,3,4));
}



TEST(CircularBufferIteratorTest, ForwardTraversal) {
    Buffer cb = {1,2,3,4,5};

    std::vector<int> v;

    for(auto it = cb.begin(); it != cb.end(); ++it)
        v.push_back(*it);

    EXPECT_THAT(v, ElementsAre(1,2,3,4,5));
}

TEST(CircularBufferIteratorTest, ReverseTraversal) {
    Buffer cb = {1,2,3,4,5};

    std::vector<int> v;

    for(auto it = cb.rbegin(); it != cb.rend(); ++it)
        v.push_back(*it);

    EXPECT_THAT(v, ElementsAre(5,4,3,2,1));
}




#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>


TEST(IteratorAlgoTest, 1_copy_to_vector) {
    Buffer cb = {1,2,3,4,5};
    std::vector<int> v;
    std::copy(cb.begin(), cb.end(), std::back_inserter(v));
    ASSERT_EQ(v, std::vector<int>({1,2,3,4,5}));
}

TEST(IteratorAlgoTest, 2_copy_backward) {
    Buffer cb = {1,2,3,4,5};
    std::vector<int> v(5);
    std::copy_backward(cb.begin(), cb.end(), v.end());
    ASSERT_EQ(v, std::vector<int>({1,2,3,4,5}));
}

TEST(IteratorAlgoTest, 3_accumulate) {
    Buffer cb = {1,2,3,4};
    int s = std::accumulate(cb.begin(), cb.end(), 0);
    ASSERT_EQ(s, 10);
}

TEST(IteratorAlgoTest, 4_find) {
    Buffer cb = {1,2,3,4};
    auto it = std::find(cb.begin(), cb.end(), 3);
    ASSERT_NE(it, cb.end());
    ASSERT_EQ(*it, 3);
}

TEST(IteratorAlgoTest, 5_find_not_found) {
    Buffer cb = {1,2,3};
    auto it = std::find(cb.begin(), cb.end(), 10);
    ASSERT_EQ(it, cb.end());
}

TEST(IteratorAlgoTest, 6_distance) {
    Buffer cb = {1,2,3,4,5};
    ASSERT_EQ(std::distance(cb.begin(), cb.end()), 5);
}

TEST(IteratorAlgoTest, 7_next) {
    Buffer cb = {1,2,3,4};
    auto it = std::next(cb.begin(),2);
    ASSERT_EQ(*it,3);
}

TEST(IteratorAlgoTest, 8_prev) {
    Buffer cb = {1,2,3,4};
    auto it = std::prev(cb.end());
    ASSERT_EQ(*it,4);
}

TEST(IteratorAlgoTest, 9_for_each) {
    Buffer cb = {1,2,3};
    int sum = 0;
    std::for_each(cb.begin(), cb.end(), [&](int x){ sum += x; });
    ASSERT_EQ(sum,6);
}

TEST(IteratorAlgoTest, 10_count) {
    Buffer cb = {1,2,2,3};
    ASSERT_EQ(std::count(cb.begin(), cb.end(),2),2);
}

TEST(IteratorAlgoTest, 11_all_of) {
    Buffer cb = {2,4,6};
    ASSERT_TRUE(std::all_of(cb.begin(), cb.end(),[](int x){return x%2==0;}));
}

TEST(IteratorAlgoTest, 12_any_of) {
    Buffer cb = {1,3,4};
    ASSERT_TRUE(std::any_of(cb.begin(), cb.end(),[](int x){return x%2==0;}));
}

TEST(IteratorAlgoTest, 13_none_of) {
    Buffer cb = {1,3,5};
    ASSERT_TRUE(std::none_of(cb.begin(), cb.end(),[](int x){return x%2==0;}));
}

TEST(IteratorAlgoTest, 14_transform) {
    Buffer cb = {1,2,3};
    std::vector<int> v(3);
    std::transform(cb.begin(), cb.end(), v.begin(),[](int x){return x*2;});
    ASSERT_EQ(v, std::vector<int>({2,4,6}));
}

TEST(IteratorAlgoTest, 15_reverse_algorithm) {
    Buffer cb = {1,2,3,4};
    std::reverse(cb.begin(), cb.end());
    ASSERT_EQ(cb[0],4);
    ASSERT_EQ(cb[3],1);
}

TEST(IteratorAlgoTest, 16_sort_algorithm) {
    Buffer cb = {4,1,3,2};
    std::sort(cb.begin(), cb.end());
    ASSERT_EQ(cb[0],1);
    ASSERT_EQ(cb[3],4);
}

TEST(IteratorAlgoTest, 17_is_sorted) {
    Buffer cb = {1,2,3};
    ASSERT_TRUE(std::is_sorted(cb.begin(), cb.end()));
}

TEST(IteratorAlgoTest, 18_min_element) {
    Buffer cb = {5,2,9};
    ASSERT_EQ(*std::min_element(cb.begin(), cb.end()),2);
}

TEST(IteratorAlgoTest, 19_max_element) {
    Buffer cb = {5,2,9};
    ASSERT_EQ(*std::max_element(cb.begin(), cb.end()),9);
}

TEST(IteratorAlgoTest, 20_rotate) {
    Buffer cb = {1,2,3,4,5};
    std::rotate(cb.begin(), cb.begin()+2, cb.end());
    ASSERT_EQ(cb[0],3);
}

TEST(IteratorAlgoTest, 21_equal) {
    Buffer cb = {1,2,3};
    std::vector<int> v = {1,2,3};
    ASSERT_TRUE(std::equal(cb.begin(), cb.end(), v.begin()));
}

TEST(IteratorAlgoTest, 22_mismatch) {
    Buffer cb = {1,2,3};
    std::vector<int> v = {1,5,3};
    auto p = std::mismatch(cb.begin(), cb.end(), v.begin());
    ASSERT_EQ(*p.first,2);
}

TEST(IteratorAlgoTest, 23_partial_sum) {
    Buffer cb = {1,2,3};
    std::vector<int> v(3);
    std::partial_sum(cb.begin(), cb.end(), v.begin());
    ASSERT_EQ(v, std::vector<int>({1,3,6}));
}

TEST(IteratorAlgoTest, 24_adjacent_find) {
    Buffer cb = {1,2,2,3};
    auto it = std::adjacent_find(cb.begin(), cb.end());
    ASSERT_EQ(*it,2);
}

TEST(IteratorAlgoTest, 25_binary_search) {
    Buffer cb = {1,2,3,4,5};
    ASSERT_TRUE(std::binary_search(cb.begin(), cb.end(),4));
}

TEST(IteratorAlgoTest, 26_lower_bound) {
    Buffer cb = {1,2,3,4,5};
    ASSERT_EQ(*std::lower_bound(cb.begin(), cb.end(),3),3);
}

TEST(IteratorAlgoTest, 27_upper_bound) {
    Buffer cb = {1,2,3,3,4};
    ASSERT_EQ(*std::upper_bound(cb.begin(), cb.end(),3),4);
}

TEST(IteratorAlgoTest, 28_equal_range) {
    Buffer cb = {1,2,3,3,4};
    auto p = std::equal_range(cb.begin(), cb.end(),3);
    ASSERT_EQ(std::distance(p.first,p.second),2);
}

TEST(IteratorAlgoTest, 29_generate) {
    Buffer cb(5, 0);
    int x = 0;
    std::generate(cb.begin(), cb.end(), [&](){return ++x;});
    ASSERT_EQ(cb[4],5);
}

TEST(IteratorAlgoTest, 30_fill) {
    Buffer cb(5, 0);
    std::fill(cb.begin(), cb.end(),7);
    ASSERT_EQ(cb[3],7);
}



TEST(IteratorAlgoTest, 31_reverse_iter_copy) {
    Buffer cb = {1,2,3};
    std::vector<int> v(cb.rbegin(), cb.rend());
    ASSERT_EQ(v, std::vector<int>({3,2,1}));
}

TEST(IteratorAlgoTest, 32_reverse_accumulate) {
    Buffer cb = {1,2,3};
    int s = std::accumulate(cb.rbegin(), cb.rend(),0);
    ASSERT_EQ(s,6);
}

TEST(IteratorAlgoTest, 33_reverse_find) {
    Buffer cb = {1,2,3};
    auto it = std::find(cb.rbegin(), cb.rend(),2);
    ASSERT_EQ(*it,2);
}

TEST(IteratorAlgoTest, 34_reverse_distance) {
    Buffer cb = {1,2,3};
    ASSERT_EQ(std::distance(cb.rbegin(), cb.rend()),3);
}

TEST(IteratorAlgoTest, 35_reverse_next) {
    Buffer cb = {1,2,3,4};
    auto it = std::next(cb.rbegin(),2);
    ASSERT_EQ(*it,2);
}

TEST(IteratorAlgoTest, 36_reverse_prev) {
    Buffer cb = {1,2,3,4};
    auto it = std::prev(cb.rend());
    ASSERT_EQ(*it,1);
}


TEST(IteratorAlgoTest, 40_iterator_plus) {
    Buffer cb = {1,2,3,4};
    auto it = cb.begin() + 2;
    ASSERT_EQ(*it,3);
}

TEST(IteratorAlgoTest, 41_iterator_minus) {
    Buffer cb = {1,2,3,4};
    auto it = cb.end() - 1;
    ASSERT_EQ(*it,4);
}

TEST(IteratorAlgoTest, 42_iterator_diff) {
    Buffer cb = {1,2,3,4};
    ASSERT_EQ(cb.end() - cb.begin(),4);
}

TEST(IteratorAlgoTest, 43_iterator_compare) {
    Buffer cb = {1,2,3};
    ASSERT_TRUE(cb.begin() < cb.end());
}

TEST(IteratorAlgoTest, 44_iterator_index) {
    Buffer cb = {1,2,3};
    auto it = cb.begin();
    ASSERT_EQ(it[2],3);
}
