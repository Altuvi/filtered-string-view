#include "./filtered_string_view.h"

#include <catch2/catch.hpp>
#include <iostream>
#include <set>

// Helper predicates
// is_vowel predicate
auto is_vowel = [](char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'A' || c == 'E' || c == 'I' || c == 'O'
           || c == 'U';
};

// is_digit predicate
auto is_digit = [](char c) { return std::isdigit(static_cast<unsigned char>(c)); };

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
    auto sv1 = fsv::filtered_string_view("bulldog");
    const auto* original_string = sv1.data();

    SECTION("Copy Constructor should create a view to same underlying string") {
        const auto copy = sv1;

        CHECK(copy.data() == original_string);
        CHECK(sv1.data() == original_string); // The original should be unchanged
    }

    SECTION("Move constructor should move ownership and null the source") {
        auto sv2 = sv1;
        const auto move = std::move(sv2);

        CHECK(move.data() == original_string);
        CHECK(sv2.data() == nullptr); // The moved-from object should now be null
    }
}

TEST_CASE("Copy Assignment should assign another view have same underlying string") {
    auto pred = [](const char& c) { return c == '4' || c == '2'; };
    auto fsv1 = fsv::filtered_string_view{"42 bro", pred};
    auto fsv2 = fsv::filtered_string_view{};
    fsv2 = fsv1;

    CHECK(fsv2.data() == fsv1.data());
}

TEST_CASE("Move Assignment should move ownership to premade view and null the source") {
    auto pred = [](const char& c) { return c == '8' || c == '9'; };
    auto fsv1 = fsv::filtered_string_view{"'89 baby", pred};
    auto fsv2 = fsv::filtered_string_view{};

    fsv2 = std::move(fsv1);

    CHECK(fsv1.data() == nullptr);
    CHECK(fsv2.size() == 2);
    CHECK(fsv2[0] == '8');
    CHECK(fsv2[1] == '9');
}

TEST_CASE("Subscript operator accesses filtered characters correctly") {
    auto pred = [](const char& c) { return c == '9' || c == '0' || c == ' '; };
    auto fsv1 = fsv::filtered_string_view{"only 90s kids understand", pred};

    CHECK(fsv1[0] == ' ');
    CHECK(fsv1[1] == '9');
    CHECK(fsv1[2] == '0');
}

TEST_CASE("String Type Conversion implemented correctly") {
    SECTION("Converting view without predicate") {
        auto sv = fsv::filtered_string_view("vizsla");
        auto s = static_cast<std::string>(sv);

        const auto expected_string = std::string{"vizsla"};
        CHECK(s == expected_string);

        // Ensure view and string aren't pointing to the same underlying string
        CHECK(sv.data() != s.data());
    }

    SECTION("Converting view with predicate") {
        auto sv = fsv::filtered_string_view("vizsla", is_vowel);
        auto s = static_cast<std::string>(sv);

        const auto expected_string = std::string{"ia"};
        CHECK(s == expected_string);

        // Ensure view and string aren't pointing to the same underlying string
        CHECK(sv.data() != s.data());
    }

    SECTION("Empty view") {
        auto sv = fsv::filtered_string_view("");
        auto s = static_cast<std::string>(sv);

        const auto expected_string = std::string{""};
        CHECK(s == expected_string);

        // Ensure view and string aren't pointing to the same underlying string
        CHECK(sv.data() != s.data());
    }
}

TEST_CASE("at() member function") {
    SECTION("Non-empty fsv");
    auto sv = fsv::filtered_string_view{"Malamute", is_vowel};

    CHECK(sv.size() == 4);
    CHECK(sv.at(0) == 'a');
    CHECK(sv.at(1) == 'a');
    CHECK(sv.at(2) == 'u');
    CHECK(sv.at(3) == 'e');
    CHECK_THROWS_AS(sv.at(4), std::domain_error);

    SECTION("Empty fsv");
    auto sv1 = fsv::filtered_string_view{""};

    CHECK_THROWS_AS(sv1.at(0), std::domain_error);
    CHECK_THROWS_AS(sv1.at(1), std::domain_error);
}

TEST_CASE("size() returns correctly") {
    SECTION("No predicate");
    auto sv = fsv::filtered_string_view{"Maltese"};

    CHECK(sv.size() == 7);

    SECTION("With predicate");
    auto sv1 = fsv::filtered_string_view{"Toy Poodle", [](const char& c) { return c == 'o'; }};

    CHECK(sv1.size() == 3);
}

TEST_CASE("empty() returns correctly") {
    SECTION("Non-empty fsv");
    auto sv = fsv::filtered_string_view{"Australian Shephard"};

    CHECK(sv.size() > 0);
    CHECK(sv.empty() == false);

    SECTION("Empty fsv");
    auto empty_sv = fsv::filtered_string_view{};

    CHECK(empty_sv.size() == 0);
    CHECK(empty_sv.empty() == true);

    SECTION("Fsv with predicate");
    auto pred_sv = fsv::filtered_string_view{"Border Collie", [](const char& c) { return c == 'z'; }};

    CHECK(pred_sv.empty() == true);
}

TEST_CASE("data() returns correctly") {
    auto s = "Sum 42";
    auto sv = fsv::filtered_string_view{s, [](const char& c) {
                                            (void)c;
                                            return false;
                                        }};

    CHECK(sv.data() != nullptr);

    auto result = std::string{};
    for (auto ptr = sv.data(); *ptr; ++ptr) {
        result.push_back(*ptr);
    }

    CHECK(result == s);
}

TEST_CASE("predicate() returns correctly") {
    const auto print_and_return_true = [](const char&) {
        std::cout << "hi!";
        return true;
    };
    const auto s = fsv::filtered_string_view{"doggo", print_and_return_true};

    const auto& predicate = s.predicate();

    CHECK(predicate(char{}) == true);
}