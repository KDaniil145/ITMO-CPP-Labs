#include <gtest/gtest.h>

#include <string>
#include <vector>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <unordered_map>

#include "../lib/TTaskScheduler.h"

TEST(TTaskScheduler, TaskWithoutArguments) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return 42;
    });

    EXPECT_EQ(task.getResultSync<int>(), 42);
}

TEST(TTaskScheduler, TaskWithSimpleArguments) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([](int left, int right) {
        return left + right;
    }, 10, 15);

    EXPECT_EQ(task.getResultSync<int>(), 25);
}

TEST(TTaskScheduler, FutureByConstReference) {
    TTaskScheduler scheduler;

    auto vectorTask = scheduler.add([]() {
        std::vector<int> values;
        values.push_back(1);
        values.push_back(2);
        values.push_back(3);
        return values;
    });

    auto vectorFuture = vectorTask.getFutureResult<const std::vector<int>&>();

    auto sumTask = scheduler.add([](const std::vector<int>& values) {
        int sum = 0;
        for (int value : values) {
            sum += value;
        }
        return sum;
    }, vectorFuture);

    EXPECT_EQ(sumTask.getResultSync<int>(), 6);
}

TEST(TTaskScheduler, FutureByMove) {
    TTaskScheduler scheduler;

    auto stringTask = scheduler.add([]() {
        return std::string("hello");
    });

    auto stringFuture = stringTask.getFutureResult<std::string>();

    auto messageTask = scheduler.add([](std::string value) {
        value += " world";
        return value;
    }, stringFuture);

    EXPECT_EQ(messageTask.getResultSync<std::string>(), "hello world");
}

TEST(TTaskScheduler, MoveFutureCanBeUsedOnlyOnce) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("data");
    });

    auto future = task.getFutureResult<std::string>();

    std::string first = future.get();
    EXPECT_EQ(first, "data");

    EXPECT_ANY_THROW({
        std::string second = future.get();
        (void)second;
    });
}


TEST(TTaskScheduler, ConstReferenceFutureCanBeUsedManyTimes) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("stable");
    });

    auto future = task.getFutureResult<const std::string&>();

    const std::string& first = future.get();
    const std::string& second = future.get();

    EXPECT_EQ(first, "stable");
    EXPECT_EQ(second, "stable");
}

TEST(TTaskScheduler, ExecuteAllCalculatesEachTaskOnlyOnce) {
    TTaskScheduler scheduler;

    int calls = 0;

    auto task = scheduler.add([&calls]() {
        ++calls;
        return 10;
    });

    scheduler.executeAll();
    scheduler.executeAll();

    EXPECT_EQ(calls, 1);
    EXPECT_EQ(task.getResultSync<int>(), 10);
    EXPECT_EQ(calls, 1);
}

TEST(TTaskScheduler, GetResultSyncDoesNotCalculateUnnecessaryTasks) {
    TTaskScheduler scheduler;

    int neededCalls = 0;
    int unusedCalls = 0;

    auto neededTask = scheduler.add([&neededCalls]() {
        ++neededCalls;
        return 100;
    });

    auto unusedTask = scheduler.add([&unusedCalls]() {
        ++unusedCalls;
        return 200;
    });

    EXPECT_EQ(neededTask.getResultSync<int>(), 100);

    EXPECT_EQ(neededCalls, 1);
    EXPECT_EQ(unusedCalls, 0);

    (void)unusedTask;
}

TEST(TTaskScheduler, DependencyChain) {
    TTaskScheduler scheduler;

    auto first = scheduler.add([]() {
        return 5;
    });

    auto second = scheduler.add([](int value) {
        return value * 2;
    }, first.getFutureResult<int>());

    auto third = scheduler.add([](int value) {
        return value + 3;
    }, second.getFutureResult<int>());

    EXPECT_EQ(third.getResultSync<int>(), 13);
}

TEST(TTaskScheduler, ApplyWithRvalueReference) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("hello");
    });

    auto applied = task.apply([](std::string&& value) {
        value += "!";
        return value.size();
    });

    EXPECT_EQ(applied.getResultSync<std::size_t>(), 6);
}

TEST(TTaskScheduler, ApplyWithConstReference) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("abcdef");
    });

    auto applied = task.apply([](const std::string& value) {
        return value.size();
    });

    EXPECT_EQ(applied.getResultSync<std::size_t>(), 6);

    const std::string& original = task.getResultSync<const std::string&>();
    EXPECT_EQ(original, "abcdef");
}

TEST(TTaskScheduler, MultipleReferenceDependenciesToSameTask) {
    TTaskScheduler scheduler;

    auto base = scheduler.add([]() {
        std::vector<int> values;
        values.push_back(4);
        values.push_back(5);
        return values;
    });

    auto firstFuture = base.getFutureResult<const std::vector<int>&>();
    auto secondFuture = base.getFutureResult<const std::vector<int>&>();

    auto firstSize = scheduler.add([](const std::vector<int>& values) {
        return values.size();
    }, firstFuture);

    auto secondSum = scheduler.add([](const std::vector<int>& values) {
        int sum = 0;
        for (int value : values) {
            sum += value;
        }
        return sum;
    }, secondFuture);

    EXPECT_EQ(firstSize.getResultSync<std::size_t>(), 2);
    EXPECT_EQ(secondSum.getResultSync<int>(), 9);
}


TEST(TTaskScheduler, GetResultSyncByValueCanBeUsedOnlyOnce) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("data");
    });

    std::string first = task.getResultSync<std::string>();
    EXPECT_EQ(first, "data");

    EXPECT_ANY_THROW({
        std::string second = task.getResultSync<std::string>();
        (void)second;
    });
}

TEST(TTaskScheduler, GetResultSyncByConstReferenceCanBeUsedManyTimes) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("data");
    });

    const std::string& first = task.getResultSync<const std::string&>();
    const std::string& second = task.getResultSync<const std::string&>();

    EXPECT_EQ(first, "data");
    EXPECT_EQ(second, "data");
}

TEST(TTaskScheduler, ReferenceAfterMoveThrowsOrIsForbiddenByContract) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("data");
    });

    std::string value = task.getResultSync<std::string>();
    EXPECT_EQ(value, "data");

    EXPECT_ANY_THROW({
        const std::string& ref = task.getResultSync<const std::string&>();
        (void)ref;
    });
}

TEST(TTaskScheduler, ConstReferenceAfterMoveThrows) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("data");
    });

    std::string value = task.getResultSync<std::string>();
    EXPECT_EQ(value, "data");

    EXPECT_ANY_THROW({
        const std::string& ref = task.getResultSync<const std::string&>();
        (void)ref;
    });
}

TEST(TTaskScheduler, TwoMoveFuturesToSameTaskOnlyOneCanGet) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("payload");
    });

    auto firstFuture = task.getFutureResult<std::string>();
    auto secondFuture = task.getFutureResult<std::string>();

    EXPECT_EQ(firstFuture.get(), "payload");

    EXPECT_ANY_THROW({
        std::string value = secondFuture.get();
        (void)value;
    });
}

TEST(TTaskScheduler, ExecuteAllDoesNotMoveResult) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return std::string("ready");
    });

    scheduler.executeAll();

    EXPECT_EQ(task.getResultSync<std::string>(), "ready");
}

TEST(TTaskScheduler, SharedDependencyCalculatedOnce) {
    TTaskScheduler scheduler;

    int calls = 0;

    auto base = scheduler.add([&calls]() {
        ++calls;
        return 10;
    });

    auto left = scheduler.add([](const int& value) {
        return value + 1;
    }, base.getFutureResult<const int&>());

    auto right = scheduler.add([](const int& value) {
        return value + 2;
    }, base.getFutureResult<const int&>());

    EXPECT_EQ(left.getResultSync<int>(), 11);
    EXPECT_EQ(right.getResultSync<int>(), 12);
    EXPECT_EQ(calls, 1);
}

struct NoDefault {
    explicit NoDefault(int value) : value(value) {}
    int value;
};

TEST(TTaskScheduler, SupportsNonDefaultConstructibleResult) {
    TTaskScheduler scheduler;

    auto task = scheduler.add([]() {
        return NoDefault(42);
    });

    EXPECT_EQ(task.getResultSync<const NoDefault&>().value, 42);
}

struct Calculator {
    int Multiply(int value) {
        return value * 2;
    }

    int AddConst(int value) const {
        return value + 10;
    }
};

TEST(TTaskScheduler, SupportsMemberFunctionPointerWithObject) {
    TTaskScheduler scheduler;

    Calculator calculator;

    auto task = scheduler.add(&Calculator::Multiply, calculator, 7);

    EXPECT_EQ(task.getResultSync<int>(), 14);
}

TEST(TTaskScheduler, SupportsConstMemberFunctionPointerWithObject) {
    TTaskScheduler scheduler;

    Calculator calculator;

    auto task = scheduler.add(&Calculator::AddConst, calculator, 7);

    EXPECT_EQ(task.getResultSync<int>(), 17);
}

TEST(TTaskScheduler, SupportsMemberFunctionPointerWithPointer) {
    TTaskScheduler scheduler;

    Calculator calculator;

    auto task = scheduler.add(&Calculator::Multiply, &calculator, 7);

    EXPECT_EQ(task.getResultSync<int>(), 14);
}

TEST(SchedulerComplex, LazyTriggerTest) {
    TTaskScheduler scheduler;
    bool step1 = false;
    bool step2 = false;

    auto t1 = scheduler.add([&step1]() {
        step1 = true;
        return 100;
    });

    auto t2 = scheduler.add([&step2](int val) {
        step2 = true;
        return val / 2;
    }, t1.getFutureResult<int>());

    int result = t2.getResultSync<int>();

    EXPECT_EQ(result, 50);
    EXPECT_TRUE(step1);
    EXPECT_TRUE(step2);
}



TEST(TaskSchedulerIntegration, CsvGroupGpaPipeline) {
    {
        std::ofstream students_file("students.csv");
        students_file << "isu,gpa\n";
        students_file << "1,90\n";
        students_file << "2,70\n";
        students_file << "3,100\n";
        students_file << "4,80\n";
    }

    {
        std::ofstream groups_file("groups.csv");
        groups_file << "group,isu\n";
        groups_file << "M3101,1\n";
        groups_file << "M3101,2\n";
        groups_file << "M3102,3\n";
        groups_file << "M3102,4\n";
    }

    TTaskScheduler scheduler;

    auto students = scheduler.add(
        [](const std::string& file_path) {
            std::ifstream file(file_path);
            std::string line;
            std::getline(file, line);

            std::unordered_map<int, int> gpa_by_isu;

            while (std::getline(file, line)) {
                int isu = 0;
                int gpa = 0;

                std::sscanf(line.c_str(), "%d,%d", &isu, &gpa);

                gpa_by_isu[isu] = gpa;
            }

            return gpa_by_isu;
        },
        std::string("students.csv")
    );

    auto groups = scheduler.add(
        [](const std::string& file_path) {
            std::ifstream file(file_path);
            std::string line;
            std::getline(file, line);

            std::unordered_map<std::string, std::vector<int>> group_to_isus;

            while (std::getline(file, line)) {
                char group_buffer[128];
                int isu = 0;

                std::sscanf(line.c_str(), "%127[^,],%d", group_buffer, &isu);

                group_to_isus[std::string(group_buffer)].push_back(isu);
            }

            return group_to_isus;
        },
        std::string("groups.csv")
    );

    auto students_future = students.getFutureResult<const std::unordered_map<int, int>&>();

    auto groups_future =
        groups.getFutureResult<std::unordered_map<std::string, std::vector<int>>>();

    auto group_gpa = scheduler.add(
        [](
            const std::unordered_map<int, int>& gpa_by_isu,
            std::unordered_map<std::string, std::vector<int>> group_to_isus
        ) {
            std::unordered_map<std::string, int> gpa_by_group;

            for (const auto& [group, isus] : group_to_isus) {
                int sum = 0;
                int count = 0;

                for (const int isu : isus) {
                    auto iterator = gpa_by_isu.find(isu);

                    if (iterator != gpa_by_isu.end()) {
                        sum += iterator->second;
                        ++count;
                    }
                }

                if (count != 0) {
                    gpa_by_group[group] = sum / count;
                }
            }

            return gpa_by_group;
        },
        students_future,
        groups_future
    );

    auto print_task = group_gpa.apply(
        [](std::unordered_map<std::string, int>&& gpa_by_group) {
            for (const auto& [group, gpa] : gpa_by_group) {
                std::cout << group << ": " << gpa << "\n";
            }

            return 0;
        }
    );

    testing::internal::CaptureStdout();

    scheduler.executeAll();

    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("M3101: 80"), std::string::npos);
    EXPECT_NE(output.find("M3102: 90"), std::string::npos);

    EXPECT_EQ(print_task.getResultSync<int>(), 0);

    EXPECT_THROW(
        groups_future.get(),
        std::runtime_error
    );

    const std::unordered_map<int, int>& gpa_by_isu = students_future.get();

    EXPECT_EQ(gpa_by_isu.at(1), 90);
    EXPECT_EQ(gpa_by_isu.at(2), 70);
    EXPECT_EQ(gpa_by_isu.at(3), 100);
    EXPECT_EQ(gpa_by_isu.at(4), 80);

    std::remove("students.csv");
    std::remove("groups.csv");
}

TEST(TaskSchedulerVoid, ExecutesVoidTask) {
    TTaskScheduler scheduler;

    int value = 0;

    auto task = scheduler.add([&value]() {
        value = 42;
    });

    scheduler.executeAll();

    EXPECT_EQ(value, 42);
}

TEST(TTaskScheduler, CycleThrows) {
    TTaskScheduler scheduler;

    TTask task;

    task = scheduler.add([&task]() {
        return task.getResultSync<int>() + 1;
    });

    EXPECT_THROW(task.getResultSync<int>(), std::runtime_error);
}