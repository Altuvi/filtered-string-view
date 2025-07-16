#include "./filtered_string_view.h"
#include <cstring>

// Implement here
namespace fsv {

    // Private constructor
    filtered_string_view::filtered_string_view(const char* pointer, std::size_t length, filter predicate)
    : pointer_{pointer}
    , length_{length}
    , predicate_{std::move(predicate)} {}

    // Define static default_predicate (using lambda function)
    filter filtered_string_view::default_predicate = [](const char&) { return true; };

    // PUBLIC CONSTRUCTORS
    // 2.4.1. Default Constructor
    filtered_string_view::filtered_string_view()
    : filtered_string_view(nullptr, 0, filtered_string_view::default_predicate) {}

    // 2.4.2. Implicit Constructor
    filtered_string_view::filtered_string_view(const std::string& str)
    : filtered_string_view(str.data(), str.size(), filtered_string_view::default_predicate) {}

    // 2.4.3. String Constructor with Predicate
    filtered_string_view::filtered_string_view(const std::string& str, filter predicate)
    : filtered_string_view(str.data(), str.size(), std::move(predicate)) {}

    // 2.4.4. Implicit Null-Terminated String Constructor
    filtered_string_view::filtered_string_view(const char* str)
    : filtered_string_view(str, std::strlen(str), filtered_string_view::default_predicate) {}

    // 2.4.5. Null-Terminated String with Predicate Constructor
    filtered_string_view::filtered_string_view(const char* str, filter predicate)
    : filtered_string_view(str, std::strlen(str), std::move(predicate)) {}

    // 2.4.6. Copy and Move Constructors
    // Copy constructor
    filtered_string_view::filtered_string_view(const filtered_string_view& other)
    : filtered_string_view(other.pointer_, other.length_, other.predicate_) {}

    // Move constructor
    filtered_string_view::filtered_string_view(filtered_string_view&& other) noexcept
    : pointer_(other.pointer_)
    , length_(other.length_)
    , predicate_(std::move(other.predicate_)) {
        // Moved from object should have its predicate set to a default-constructed std::function with all other members
        // set to an appropriate default;
        other.pointer_ = nullptr;
        other.length_ = 0;
        other.predicate_ = filter{}; // default-constructed std::function
    }

    // 2.5. Member Operators
    // 2.5.1. Copy Assignment
    auto filtered_string_view::operator=(const filtered_string_view& other) -> filtered_string_view& {
        // Copy only if object is not the same as other
        if (this != &other) {
            pointer_ = other.pointer_;
            length_ = other.length_;
            predicate_ = other.predicate_;
        }
        return *this; // return reference
    }

    // 2.5.2. Move Assignment
    auto filtered_string_view::operator=(filtered_string_view&& other) noexcept -> filtered_string_view& {
        // Check if not self-assignment
        if (this != &other) {
            pointer_ = other.pointer_;
            length_ = other.length_;
            predicate_ = std::move(other.predicate_);

            // moved from object should be left in the same state as a move-constructed filtered_string_view.
            other.pointer_ = nullptr;
            other.length_ = 0;
            other.predicate_ = filter{};
        }
        return *this;
    }

    // 2.5.3. Subscript
    auto filtered_string_view::operator[](size_t n) const -> const char& {
        std::size_t filtered_index = 0; // Store index of filtered string

        auto it = std::find_if(pointer_, pointer_ + length_, [this, &filtered_index, n](char c) {
            // Return true if satisfy predicate and post-incremented filtered index = n
            return predicate_(c) && filtered_index++ == n;
        });

        return *it; // undefined behaviour if not found
    }

    // 2.5.4. String Type Conversion
    filtered_string_view::operator std::string() const {
        auto result = std::string{}; // Initialise string

        // Iterate and filter fsv, returning string satsifying predicate
        std::for_each(pointer_, pointer_ + length_, [this, &result](char c) {
            if (predicate_(c))
                result.push_back(c);
        });

        return result;
    }

    // 2.6. Member Functions
    // 2.6.1. at
    auto filtered_string_view::at(size_t index) const -> const char& {
        if (index >= size()) {
            throw std::domain_error{"filtered_string_view::at(" + std::to_string(index) + "): invalid index"};
        }
        std::size_t filtered_index = 0; // Store index of filtered string

        auto it = std::find_if(pointer_, pointer_ + length_, [this, &filtered_index, index](char c) {
            // Return true if satisfy predicate and post-incremented filtered index = n
            return predicate_(c) && filtered_index++ == index;
        });

        return *it; // Dereference iter pointer to char reference object
    }

    // 2.6.2. size
    auto filtered_string_view::size() const noexcept -> std::size_t {
        return static_cast<std::size_t>(std::count_if(pointer_, pointer_ + length_, predicate_));
    }

    // 2.6.3. empty
    auto filtered_string_view::empty() const noexcept -> bool {
        return size() == 0;
    }

    // 2.6.4. data
    auto filtered_string_view::data() const noexcept -> const char* {
        return pointer_;
    }

    // 2.6.5. predicate
    auto filtered_string_view::predicate() const noexcept -> const filter& {
        return predicate_;
    }

    // 2.7. Non-Member Opeerators
    // 2.7.1. Equality Comparison
    auto operator==(const filtered_string_view& lhs, const filtered_string_view& rhs) -> bool {
        // Compare fsvs using std::equal
        return std::equal(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
    }

    // 2.7.2. Relational Comparison
    auto operator<=>(const filtered_string_view& lhs, const filtered_string_view& rhs) -> std::strong_ordering {
        return static_cast<std::string>(lhs) <=> static_cast<std::string>(rhs);
    }

    // 2.7.3. Output Stream
    auto operator<<(std::ostream& os, const filtered_string_view& fsv) -> std::ostream& {
        return os << static_cast<std::string>(fsv);
    }

    // 2.8. Non-Member Utility Functions
    // 2.8.1 compose
    auto compose(const filtered_string_view& fsv, const std::vector<filter>& filts) -> filtered_string_view {
        // Create new predicate that returns true if all filters in filts all return true
        filter combined = [filts](const char& c) {
            return std::all_of(filts.begin(), filts.end(), [&c](const filter& filt) { return filt(c); });
        };

        return filtered_string_view{fsv.pointer_, fsv.length_, combined};
    }

    // 2.9. Iterator
    // Private constructor
    filtered_string_view::iter::iter(const char* curr_pointer, const char* begin, const char* end, const filter* predicate)
    : curr_pointer_{curr_pointer}
    , begin_{begin}
    , end_{end}
    , predicate_{predicate} {}

    // Dereference
    auto filtered_string_view::iter::operator*() const -> reference {
        return *curr_pointer_;
    }

    // Arrow operator
    auto filtered_string_view::iter::operator->() const -> const char* {
        return curr_pointer_;
    }

    // Pre-increment
    auto filtered_string_view::iter::operator++() -> iter& {
        if (curr_pointer_ == end_)
            return *this; // return immediately if current pointer points to end of fsv
        do {
            ++curr_pointer_;
        } while (curr_pointer_ != end_ && !(*predicate_)(*curr_pointer_)); // Check if pointer is not at the end and
                                                                           // skip chars that don't satisfy the
                                                                           // predicate
        return *this;
    }

    // Post-increment
    auto filtered_string_view::iter::operator++(int) -> iter {
        auto old = *this; // save copy of object
        ++(*this); // Increment self
        return old;
    }

    // Pre-decrement
    auto filtered_string_view::iter::operator--() -> iter& {
        if (curr_pointer_ == begin_)
            return *this; // return immediately if current pointer points to start of fsv

        do {
            --curr_pointer_;
            // If current pointer satisfies predicate break out of loop and return object
            if ((*predicate_)(*curr_pointer_)) {
                break;
            }
        } while (curr_pointer_ != begin_);

        return *this;
    }

    // Post-decrement
    auto filtered_string_view::iter::operator--(int) -> iter {
        auto old = *this;
        --(*this);
        return old;
    }

    // 2.10 Ranges (begin() and end() methods)
    auto filtered_string_view::begin() -> iterator {
        auto curr_ptr = pointer_;

        // Get pointer to first char that satisfies predicate
        while (curr_ptr != pointer_ + length_ && !predicate_(*curr_ptr)) {
            ++curr_ptr;
        }

        return iter{curr_ptr, pointer_, pointer_ + length_, &predicate_};
    }

    auto filtered_string_view::end() -> iterator {
        return iter{pointer_ + length_, pointer_, pointer_ + length_, &predicate_};
    }

    auto filtered_string_view::cbegin() const -> const_iterator {
        auto curr_ptr = pointer_;

        // Get pointer to first char that satisfies predicate
        while (curr_ptr != pointer_ + length_ && !predicate_(*curr_ptr)) {
            ++curr_ptr;
        }

        return iter{curr_ptr, pointer_, pointer_ + length_, &predicate_};
    }

    auto filtered_string_view::cend() const -> const_iterator {
        return iter{pointer_ + length_, pointer_, pointer_ + length_, &predicate_};
    }

} // namespace fsv