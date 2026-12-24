#include <processing.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sstream>
#include <vector>
#include <string>
#include <optional>
#include <expected>
#include <filesystem>
#include <fstream>
#include <utility>


template<typename K, typename V>
bool operator==(const KV<K, V>& lhs, const KV<K, V>& rhs) {
    return lhs.key == rhs.key && lhs.value == rhs.value;
}


namespace fs = std::filesystem;


static void CreateTestDirectory() {
    fs::create_directory("test_dir");
    std::ofstream("test_dir/file1.txt") << "hello world\nsecond line";
    std::ofstream("test_dir/file2.txt") << "foo bar baz";
    std::ofstream("test_dir/file3.log") << "log message";
    fs::create_directory("test_dir/subdir");
    std::ofstream("test_dir/subdir/file4.txt") << "subdir content";
}

static void CleanupTestDirectory() {
    fs::remove_all("test_dir");
}

TEST(FlowConvertionsTest, AsDataFlowLvalue) {
    std::vector<int> data = {1,2,3};
    auto flow = AsDataFlow(data);
    auto result = flow | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,2,3));
}

TEST(FlowConvertionsTest, AsDataFlowConstLvalue) {
    const std::vector<int> data = {1,2,3};
    auto flow = AsDataFlow(data);
    auto result = flow | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,2,3));
}


TEST(FlowConvertionsTest, AsVectorEmpty) {
    std::vector<int> data;
    auto result = AsDataFlow(data) | AsVector();
    EXPECT_TRUE(result.empty());
}

TEST(WriteTest, WriteWithSeparator) {
    std::vector<int> data = {1,2,3};
    std::stringstream out;
    AsDataFlow(data) | Write(out, ',');
    EXPECT_EQ(out.str(), "1,2,3,");
}

TEST(WriteTest, WriteSingleElement) {
    std::vector<int> data = {42};
    std::stringstream out;
    AsDataFlow(data) | Write(out, ';');
    EXPECT_EQ(out.str(), "42;");
}

TEST(WriteTest, WriteEmpty) {
    std::vector<int> data;
    std::stringstream out;
    AsDataFlow(data) | Write(out, ',');
    EXPECT_TRUE(out.str().empty());
}

TEST(WriteTest, WriteWithString) {
    std::vector<std::string> data = {"a","b","c"};
    std::stringstream out;
    AsDataFlow(data) | Write(out, ' ');
    EXPECT_EQ(out.str(), "a b c ");
}

TEST(SplitTest, SplitBySpace) {
    std::vector<std::stringstream> streams(1);
    streams[0] << "a b c d";
    auto result = AsDataFlow(streams) | Split(" ") | AsVector();
    EXPECT_THAT(result, testing::ElementsAre("a","b","c","d"));
}

TEST(SplitTest, SplitByMultipleDelimiters) {
    std::vector<std::stringstream> streams(1);
    streams[0] << "a,b;c d:e";
    auto result = AsDataFlow(streams) | Split(",; :") | AsVector();
    EXPECT_THAT(result, testing::ElementsAre("a","b","c","d","e"));
}

TEST(SplitTest, SplitEmptyStream) {
    std::vector<std::stringstream> streams(1);
    streams[0] << "";
    auto result = AsDataFlow(streams) | Split(" ") | AsVector();
    EXPECT_TRUE(result.empty());
}

TEST(SplitTest, SplitMultipleStreams) {
    std::vector<std::stringstream> streams(2);
    streams[0] << "1 2 3";
    streams[1] << "4 5 6";
    auto result = AsDataFlow(streams) | Split(" ") | AsVector();
    EXPECT_THAT(result, testing::ElementsAre("1","2","3","4","5","6"));
}

TEST(TransformTest, SquareNumbers) {
    std::vector<int> data = {1,2,3,4,5};
    auto result = AsDataFlow(data)
                | Transform([](int x) { return x*x; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,4,9,16,25));
}

TEST(TransformTest, StringToInt) {
    std::vector<std::string> data = {"42","100","-5"};
    auto result = AsDataFlow(data)
                | Transform([](const std::string& s) { return std::stoi(s); })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(42,100,-5));
}

TEST(TransformTest, WithLvalueLambda) {
    std::vector<int> data = {1,2,3};
    auto sq = [](int x) { return x*x; };
    auto result = AsDataFlow(data) | Transform(sq) | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,4,9));
}

TEST(TransformTest, WithConstLambda) {
    std::vector<int> data = {1,2,3};
    const auto cube = [](int x) { return x*x*x; };
    auto result = AsDataFlow(data) | Transform(cube) | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,8,27));
}

TEST(FilterTest, EvenNumbers) {
    std::vector<int> data = {1,2,3,4,5,6};
    auto result = AsDataFlow(data)
                | Filter([](int x) { return x%2==0; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(2,4,6));
}

TEST(FilterTest, EmptyFilter) {
    std::vector<int> data = {1,2,3};
    auto result = AsDataFlow(data)
                | Filter([](int) { return false; })
                | AsVector();
    EXPECT_TRUE(result.empty());
}

TEST(FilterTest, FilterStrings) {
    std::vector<std::string> data = {"a","bb","ccc","dddd"};
    auto result = AsDataFlow(data)
                | Filter([](const std::string& s) { return s.size() > 2; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre("ccc","dddd"));
}

TEST(DropNulloptTest, DropNulloptional) {
    std::vector<std::optional<int>> data = {1, std::nullopt, 2, std::nullopt, 3};
    auto result = AsDataFlow(data)
                | DropNullopt()
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,2,3));
}

TEST(DropNulloptTest, AllNullopt) {
    std::vector<std::optional<int>> data = {std::nullopt, std::nullopt};
    auto result = AsDataFlow(data)
                | DropNullopt()
                | AsVector();
    EXPECT_TRUE(result.empty());
}

std::expected<int, std::string> ParseInt(const std::string& s) {
    try {
        return std::stoi(s);
    } catch (...) {
        return std::unexpected("Invalid number: " + s);
    }
}

TEST(SplitExpectedTest, SeparateGoodAndBad) {
    std::vector<std::string> data = {"42", "not a number", "100", "abc"};
    auto [bad_flow, good_flow] = AsDataFlow(data)
                                | Transform(ParseInt)
                                | SplitExpected();
    std::stringstream errors;
    bad_flow | Write(errors, ';');
    auto good = good_flow | AsVector();
    EXPECT_EQ(errors.str(), "Invalid number: not a number;Invalid number: abc;");
    EXPECT_THAT(good, testing::ElementsAre(42,100));
}

TEST(SplitExpectedTest, AllGood) {
    std::vector<std::string> data = {"1","2","3"};
    auto [bad_flow, good_flow] = AsDataFlow(data)
                                | Transform(ParseInt)
                                | SplitExpected();
    std::stringstream errors;
    bad_flow | Write(errors, ';');
    auto good = good_flow | AsVector();
    EXPECT_TRUE(errors.str().empty());
    EXPECT_THAT(good, testing::ElementsAre(1,2,3));
}

TEST(SplitExpectedTest, AllBad) {
    std::vector<std::string> data = {"a","b","c"};
    auto [bad_flow, good_flow] = AsDataFlow(data)
                                | Transform(ParseInt)
                                | SplitExpected();
    std::stringstream errors;
    bad_flow | Write(errors, ';');
    auto good = good_flow | AsVector();
    EXPECT_EQ(errors.str(), "Invalid number: a;Invalid number: b;Invalid number: c;");
    EXPECT_TRUE(good.empty());
}

struct Student {
    uint64_t group_id;
    std::string name;
    bool operator==(const Student&) const = default;
};

struct Group {
    uint64_t id;
    std::string name;
    bool operator==(const Group&) const = default;
};

TEST(JoinTest, JoinKValue) {
    std::vector<KV<int, std::string>> left = {{0,"a"},{1,"b"},{2,"c"},{3,"d"},{1,"e"}};
    std::vector<KV<int, std::string>> right = {{0,"f"},{1,"g"},{3,"i"}};
    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(
        JoinResult<std::string,std::string>{"a","f"},
        JoinResult<std::string,std::string>{"b","g"},
        JoinResult<std::string,std::string>{"c",std::nullopt},
        JoinResult<std::string,std::string>{"d","i"},
        JoinResult<std::string,std::string>{"e","g"}
    ));
}

TEST(JoinTest, JoinComparatorss) {
    std::vector<Student> students = {{0,"a"},{1,"b"},{2,"c"},{3,"d"},{1,"e"}};
    std::vector<Group> groups = {{0,"f"},{1,"g"},{3,"i"}};
    auto result = AsDataFlow(students)
                | Join(AsDataFlow(groups),
                       [](const Student& s){ return s.group_id; },
                       [](const Group& g){ return g.id; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(
        JoinResult<Student,Group>{Student{0,"a"}, Group{0,"f"}},
        JoinResult<Student,Group>{Student{1,"b"}, Group{1,"g"}},
        JoinResult<Student,Group>{Student{2,"c"}, std::nullopt},
        JoinResult<Student,Group>{Student{3,"d"}, Group{3,"i"}},
        JoinResult<Student,Group>{Student{1,"e"}, Group{1,"g"}}
    ));
}

static void CreateTestDirectory(const std::string& dir_name) {
    fs::create_directory(dir_name);
    std::ofstream(dir_name + "/file1.txt") << "hello world\nsecond line";
    std::ofstream(dir_name + "/file2.txt") << "foo bar baz";
    std::ofstream(dir_name + "/file3.log") << "log message";
    fs::create_directory(dir_name + "/subdir");
    std::ofstream(dir_name + "/subdir/file4.txt") << "subdir content";
}

static void CleanupTestDirectory(const std::string& dir_name) {
    fs::remove_all(dir_name);
}

TEST(DirOpenFilesTest, ReadAllFilesFromDirectory) {
    const std::string dir_name = "test_dir_read";
    CreateTestDirectory(dir_name);
    std::stringstream output;
    Dir(dir_name, false)
        | Filter([](const fs::path& p) { return p.extension() == ".txt"; })
        | OpenFiles()
        | Split("\n")
        | Write(output, ' ');
    CleanupTestDirectory(dir_name);
    std::string result = output.str();
    EXPECT_TRUE(result.find("hello world") != std::string::npos);
    EXPECT_TRUE(result.find("second line") != std::string::npos);
    EXPECT_TRUE(result.find("foo bar baz") != std::string::npos);
    EXPECT_TRUE(result.find("subdir") == std::string::npos);
}

TEST(DirOpenFilesTest, RecursiveDirectoryWalk) {
    const std::string dir_name = "test_dir_recursive";
    CreateTestDirectory(dir_name);
    std::stringstream output;
    Dir(dir_name, true)
        | Filter([](const fs::path& p) { return p.extension() == ".txt"; })
        | OpenFiles()
        | Split("\n")
        | Write(output, ' ');
    CleanupTestDirectory(dir_name);
    std::string result = output.str();
    EXPECT_TRUE(result.find("subdir content") != std::string::npos);
}

TEST(OutTest, OutToCout) {
    std::vector<int> data = {1,2,3};
    std::stringstream buffer;
    auto old_cout_buf = std::cout.rdbuf(buffer.rdbuf());
    AsDataFlow(data) | Out(std::cout);
    std::cout.rdbuf(old_cout_buf);
    EXPECT_EQ(buffer.str(), "123");
}


TEST(ChainTest, DirOpenFilesSplitTransformFilterWrite) {
    CreateTestDirectory();
    std::stringstream output;
    Dir("test_dir", true)
        | Filter([](const fs::path& p) { return p.extension() == ".txt"; })
        | OpenFiles()
        | Split(" \n")
        | Transform([](std::string token) {
            for (char& c : token) c = std::tolower(c);
            return token;
          })
        | Filter([](const std::string& token) { return token.size() > 3; })
        | Write(output, ',');
    CleanupTestDirectory();
    std::string result = output.str();
    EXPECT_FALSE(result.empty());
    EXPECT_TRUE(result.find("hello") != std::string::npos ||
                result.find("world") != std::string::npos);
}


static std::string CreateUniqueTestDir() {
    auto temp = fs::temp_directory_path();
    auto dir = temp / ("test_pipeline_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directory(dir);
    std::ofstream(dir / "file1.txt") << "hello world\nsecond line";
    std::ofstream(dir / "file2.txt") << "foo bar baz";
    std::ofstream(dir / "file3.log") << "ignored";
    return dir.string();
}

TEST(ChainTest, FullPipelineWithAggregation) {
    std::string dir_path = CreateUniqueTestDir();
    std::stringstream captured_output;
    auto old_cout = std::cout.rdbuf(captured_output.rdbuf());

    bool recursive = false;
    Dir(dir_path, recursive)
        | Filter([](std::filesystem::path& p){ return p.extension() == ".txt"; })
        | OpenFiles()
        | Split("\n ,.;")
        | Transform(
            [](std::string& token) { 
                std::transform(token.begin(), token.end(), token.begin(), [](char c){return std::tolower(c);});
                return token;
            })
        | AggregateByKey(
            0uz, 
            [](const std::string&, size_t& count) { ++count;},
            [](const std::string& token) { return token;}
        )
        | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {}", stat.first, stat.second);})
        | Out(std::cout);

    std::cout.rdbuf(old_cout);
    fs::remove_all(dir_path);

    std::string output = captured_output.str();
    std::vector<std::string> expected = {
        "hello - 1", "world - 1", "second - 1", "line - 1",
        "foo - 1", "bar - 1", "baz - 1"
    };
    for (const auto& line : expected) {
        EXPECT_TRUE(output.find(line) != std::string::npos) << "Missing: " << line;
    }
    EXPECT_EQ(output.find("ignored"), std::string::npos);
}

TEST(ChainTest, SplitTransformAsVector) {
    std::vector<std::stringstream> streams(1);
    streams[0] << "1 2 3 4 5";
    auto result = AsDataFlow(streams)
                | Split(" ")
                | Transform([](const std::string& s) { return std::stoi(s) * 2; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(2,4,6,8,10));
}

TEST(ChainTest, FilterTransformWrite) {
    std::vector<int> data = {1,2,3,4,5,6};
    std::stringstream out;
    AsDataFlow(data)
        | Filter([](int x) { return x%2==0; })
        | Transform([](int x) { return x*x; })
        | Write(out, ' ');
    EXPECT_EQ(out.str(), "4 16 36 ");
}

TEST(ReferenceTest, LvalueRange) {
    std::vector<int> data = {1,2,3};
    auto flow = AsDataFlow(data);
    auto result = flow | Transform([](int x){ return x+1; }) | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(2,3,4));
}

TEST(ReferenceTest, ConstRange) {
    const std::vector<int> data = {1,2,3};
    auto result = AsDataFlow(data) | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(1,2,3));
}



TEST(JoinTest, JoinKV_DifferentValueTypes_StringAndChar) {
    std::vector<KV<int, std::string>> left = {{1, "one"}, {2, "two"}, {3, "three"}, {1, "uno"}};
    std::vector<KV<int, char>> right = {{1, 'a'}, {3, 'c'}, {4, 'd'}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    EXPECT_THAT(result, testing::ElementsAre(
        JoinResult<std::string, char>{"one", 'a'},
        JoinResult<std::string, char>{"two", std::nullopt},
        JoinResult<std::string, char>{"three", 'c'},
        JoinResult<std::string, char>{"uno", 'a'}
    ));
}

TEST(JoinTest, JoinKV_MultipleRightMatches) {
    std::vector<KV<int, std::string>> left = {{1, "one"}, {1, "another"}};
    std::vector<KV<int, char>> right = {{1, 'a'}, {1, 'b'}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    EXPECT_THAT(result, testing::UnorderedElementsAre(
        JoinResult<std::string, char>{"one", 'a'},
        JoinResult<std::string, char>{"one", 'b'},
        JoinResult<std::string, char>{"another", 'a'},
        JoinResult<std::string, char>{"another", 'b'}
    ));
}

TEST(JoinTest, JoinKV_EmptyRight) {
    std::vector<KV<int, std::string>> left = {{1, "one"}, {2, "two"}};
    std::vector<KV<int, char>> right;

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    EXPECT_THAT(result, testing::ElementsAre(
        JoinResult<std::string, char>{"one", std::nullopt},
        JoinResult<std::string, char>{"two", std::nullopt}
    ));
}

TEST(JoinTest, JoinKV_EmptyLeft) {
    std::vector<KV<int, std::string>> left;
    std::vector<KV<int, char>> right = {{1, 'a'}, {2, 'b'}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    EXPECT_TRUE(result.empty());
}

TEST(JoinTest, SixSevenTest) {
    std::vector<KV<int, std::string>> left = {{6, "six"}, {7, "seven"}};
    std::vector<KV<int, char>> right = {{1, 'a'}, {2, 'b'}};

    auto result = AsDataFlow(left) | Join(AsDataFlow(right)) | AsVector();

    EXPECT_THAT(result, testing::ElementsAre(
        JoinResult<std::string, char>{"six", std::nullopt},
        JoinResult<std::string, char>{"seven", std::nullopt}
    ));
}



using ::testing::UnorderedElementsAre;
using ::testing::ElementsAre;

struct Item {
    std::string category;
    int value;
};


TEST(AggregateByKeyTest, CountWords) {
    std::vector<std::string> words = {"apple", "banana", "apple", "cherry", "banana", "apple"};
    auto result = AsDataFlow(words)
                | AggregateByKey(0uz,
                    [](const std::string&, size_t& count) { ++count; },
                    [](const std::string& w) { return w; })
                | AsVector();

    EXPECT_THAT(result, UnorderedElementsAre(
        std::pair<std::string, size_t>{"apple", 3},
        std::pair<std::string, size_t>{"banana", 2},
        std::pair<std::string, size_t>{"cherry", 1}
    ));
}

TEST(AggregateByKeyTest, SumValuesByCategory) {
    std::vector<Item> items = {{"fruit", 5}, {"fruit", 3}, {"veg", 2}, {"fruit", 1}, {"veg", 4}};
    auto result = AsDataFlow(items)
                | AggregateByKey(0,
                    [](const Item& item, int& sum) { sum += item.value; },
                    [](const Item& item) { return item.category; })
                | AsVector();

    EXPECT_THAT(result, UnorderedElementsAre(
        std::pair<std::string, int>{"fruit", 9},
        std::pair<std::string, int>{"veg", 6}
    ));
}

TEST(AggregateByKeyTest, CountByLength) {
    std::vector<std::string> words = {"a", "bb", "ccc", "bb", "a", "a"};
    auto result = AsDataFlow(words)
                | AggregateByKey(0uz,
                    [](const std::string&, size_t& count) { ++count; },
                    [](const std::string& w) { return w.size(); })
                | AsVector();

    EXPECT_THAT(result, UnorderedElementsAre(
        std::pair<size_t, size_t>{1, 3},
        std::pair<size_t, size_t>{2, 2},
        std::pair<size_t, size_t>{3, 1}
    ));
}

TEST(AggregateByKeyTest, EmptyRange) {
    std::vector<int> empty;
    auto result = AsDataFlow(empty)
                | AggregateByKey(0,
                    [](int, int& acc) { ++acc; },
                    [](int x) { return x; })
                | AsVector();

    EXPECT_TRUE(result.empty());
}

TEST(AggregateByKeyTest, SingleElement) {
    std::vector<int> data = {42};
    auto result = AsDataFlow(data)
                | AggregateByKey(100,
                    [](int, int& acc) { acc += 1; },
                    [](int x) { return x; })
                | AsVector();

    EXPECT_THAT(result, ElementsAre(std::pair<int, int>{42, 101}));
}


TEST(AggregateByKeyTest, AllKeysSame) {
    std::vector<std::string> data = {"same", "same", "same"};
    auto result = AsDataFlow(data)
                | AggregateByKey(std::string{},
                    [](const std::string& elem, std::string& acc) { acc += elem + " "; },
                    [](const std::string& s) { return 0; })
                | AsVector();

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].first, 0);
    EXPECT_EQ(result[0].second, "same same same ");
}

TEST(AggregateByKeyTest, WithMoveOnlyTypes) {
    std::vector<std::unique_ptr<int>> ptrs;
    ptrs.push_back(std::make_unique<int>(10));
    ptrs.push_back(std::make_unique<int>(20));
    ptrs.push_back(std::make_unique<int>(10));

    auto result = AsDataFlow(ptrs)
                | AggregateByKey(0,
                    [](const std::unique_ptr<int>& elem, int& sum) { sum += *elem; },
                    [](const std::unique_ptr<int>& elem) { return *elem % 10; })
                | AsVector();

    EXPECT_THAT(result, ElementsAre(std::pair<int, int>{0, 40}));
}

TEST(AggregateByKeyTest, ComplexAggregatorConcatenation) {
    std::vector<std::string> words = {"Hello", " ", "world", "!"};
    auto result = AsDataFlow(words)
                | AggregateByKey(std::string{},
                    [](const std::string& elem, std::string& acc) { acc += elem; },
                    [](const std::string&) { return 1; })
                | AsVector();

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].second, "Hello world!");
}

TEST(AggregateByKeyTest, PairAsKey) {
    using Key = std::pair<int, int>;
    std::vector<Key> points = {{1,2}, {3,4}, {1,2}, {5,6}};
    auto result = AsDataFlow(points)
                | AggregateByKey(0,
                    [](const Key&, int& count) { ++count; },
                    [](const Key& p) { return p; })
                | AsVector();

    EXPECT_THAT(result, UnorderedElementsAre(
        std::pair<Key, int>{Key{1,2}, 2},
        std::pair<Key, int>{Key{3,4}, 1},
        std::pair<Key, int>{Key{5,6}, 1}
    ));
}


TEST(TransformThenFilter, Ints) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    auto result = AsDataFlow(input)
                | Transform([](int x) { return x * x; })
                | Filter([](int x) { return x % 2 == 0; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(4, 16));
}

TEST(TransformThenFilter, Strings) {
    std::vector<std::string> input = {"a", "bb", "ccc", "dddd"};
    auto result = AsDataFlow(input)
                | Transform([](const std::string& s) { return s + s; })
                | Filter([](const std::string& s) { return s.size() > 2; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre("bbbb", "cccccc", "dddddddd"));
}

TEST(TransformThenWrite, Ints) {
    std::vector<int> input = {1, 2, 3};
    std::stringstream out;
    AsDataFlow(input)
        | Transform([](int x) { return x * 10; })
        | Write(out, ',');
    EXPECT_EQ(out.str(), "10,20,30,");
}

TEST(TransformThenWrite, Strings) {
    std::vector<std::string> input = {"a", "b"};
    std::stringstream out;
    AsDataFlow(input)
        | Transform([](const std::string& s) { return s + "!"; })
        | Write(out, ' ');
    EXPECT_EQ(out.str(), "a! b! ");
}

TEST(TransformThenAsVector, Ints) {
    std::vector<int> input = {1, 2, 3};
    auto result = AsDataFlow(input)
                | Transform([](int x) { return x * 2; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(2, 4, 6));
}

TEST(TransformThenAggregateByKey, CountByValue) {
    std::vector<int> input = {1, 2, 1, 3, 2, 1};
    auto result = AsDataFlow(input)
                | Transform([](int x) { return x; })
                | AggregateByKey(0uz,
                    [](int, size_t& count) { ++count; },
                    [](int x) { return x; })
                | AsVector();
    EXPECT_THAT(result, testing::UnorderedElementsAre(
        std::make_pair(1, 3),
        std::make_pair(2, 2),
        std::make_pair(3, 1)
    ));
}

std::expected<int, std::string> safe_parse(const std::string& s) {
    try { return std::stoi(s); }
    catch (...) { return std::unexpected("bad"); }
}

TEST(TransformThenSplitExpected, GoodAndBad) {
    std::vector<std::string> input = {"42", "abc", "100"};
    auto [bad, good] = AsDataFlow(input)
                      | Transform(safe_parse)
                      | SplitExpected();
    auto good_vec = good | AsVector();
    std::stringstream err;
    bad | Write(err, ';');
    EXPECT_THAT(good_vec, testing::ElementsAre(42, 100));
    EXPECT_EQ(err.str(), "bad;");
}

TEST(TransformThenOut, Ints) {
    std::vector<int> input = {5, 6};
    std::stringstream captured;
    auto old = std::cout.rdbuf(captured.rdbuf());
    AsDataFlow(input)
        | Transform([](int x) { return x + 1; })
        | Out(std::cout);
    std::cout.rdbuf(old);
    EXPECT_EQ(captured.str(), "67");
}

TEST(TransformThenDropNullopt, Optional) {
    std::vector<int> input = {1, 2, 3, 4};
    auto result = AsDataFlow(input)
                | Transform([](int x) -> std::optional<int> {
                    if (x % 2 == 0) return x * 2;
                    else return std::nullopt;
                  })
                | DropNullopt()
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(4, 8));
}

TEST(TransformThenJoin, KV) {
    std::vector<int> left_input = {1, 2, 1};
    std::vector<KV<int, std::string>> right = {{1, "a"}, {2, "b"}};
    auto result = AsDataFlow(left_input)
                | Transform([](int x) { return KV<int, int>{x, x * 10}; })
                | Join(AsDataFlow(right))
                | Transform([](const JoinResult<int, std::string>& jr) {
                    return std::to_string(jr.base) + ":" + (jr.joined ? *jr.joined : "null");
                  })
                | AsVector();
    EXPECT_THAT(result, testing::UnorderedElementsAre("10:a", "10:a", "20:b"));
}

TEST(TransformThenTransform, Chain) {
    std::vector<int> input = {1, 2, 3};
    auto result = AsDataFlow(input)
                | Transform([](int x) { return x + 1; })
                | Transform([](int y) { return y * 2; })
                | AsVector();
    EXPECT_THAT(result, testing::ElementsAre(4, 6, 8));
}

TEST(TransformThenFilterThenWrite, Chain) {
    std::vector<int> input = {1, 2, 3, 4, 5};
    std::stringstream out;
    AsDataFlow(input)
        | Transform([](int x) { return x * x; })
        | Filter([](int sq) { return sq % 2 == 0; })
        | Write(out, ',');
    EXPECT_EQ(out.str(), "4,16,");
}


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}