#ifndef COMP6771_ASS2_FSV_H
#define COMP6771_ASS2_FSV_H

#include <compare>
#include <functional>
#include <iterator>
#include <optional>
#include <string>

namespace fsv {
    using filter = std::function<bool(const char&)>; // returns bool and takes in a const char&

    class filtered_string_view {
        class iter {
            friend class filtered_string_view;

        public:
            using iterator_category = std::bidirectional_iterator_tag;
            using value_type = char;
            using reference = const char&;
            using pointer = void;
            using difference_type = std::ptrdiff_t;

            iter() = default; // Public default constructor

            auto operator*() const -> reference;
            auto operator->() const -> pointer;

            auto operator++() -> iter&; // it++
            auto operator++(int) -> iter; // ++it
            auto operator--() -> iter&; // it--
            auto operator--(int) -> iter; // --it

            friend auto operator==(const iter& it1, const iter& it2) -> bool {
                return it1.curr_pointer_ == it2.curr_pointer_;
            };
            friend auto operator!=(const iter& it1, const iter& it2) -> bool {
                return !(it1 == it2);
            };

        private:
            /* Implementation-specific helper functions*/
            // Private constructor
            iter(const char* curr_pointer, const char* begin, const char* end, const filter* predicate);

            /* Implementation-specific private members */
            const char* curr_pointer_;
            const char* begin_; // pointer to first char in unfiltered string
            const char* end_; // pointer to one past last char in unfiltered string
            const filter* predicate_;
        };

    public:
        static filter default_predicate; // 2.3.1 only one version in every object
        ~filtered_string_view() noexcept = default;

        filtered_string_view(); // 2.4.1. Default Constructor
        filtered_string_view(const std::string& str); // 2.4.2. Implicit String Constructor
        filtered_string_view(const std::string& str, filter predicate); // 2.4.3. String Constructor with Predicate
        filtered_string_view(const char* str); // 2.4.4. Implicit Null-Terminated String Constructor
        filtered_string_view(const char* str, filter predicate); // 2.4.5. Null-Terminated String with Predicate

        // 2.4.6 Copy and Move Constructors
        /* 1 */ filtered_string_view(const filtered_string_view& other);
        /* 2 */ filtered_string_view(filtered_string_view&& other) noexcept;

        // 2.5. Member Operators
        // 2.5.1. Copy Assignment
        auto operator=(const filtered_string_view& other) -> filtered_string_view&;
        // 2.5.2. Move Assignment
        auto operator=(filtered_string_view&& other) noexcept -> filtered_string_view&;
        // 2.5.3. Subscript
        [[nodiscard]] auto operator[](size_t n) const -> const char&;
        // 2.5.4. String Type Conversion
        explicit operator std::string() const;

        // 2.6. Member Functions
        [[nodiscard]] auto at(size_t index) const -> const char&; // 2.6.1. at
        [[nodiscard]] auto size() const -> std::size_t; // 2.6.2. size
        [[nodiscard]] auto empty() const -> bool; // 2.6.3. empty
        [[nodiscard]] auto data() const noexcept -> const char*; // 2.6.4. data
        [[nodiscard]] auto predicate() const noexcept -> const filter&; // 2.6.5. predicate

        // 2.7. Non-Member Operators
        // 2.7.1. Equality Comparison
        friend auto operator==(const filtered_string_view& lhs, const filtered_string_view& rhs) -> bool;

        // 2.7.2. Relational Comparison
        friend auto operator<=>(const filtered_string_view& lhs, const filtered_string_view& rhs) -> std::strong_ordering;

        // 2.7.3. Output Stream
        friend auto operator<<(std::ostream& os, const filtered_string_view& fsv) -> std::ostream&;

        // 2.8. Non-Member Utility Functions
        // 2.8.1 compose
        friend auto compose(const filtered_string_view& fsv, const std::vector<filter>& filts) -> filtered_string_view;

        // 2.8.3. substr
        friend auto substr(const filtered_string_view& fsv, size_t pos, std::optional<size_t> count)
            -> filtered_string_view;

        using iterator = iter;
        using const_iterator = iter;
        using reverse_iterator = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        // 2.10 Range
        // non-const begin/end
        auto begin() -> iterator;
        auto end() -> iterator;

        // const begin/end
        auto begin() const -> const_iterator {
            return cbegin();
        };
        auto cbegin() const -> const_iterator;
        auto end() const -> const_iterator {
            return cend();
        };
        auto cend() const -> const_iterator;

        // non-const rbegin/rend
        auto rbegin() -> reverse_iterator {
            return reverse_iterator{end()};
        }
        auto rend() -> reverse_iterator {
            return reverse_iterator{begin()};
        }

        // const rbegin/rend
        auto rbegin() const -> const_reverse_iterator {
            return crbegin();
        }
        auto rend() const -> const_reverse_iterator {
            return crend();
        }
        auto crbegin() const -> const_reverse_iterator {
            return const_reverse_iterator{cend()};
        }
        auto crend() const -> const_reverse_iterator {
            return const_reverse_iterator{cbegin()};
        }

    private:
        /* Implementation-specific helper functions*/
        filtered_string_view(const char* pointer, std::size_t length, filter predicate);

        /* Implementation-specific private members */
        const char* pointer_; // pointer to og string
        std::size_t length_; // length of og string
        filter predicate_;
    };

    // 2.8.1 compose
    [[nodiscard]] auto compose(const filtered_string_view& fsv, const std::vector<filter>& filts) -> filtered_string_view;

    // 2.8.2. split
    [[nodiscard]] auto split(const filtered_string_view& fsv, const filtered_string_view& tok)
        -> std::vector<filtered_string_view>;

    // 2.8.3. substr
    [[nodiscard]] auto substr(const filtered_string_view& fsv, size_t pos = 0, std::optional<size_t> count = std::nullopt)
        -> filtered_string_view;
} // namespace fsv

#endif // COMP6771_ASS2_FSV_H
