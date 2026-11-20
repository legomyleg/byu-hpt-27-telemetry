#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "hpt/data/MessageTime.hpp"
#include <vector>

std::vector<int> findNonIncreasingSamples(
    const std::vector<hpt::data::MessageTime>& samples
);

TEST_CASE("empty input returns no bad indices"){
    std::vector<hpt::data::MessageTime> samples;
    auto result = findNonIncreasingSamples(samples);
    CHECK(result.empty());
}

TEST_CASE("one input is handled correctly"){
    std::vector<hpt::data::MessageTime> samples = {
        {0, 100}
    };
    auto result = findNonIncreasingSamples(samples);
    CHECK(result.empty());
}

TEST_CASE("increasing timestamps success"){
    std::vector<hpt::data::MessageTime> samples = {
        {0, 100},
        {0, 200},
        {0, 300},
        {0, 400}
    };
    auto result = findNonIncreasingSamples(samples);
    CHECK(result.empty());
}

TEST_CASE("one late sample testing"){
    std::vector<hpt::data::MessageTime> samples = {
        {0, 100},
        {0, 200},
        {0, 150},
        {0, 400}
    };
    auto result = findNonIncreasingSamples(samples);
    CHECK(result == std::vector<int>{2});
}

TEST_CASE("consecutive late samples"){
    std::vector<hpt::data::MessageTime> samples = {
        {0, 100},
        {0, 150},
        {0, 130},
        {0, 120}
    };
    auto result = findNonIncreasingSamples(samples);
    CHECK(result == std::vector<int>{2,3});
}


TEST_CASE("decreasing timestamps test"){
    std::vector<hpt::data::MessageTime> samples = {
        {0, 100},
        {0, 90},
        {0, 80},
        {0, 70}
    };
    auto result = findNonIncreasingSamples(samples);
    CHECK(result == std::vector<int>{1,2,3});
}


TEST_CASE("repeated maximum test"){
    std::vector<hpt::data::MessageTime> samples = {
        {0, 100},
        {0, 300},
        {0, 200},
        {0, 300},
        {0, 400}
    };
    auto result = findNonIncreasingSamples(samples);
    CHECK(result == std::vector<int>{2,3});
}
