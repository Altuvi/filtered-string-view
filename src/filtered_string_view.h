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
        public:
            using MEMBER_TYPEDEFS_GO_HERE = void;

            iter();

            auto operator*() const -> void; // change this
            auto operator->() const -> void; // change this

            auto operator++() -> iter&;
            auto operator++(int) -> iter;
            auto operator--() -> iter&;
            auto operator--(int) -> iter;

            friend auto operator==(const iter&, const iter&) -> bool;
            friend auto operator!=(const iter&, const iter&) -> bool;

        private:
            /* Implementation-specific helper functions*/

            /* Implementation-specific private members */
        };

    public:
        static filter default_predicate; // 2.3.1 only one version in every object
        ~filtered_string_view() = default;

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
        auto operator[](size_t n) const -> const char&;
        // 2.5.4. String Type Conversion
        explicit operator std::string() const;

        // 2.6. Member Functions
        auto at(size_t index) const -> const char&; // 2.6.1. at
        auto size() const noexcept -> std::size_t; // 2.6.2. size
        auto empty() const noexcept -> bool; // 2.6.3. empty
        auto data() const noexcept -> const char*; // 2.6.4. data
        auto predicate() const noexcept -> const filter&; // 2.6.5. predicate

        using iterator = void; // change this
        using const_iterator = void; // change this
        using reverse_iterator = void; // change this
        using const_reverse_iterator = void; // change this

    private:
        /* Implementation-specific helper functions*/
        filtered_string_view(const char* pointer, std::size_t length, filter predicate);

        /* Implementation-specific private members */
        const char* pointer_;
        std::size_t length_;
        filter predicate_;
    };
} // namespace fsv

#endif // COMP6771_ASS2_FSV_H
