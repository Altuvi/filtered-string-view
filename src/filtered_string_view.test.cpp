#include "./filtered_string_view.h"

#include <catch2/catch.hpp>

TEST_CASE("Default Constructor") {
    auto sv = fsv::filtered_string_view{};

    CHECK(sv.size() == 0);
    CHECK(sv.empty());
    CHECK(sv.data() == nullptr);
}

TEST_CASE("Implicit String Constructor") {
    auto s = std::string{"cat"};
    auto sv = fsv::filtered_string_view{s};

    CHECK(sv.size() == 3);
    CHECK(!sv.empty());
    CHECK(sv[0] == 'c');
    CHECK(sv[1] == 'a');
    CHECK(sv[2] == 't');
}

TEST_CASE("String Constructor with Predicate") {
    auto s = std::string{"cat"};
    auto pred = [](const char& c) { return c == 'a'; };
    auto sv = fsv::filtered_string_view{s, pred};

    CHECK(sv.size() == 1);
    CHECK(!sv.empty());
    CHECK(sv[0] == 'a');
}

TEST_CASE("Implicit Null-Terminated String Constructor") {
    auto sv = fsv::filtered_string_view{"cat"};

    CHECK(sv.size() == 3);
    CHECK(!sv.empty());
    CHECK(sv[0] == 'c');
    CHECK(sv[1] == 'a');
    CHECK(sv[2] == 't');
}

TEST_CASE("Null-Terminated String with Predicate Constructor") {
    auto pred = [](const char& c) { return c == 'a'; };
    auto sv = fsv::filtered_string_view{"cat", pred};

    CHECK(sv.size() == 1);
    CHECK(!sv.empty());
    CHECK(sv[0] == 'a');
}

TEST_CASE("Copy and Move Constructor") {
    SECTION("Copy Constructor");
    auto sv1 = fsv::filtered_string_view("bulldog");
    const auto copy = sv1;

    CHECK(copy.data() == sv1.data());

    SECTION("Move Constructor");
    const auto move = std::move(sv1);

    CHECK(move.data() == copy.data());
    CHECK(sv1.data() == nullptr);
}

TEST_CASE("Copy Assignment") {
    auto pred = [](const char& c) { return c == '4' || c == '2'; };
    auto fsv1 = fsv::filtered_string_view{"42 bro", pred};
    auto fsv2 = fsv::filtered_string_view{};
    fsv2 = fsv1;

    CHECK(fsv2.data() == fsv1.data());
}

TEST_CASE("Move Assignment") {
    auto pred = [](const char& c) { return c == '8' || c == '9'; };
    auto fsv1 = fsv::filtered_string_view{"'89 baby", pred};
    auto fsv2 = fsv::filtered_string_view{};

    fsv2 = std::move(fsv1);

    CHECK(fsv1.data() == nullptr);
    CHECK(fsv2.size() == 2);
    CHECK(fsv2[0] == '8');
    CHECK(fsv2[1] == '9');
}

TEST_CASE("Subscript") {
    auto pred = [](const char& c) { return c == '9' || c == '0' || c == ' '; };
    auto fsv1 = fsv::filtered_string_view{"only 90s kids understand", pred};

    CHECK(fsv1[0] == ' ');
    CHECK(fsv1[1] == '9');
    CHECK(fsv1[2] == '0');
}

TEST_CASE("String Type Conversion") {
    auto sv = fsv::filtered_string_view("vizsla");
    auto s = static_cast<std::string>(sv);

    const auto expected_string = std::string{"vizsla"};
    CHECK(s == expected_string);

    CHECK(sv.data() != s.data());
}