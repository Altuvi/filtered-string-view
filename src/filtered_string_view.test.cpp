#include "./filtered_string_view.h"

#include <catch2/catch.hpp>

TEST_CASE("Default Constructor") {
    auto sv = fsv::filtered_string_view{};

    REQUIRE(sv.size() == 0);
    REQUIRE(sv.empty());
    REQUIRE(sv.data() == nullptr);
}

TEST_CASE("Implicit String Constructor") {
    auto s = std::string{"cat"};
    auto sv = fsv::filtered_string_view{s};

    REQUIRE(sv.size() == 3);
    REQUIRE(!sv.empty());
    REQUIRE(sv[0] == 'c');
    REQUIRE(sv[1] == 'a');
    REQUIRE(sv[2] == 't');
}

TEST_CASE("String Constructor with Predicate") {
    auto s = std::string{"cat"};
    auto pred = [](const char& c) { return c == 'a'; };
    auto sv = fsv::filtered_string_view{s, pred};

    REQUIRE(sv.size() == 1);
    REQUIRE(!sv.empty());
    REQUIRE(sv[0] == 'a');
}

TEST_CASE("Implicit Null-Terminated String Constructor") {
    auto sv = fsv::filtered_string_view{"cat"};

    REQUIRE(sv.size() == 3);
    REQUIRE(!sv.empty());
    REQUIRE(sv[0] == 'c');
    REQUIRE(sv[1] == 'a');
    REQUIRE(sv[2] == 't');
}

TEST_CASE("Null-Terminated String with Predicate Constructor") {
    auto pred = [](const char& c) { return c == 'a'; };
    auto sv = fsv::filtered_string_view{"cat", pred};

    REQUIRE(sv.size() == 1);
    REQUIRE(!sv.empty());
    REQUIRE(sv[0] == 'a');
}