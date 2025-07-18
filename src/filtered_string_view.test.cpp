#include "./filtered_string_view.h"

#include <catch2/catch.hpp>
#include <iostream>
#include <set>

// Helper predicates
// is_vowel predicate
auto is_vowel = [](const char& c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'A' || c == 'E' || c == 'I' || c == 'O'
           || c == 'U';
};

// is_digit predicate
auto is_digit = [](const char& c) { return std::isdigit(static_cast<unsigned char>(c)); };

// is_alpha predicate (contains letters only)
auto is_alpha = [](const char& c) { return std::isalpha(static_cast<unsigned char>(c)); };

// Helper function: Convert vector of views to vector of strings
auto views_to_strings = [](const std::vector<fsv::filtered_string_view>& views) {
    auto strings = std::vector<std::string>{};
    for (const auto& v : views) {
        strings.push_back(static_cast<std::string>(v));
    }
    return strings;
};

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
    SECTION("Accessing elements with a predicate") {
        auto sv = fsv::filtered_string_view{"Malamute", is_vowel};
        // Expected filtered string is "aaue"
        REQUIRE(sv.size() == 4);

        CHECK(sv.at(0) == 'a');
        CHECK(sv.at(1) == 'a');
        CHECK(sv.at(2) == 'u');
        CHECK(sv.at(3) == 'e');
    }

    SECTION("at() throws std::domain_error for out-of-bounds access") {
        auto sv = fsv::filtered_string_view{"Malamute", is_vowel};
        // size() is 4, so valid indices are 0, 1, 2, 3.
        CHECK_THROWS_AS(sv.at(4), std::domain_error);
    }

    SECTION("at() throws on an empty view") {
        auto sv_empty = fsv::filtered_string_view{""};
        CHECK_THROWS_AS(sv_empty.at(0), std::domain_error);
    }

    SECTION("at() throws on a view that is empty due to filtering") {
        // View has underlying data but a filtered size of 0.
        auto sv_filtered_empty = fsv::filtered_string_view{"Rhythm", is_vowel};
        REQUIRE(sv_filtered_empty.empty());
        CHECK_THROWS_AS(sv_filtered_empty.at(0), std::domain_error);
    }
}

TEST_CASE("size() member function") {
    SECTION("Return filtered view size correctly with default (true) predicate") {
        auto sv_no_pred = fsv::filtered_string_view{"Maltese"};
        CHECK(sv_no_pred.size() == 7);

        auto sv_empty_pred = fsv::filtered_string_view{""};
        CHECK(sv_empty_pred.size() == 0);
    }

    SECTION("Return filtered view size correctly with a filtering predicate") {
        auto sv_with_pred = fsv::filtered_string_view{"Toy Poodle", [](const char& c) { return c == 'o'; }};
        // View should be ooo
        CHECK(sv_with_pred.size() == 3);
    }

    SECTION("size() on a default-constructed view") {
        // Should always have size 0
        auto sv_default = fsv::filtered_string_view{};
        CHECK(sv_default.size() == 0);
    }
}

TEST_CASE("empty() member function") {
    SECTION("empty() returns false for a non-empty view with the default predicate") {
        auto sv_non_empty = fsv::filtered_string_view{"Australian Shephard"};

        CHECK(sv_non_empty.size() > 0);
        CHECK_FALSE(sv_non_empty.empty());
    }

    SECTION("empty() returns true for a default-constructed view") {
        auto sv_default = fsv::filtered_string_view{};
        CHECK(sv_default.empty());
    }

    SECTION("empty() returns true for a view constructed with an empty string") {
        auto sv_empty_string = fsv::filtered_string_view{""};
        CHECK(sv_empty_string.empty());
    }

    SECTION("empty() returns true when a predicate filters all characters") {
        // View has underlying data, but its filtered size is 0.
        auto sv_filtered_to_empty = fsv::filtered_string_view{"Border Collie", [](const char& c) { return c == 'z'; }};
        CHECK(sv_filtered_to_empty.empty());
    }

    SECTION("empty() returns false when a predicate leaves some characters") {
        auto sv_filtered_non_empty = fsv::filtered_string_view{"Toy Poodle", [](const char& c) { return c == 'o'; }};
        CHECK_FALSE(sv_filtered_non_empty.empty());
    }
}

TEST_CASE("data() member function") {
    SECTION("data() on a view constructed from a C-style string") {
        auto original_string = "Sum 42";

        // The predicate filters everything, but data() should ignore this.
        auto sv = fsv::filtered_string_view{original_string, [](const char&) { return false; }};

        // Returned pointer should be the same as the original pointer.
        CHECK(sv.data() == original_string);
    }

    SECTION("data() on a view constructed from a std::string") {
        const std::string original_string = "Malamute";
        auto sv = fsv::filtered_string_view{original_string};

        // Returned pointer should point to the std::string's internal buffer.
        CHECK(sv.data() == original_string.data());
    }

    SECTION("data() on a default-constructed view") {
        auto sv_default = fsv::filtered_string_view{};

        // Returned pointer should be nullptr.
        CHECK(sv_default.data() == nullptr);
    }

    SECTION("data() on a moved-from view") {
        auto sv1 = fsv::filtered_string_view{"some data"};
        auto sv2 = std::move(sv1);

        // Returned pointer of moved-from view should be nullptr
        CHECK(sv1.data() == nullptr);
    }
}

TEST_CASE("predicate() member function") {
    SECTION("predicate() returns the predicate passed during construction") {
        // Predicate accepts only the character 'X'.
        auto pred_only_x = [](const char& c) { return c == 'X'; };

        auto sv = fsv::filtered_string_view{"abcXdef", pred_only_x};

        // Retrieve the predicate from the view.
        const auto& retrieved_predicate = sv.predicate();

        // Check if the retrieved predicate has the same behavior as the original.
        CHECK(retrieved_predicate('a') == false);
        CHECK(retrieved_predicate('X') == true);
        CHECK(retrieved_predicate('d') == false);
    }

    SECTION("predicate() returns the default predicate when none is provided") {
        auto sv_default = fsv::filtered_string_view{"some string"};

        // Default predicate should always return true.
        const auto& default_predicate_retrieved = sv_default.predicate();

        CHECK(default_predicate_retrieved('a') == true);
        CHECK(default_predicate_retrieved('Z') == true);
        CHECK(default_predicate_retrieved('7') == true);
        CHECK(default_predicate_retrieved('\n') == true);
    }

    SECTION("Returned predicate is a const reference to the internal one") {
        auto pred = [](const char&) { return true; };
        auto sv = fsv::filtered_string_view{"test", pred};

        // Get address of the predicate returned by the function.
        const void* ptr1 = &sv.predicate();
        const void* ptr2 = &sv.predicate();

        // Addresses should be the same on subsequent calls, confirming it's a reference to the original predicate, not
        // a copy.
        CHECK(ptr1 == ptr2);
    }
}

TEST_CASE("filtered_string_view::operator== (and != implicitly)") {
    SECTION("Two views with identical content and default predicates") {
        auto sv1 = fsv::filtered_string_view{"hello world"};
        auto sv2 = fsv::filtered_string_view{"hello world"};

        CHECK(sv1 == sv2);
        CHECK_FALSE(sv1 != sv2);
    }

    SECTION("Two views with different content are not equal") {
        auto const lo = fsv::filtered_string_view{"aaa"};
        auto const hi = fsv::filtered_string_view{"zzz"};

        CHECK_FALSE(lo == hi);
        CHECK(lo != hi);
    }

    SECTION("Two views with different lengths are not equal") {
        auto sv_short = fsv::filtered_string_view{"abc"};
        auto sv_long = fsv::filtered_string_view{"abcd"};

        CHECK_FALSE(sv_short == sv_long);
        CHECK(sv_short != sv_long);
    }

    SECTION("Comparison with an empty view") {
        auto sv_non_empty = fsv::filtered_string_view{"a"};
        auto sv_empty = fsv::filtered_string_view{""};

        CHECK_FALSE(sv_non_empty == sv_empty);
        CHECK(sv_empty == fsv::filtered_string_view{}); // Compare to default-constructed
    }

    SECTION("Equality is determined by filtered content, not underlying data") {
        // Both sv1 and sv2 will have a filtered content of "123".
        auto sv1 = fsv::filtered_string_view{"a1b2c3d", is_digit};
        auto sv2 = fsv::filtered_string_view{"x1y2z3w", is_digit};

        REQUIRE(static_cast<std::string>(sv1) == "123");
        REQUIRE(static_cast<std::string>(sv2) == "123");

        CHECK(sv1 == sv2);
        CHECK_FALSE(sv1 != sv2);
    }

    SECTION("Views with different filtered content are not equal") {
        // sv1 -> "123", sv2 -> "124"
        auto sv1 = fsv::filtered_string_view{"a1b2c3d", is_digit};
        auto sv2 = fsv::filtered_string_view{"x1y2z4w", is_digit};

        CHECK_FALSE(sv1 == sv2);
        CHECK(sv1 != sv2);
    }

    SECTION("Equality is not affected by the predicate function itself") {
        // Two different predicates but the views should still be considered equal.
        auto pred1 = [](const char& c) { return c > 'c'; }; // Keeps "de"
        auto pred2 = [](const char& c) { return c == 'd' || c == 'e'; }; // Also keeps "de"

        auto sv1 = fsv::filtered_string_view{"abcde", pred1};
        auto sv2 = fsv::filtered_string_view{"abcde", pred2};

        REQUIRE(static_cast<std::string>(sv1) == "de");
        REQUIRE(static_cast<std::string>(sv2) == "de");

        CHECK(sv1 == sv2);
        CHECK_FALSE(sv1 != sv2);
    }
}

TEST_CASE("filtered_string_view::operator<=>") {
    SECTION("Comparisons with default predicate") {
        auto sv_abc = fsv::filtered_string_view{"abc"};
        auto sv_abd = fsv::filtered_string_view{"abd"};
        auto sv_xyz = fsv::filtered_string_view{"xyz"};

        // Less than
        CHECK((sv_abc <=> sv_abd) == std::strong_ordering::less);
        CHECK(sv_abc < sv_abd);
        CHECK((sv_abd <=> sv_xyz) == std::strong_ordering::less);
        CHECK(sv_abd < sv_xyz);

        // Greater than
        CHECK((sv_xyz <=> sv_abc) == std::strong_ordering::greater);
        CHECK(sv_xyz > sv_abc);

        // Equal
        CHECK((sv_abc <=> fsv::filtered_string_view{"abc"}) == std::strong_ordering::equal);
        CHECK(sv_abc == fsv::filtered_string_view{"abc"});
    }

    SECTION("Comparisons where one view is a prefix of the other") {
        auto sv_prefix = fsv::filtered_string_view{"cat"};
        auto sv_full = fsv::filtered_string_view{"caterpillar"};

        // Shorter string is less than a longer one if it's a prefix.
        CHECK((sv_prefix <=> sv_full) == std::strong_ordering::less);
        CHECK(sv_prefix < sv_full);
        CHECK(sv_full > sv_prefix);
    }

    SECTION("Comparisons are based on filtered content") {
        auto lo = fsv::filtered_string_view{"horn"};
        auto hi = fsv::filtered_string_view{"a mule", [](char const& c) { return c != 'a' && c != ' '; }}; // -> "mule"

        REQUIRE(static_cast<std::string>(hi) == "mule");

        // "horn" comes before "mule" lexicographically.
        CHECK((lo <=> hi) == std::strong_ordering::less);
        CHECK(lo < hi);
        CHECK_FALSE(lo > hi);
        CHECK(lo <= hi);
    }

    SECTION("Comparison with an empty view") {
        auto sv_non_empty = fsv::filtered_string_view{"a"};
        auto sv_empty = fsv::filtered_string_view{""};

        // Any non-empty string is greater than an empty string.
        CHECK((sv_non_empty <=> sv_empty) == std::strong_ordering::greater);
        CHECK(sv_non_empty > sv_empty);

        CHECK((sv_empty <=> sv_non_empty) == std::strong_ordering::less);
        CHECK(sv_empty < sv_non_empty);
    }

    SECTION("Comparison of two views that filter to the same content") {
        auto sv1 = fsv::filtered_string_view{"a1b2c", is_digit}; // -> "12"
        auto sv2 = fsv::filtered_string_view{"x1y2z", is_digit}; // -> "12"

        CHECK((sv1 <=> sv2) == std::strong_ordering::equal);
        CHECK(sv1 == sv2);
        CHECK(sv1 <= sv2);
        CHECK(sv1 >= sv2);
    }

    SECTION("All six operators work correctly through the spaceship operator") {
        auto sv1 = fsv::filtered_string_view{"apple"};
        auto sv2 = fsv::filtered_string_view{"banana"};

        CHECK(sv1 < sv2);
        CHECK(sv2 > sv1);
        CHECK(sv1 <= sv2);
        CHECK(sv2 >= sv1);
        CHECK(sv1 != sv2);

        // Check less than or equal to self
        CHECK(sv1 <= sv1);
        CHECK(sv1 >= sv1);
    }
}

TEST_CASE("filtered_string_view::operator<<") {
    SECTION("Streaming a view with the default predicate") {
        auto sv = fsv::filtered_string_view{"hello world"};

        std::stringstream ss;
        ss << sv;

        CHECK(ss.str() == "hello world");
    }

    SECTION("Streaming a view with a filtering predicate") {
        auto sv = fsv::filtered_string_view{"c++ > rust > java", [](const char& c) { return c == 'c' || c == '+'; }};

        std::stringstream ss;
        ss << sv;

        CHECK(ss.str() == "c++");
    }

    SECTION("Streaming an empty view") {
        auto sv_empty = fsv::filtered_string_view{""};

        std::stringstream ss;
        ss << sv_empty;

        CHECK(ss.str().empty());
    }

    SECTION("Streaming a view that is empty due to filtering") {
        auto sv_filtered_empty = fsv::filtered_string_view{"Rhythm", [](const char& c) { return c == 'a'; }};
        REQUIRE(sv_filtered_empty.empty());

        std::stringstream ss;
        ss << sv_filtered_empty;

        CHECK(ss.str().empty());
    }

    SECTION("Chaining stream operations") {
        auto sv1 = fsv::filtered_string_view{"ab_c", is_alpha}; // -> "abc"
        auto sv2 = fsv::filtered_string_view{"12-3", is_digit}; // -> "123"

        std::stringstream ss;
        // Test operator returns std::ostream& correctly, allowing chaining.
        ss << "Data: " << sv1 << ", " << sv2 << ".";

        CHECK(ss.str() == "Data: abc, 123.");
    }
}

TEST_CASE("Non-Member Utility Function: compose") {
    SECTION("compose combines multiple filters with logical AND") {
        auto best_languages = fsv::filtered_string_view{"c / c++"};
        auto filters = std::vector<fsv::filter>{[](const char& c) { return c == 'c' || c == '+' || c == '/'; },
                                                [](const char& c) { return c > ' '; },
                                                [](const char& c) {
                                                    (void)c;
                                                    return true;
                                                }};

        auto sv = fsv::compose(best_languages, filters);

        CHECK(static_cast<std::string>(sv) == "c/c++");

        // Underlying data should still be the original.
        CHECK(sv.data() == best_languages.data());
    }

    SECTION("compose with an empty vector of filters") {
        auto sv = fsv::filtered_string_view{"hello"};
        auto empty_filters = std::vector<fsv::filter>{};

        auto composed_sv = fsv::compose(sv, empty_filters);

        // With no filters, composed predicate should behave like a "true" predicate.
        CHECK(static_cast<std::string>(composed_sv) == "hello");
    }

    SECTION("compose ignores the original view's predicate") {
        // Original view filters out everything.
        auto original_sv = fsv::filtered_string_view{"1a2b3c", [](char) { return false; }};
        REQUIRE(original_sv.empty());

        auto filters = std::vector<fsv::filter>{is_digit};

        // New view should use the new filters on the original underlying data, ignoring the original view's predicate.
        auto composed_sv = fsv::compose(original_sv, filters);

        CHECK(static_cast<std::string>(composed_sv) == "123");
    }
}

TEST_CASE("Non-Member Utility Function: split") {
    SECTION("Split in the middle") {
        auto sv = fsv::filtered_string_view{"a-b-c"};
        auto tok = fsv::filtered_string_view{"-"};
        auto result = fsv::split(sv, tok);

        auto expected = std::vector<std::string>{"a", "b", "c"};
        CHECK(views_to_strings(result) == expected);
    }

    SECTION("Split with a multi-character delimiter") {
        auto sv = fsv::filtered_string_view{"one<>two<>three"};
        auto tok = fsv::filtered_string_view{"<>"};
        auto result = fsv::split(sv, tok);

        auto expected = std::vector<std::string>{"one", "two", "three"};
        CHECK(views_to_strings(result) == expected);
    }

    SECTION("Split on filtered views") {
        auto wentworth = fsv::filtered_string_view{"Malcom? Bligh? Turnbull", [](const char& c) { return c != '?'; }};
        auto token = fsv::filtered_string_view{" 2015", [](const char& c) { return c == ' '; }};

        REQUIRE(static_cast<std::string>(wentworth) == "Malcom Bligh Turnbull");
        REQUIRE(static_cast<std::string>(token) == " ");

        auto representative = fsv::split(wentworth, token);

        auto expected = std::vector<std::string>{"Malcom", "Bligh", "Turnbull"};
        CHECK(views_to_strings(representative) == expected);
    }

    SECTION("Delimiter at the beginning and end") {
        auto sv = fsv::filtered_string_view{"xax"};
        auto tok = fsv::filtered_string_view{"x"};
        auto v = fsv::split(sv, tok);

        // Splitting "xax" by "x" should result: "", "a", ""
        auto expected = std::vector<std::string>{"", "a", ""};
        CHECK(views_to_strings(v) == expected);
    }

    SECTION("Consecutive delimiters") {
        auto sv = fsv::filtered_string_view{"xx"};
        auto tok = fsv::filtered_string_view{"x"};
        auto v = fsv::split(sv, tok);

        // Splitting "xx" by "x" results in an empty string between them.
        auto expected = std::vector<std::string>{"", "", ""};
        CHECK(views_to_strings(v) == expected);
    }

    SECTION("Edge Cases: No delimiter found") {
        auto sv = fsv::filtered_string_view{"fishing"};
        auto tok = fsv::filtered_string_view{"robert"};
        auto result = fsv::split(sv, tok);

        // Should return a vector with a single element: a copy of the original view.
        REQUIRE(result.size() == 1);
        CHECK(static_cast<std::string>(result[0]) == "fishing");
    }

    SECTION("Edge Cases: Empty token") {
        auto sv = fsv::filtered_string_view{"fishing"};
        auto empty_tok = fsv::filtered_string_view{""};
        auto result = fsv::split(sv, empty_tok);

        // Should return a vector with a single element.
        REQUIRE(result.size() == 1);
        CHECK(static_cast<std::string>(result[0]) == "fishing");
    }
}

TEST_CASE("Non-Member Utility Function: substr") {
    SECTION("Substring with position and count") {
        auto sv = fsv::filtered_string_view{"new york city"};

        auto sub = fsv::substr(sv, 4, 4);
        CHECK(static_cast<std::string>(sub) == "york");
    }

    SECTION("Substring with position and no count") {
        auto sv = fsv::filtered_string_view{"black pen"};

        auto sub = fsv::substr(sv, 6);
        CHECK(static_cast<std::string>(sub) == "pen");
    }

    SECTION("Substring with a filtering predicate") {
        auto sv = fsv::filtered_string_view{"Hello 123 World", is_alpha};
        REQUIRE(static_cast<std::string>(sv) == "HelloWorld");

        auto sub = fsv::substr(sv, 5, 5);
        CHECK(static_cast<std::string>(sub) == "World");
    }

    SECTION("Edge Cases: Zero-length substrings") {
        auto sv = fsv::filtered_string_view{"notebook"};

        // Zero-length substring by providing count = 0.
        auto sub1 = fsv::substr(sv, 3, 0);
        CHECK(sub1.empty());
        CHECK(static_cast<std::string>(sub1) == "");

        // Zero-length substring by starting at the end of the view.
        auto sub2 = fsv::substr(sv, sv.size());
        CHECK(sub2.empty());
        CHECK(static_cast<std::string>(sub2) == "");
    }

    SECTION("Edge Cases: `count` extends beyond end of the view") {
        auto sv = fsv::filtered_string_view{"short"};

        auto sub = fsv::substr(sv, 2, 100);
        CHECK(static_cast<std::string>(sub) == "ort");
    }

    SECTION("Edge Cases: Default arguments") {
        auto sv = fsv::filtered_string_view{"default args"};

        // Should return a copy of the entire view.
        auto sub = fsv::substr(sv);
        CHECK(sub == sv);
    }

    SECTION("Throws std::out_of_range for invalid position") {
        auto sv_no_filter = fsv::filtered_string_view{"abcde"};
        CHECK_THROWS_AS(fsv::substr(sv_no_filter, 6), std::out_of_range);

        auto sv_with_filter = fsv::filtered_string_view{"the right honourable. anthony charles lynton BLAIR",
                                                        [](const char& c) { return c >= 'A' && c <= 'Z'; }};
        CHECK(sv_with_filter.size() == 5);
        CHECK_THROWS_AS(fsv::substr(sv_with_filter, 6), std::out_of_range);
    }
}

TEST_CASE("Iterators") {
    // Helper Function: no_vowels
    auto no_vowels = [](const char& c) { return !(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'); };

    SECTION("begin() and end() with a iterator-based for loop") {
        auto sv = fsv::filtered_string_view{"samoyed", no_vowels};

        auto result = std::string{};
        for (auto it = sv.begin(); it != sv.end(); ++it) {
            result.push_back(*it);
        }
        CHECK(result == "smyd");
    }

    SECTION("begin() points to the first valid character") {
        auto sv = fsv::filtered_string_view{"education", no_vowels};

        auto it = sv.begin();
        REQUIRE(it != sv.end());
        CHECK(*it == 'd');
    }

    SECTION("Manual iteration with operator++") {
        auto sv = fsv::filtered_string_view{"testing 123", is_vowel};

        // Expected: "ei"
        auto it = sv.begin();

        CHECK(*it == 'e');
        ++it;
        CHECK(*it == 'i');
        ++it;
        CHECK(it == sv.end()); // should equal end() after last char
    }

    SECTION("Iteration with operator--") {
        const auto str = std::string("tosa");
        const auto s = fsv::filtered_string_view{str};

        auto it = s.cend();

        REQUIRE(s.size() == 4);
        CHECK(*std::prev(it, 1) == 'a');
        CHECK(*std::prev(it, 2) == 's');
        CHECK(*std::prev(it, 3) == 'o');
        CHECK(*std::prev(it, 4) == 't');

        // Manual decrement
        --it;
        CHECK(*it == 'a');
        --it;
        CHECK(*it == 's');
        --it;
        CHECK(*it == 'o');
        --it;
        CHECK(*it == 't');
        CHECK(it == s.begin());
    }

    SECTION("const_iterator (cbegin/cend) on a const view") {
        const auto sv = fsv::filtered_string_view{"const test", no_vowels};
        // Expected: "cnst tst"
        auto result = std::string{};

        for (auto it = sv.cbegin(); it != sv.cend(); ++it) {
            result.push_back(*it);
        }
        CHECK(result == "cnst tst");
    }

    SECTION("reverse_iterator (rbegin/rend) works correctly") {
        auto sv = fsv::filtered_string_view{"milo", [](const char& c) { return !(c == 'i' || c == 'o'); }};

        auto result = std::string{};
        for (auto rit = sv.rbegin(); rit != sv.rend(); ++rit) {
            result.push_back(*rit);
        }
        CHECK(result == "lm");
    }

    SECTION("const_reverse_iterator (crbegin/crend) on a const view") {
        const auto sv = fsv::filtered_string_view{"puppy", [](const char& c) { return !(c == 'u' || c == 'y'); }};

        auto result = std::string{};
        for (auto crit = sv.crbegin(); crit != sv.crend(); ++crit) {
            result.push_back(*crit);
        }
        CHECK(result == "ppp");
    }
}

TEST_CASE("Chained fsv operations") {
    const auto original_str = std::string{"--1a 2b 3c--"};
    auto sv = fsv::filtered_string_view{original_str};

    // 1. create view that keeps only letters and digits using compose()
    auto composed_sv = fsv::compose(sv,
                                    {
                                        [](const char& c) { return c != '-'; }, // not a dash
                                        [](const char& c) { return c != ' '; }, // not a space
                                        [](const char& c) { return std::isalnum(c); } // is letter/digit
                                    });

    // Expected: "1a2b3c"
    CHECK(static_cast<std::string>(composed_sv) == "1a2b3c");

    // 2. Create substring of composed view starting at index 1 and with length 4 -> "a2b3"
    auto sub_sv = fsv::substr(composed_sv, 1, 4);
    CHECK(static_cast<std::string>(sub_sv) == "a2b3");

    // 3. Split substring by using token ""2b"
    auto token = fsv::filtered_string_view{"2b"};

    auto expected = std::vector<std::string>{"a", "3"};
    auto split_sv = fsv::split(sub_sv, token);

    CHECK(views_to_strings(split_sv) == expected);
}