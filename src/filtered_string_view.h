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
        static filter default_predicate;
        ~filtered_string_view() = default;

        using iterator = void; // change this
        using const_iterator = void; // change this
        using reverse_iterator = void; // change this
        using const_reverse_iterator = void; // change this

    private:
        /* Implementation-specific helper functions*/

        /* Implementation-specific private members */
        const char* pointer_;
        std::size_t length_;
        filter predicate_;
    };
} // namespace fsv

#endif // COMP6771_ASS2_FSV_H
