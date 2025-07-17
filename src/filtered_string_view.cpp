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
        // Throw error if index is out of bounds
        if (index >= size()) {
            throw std::domain_error{"filtered_string_view::at(" + std::to_string(index) + "): invalid index"};
        }
        return (*this)[index]; // Call subscript operator
    }

    // 2.6.2. size
    auto filtered_string_view::size() const -> std::size_t {
        return static_cast<std::size_t>(std::count_if(pointer_, pointer_ + length_, predicate_));
    }

    // 2.6.3. empty
    auto filtered_string_view::empty() const -> bool {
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
        // Check if sizes are equal
        if (lhs.size() != rhs.size())
            return false;

        // Compare fsvs using std::equal
        return std::equal(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
    }

    // 2.7.2. Relational Comparison
    auto operator<=>(const filtered_string_view& lhs, const filtered_string_view& rhs) -> std::strong_ordering {
        return std::lexicographical_compare_three_way(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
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

    // 2.8.2. split
    auto split(const filtered_string_view& fsv, const filtered_string_view& tok) -> std::vector<filtered_string_view> {
        // Materialise fsv and token
        const auto filtered_string = static_cast<std::string>(fsv);
        const auto token = static_cast<std::string>(tok);

        // Return vector with copied fsv if token not in filtered string
        if (filtered_string.find(token) == std::string::npos || token.empty() || filtered_string.empty()) {
            return std::vector{filtered_string_view{fsv}};
        }

        // Here token and fsv are non empty and token exists in filtered string
        auto result = std::vector<filtered_string_view>{};
        size_t current_pos = 0;
        size_t found_pos = 0;

        // Loop as long as token exists from current position of string
        while ((found_pos = filtered_string.find(token, current_pos)) != std::string::npos) {
            // Create slice of filtered string using substr
            result.push_back(fsv::substr(fsv, current_pos, found_pos - current_pos));

            // Update current position past token
            current_pos = found_pos + token.length();
        }

        // Append final part of filtered string
        result.push_back(fsv::substr(fsv, current_pos, filtered_string.length() - current_pos));

        return result;
    }

    // 2.8.3. substr
    auto substr(const filtered_string_view& fsv, size_t pos, std::optional<size_t> count) -> filtered_string_view {
        // Throw out of range object if pos > size of fsv
        if (pos > fsv.size()) {
            throw std::out_of_range{"filtered_string_view::substr(" + std::to_string(pos)
                                    + "): position out of range for filtered string of size "
                                    + std::to_string(fsv.size())};
        }
        // Determine length of substring which can be used to specify range of chars from fsv
        const auto substring_len = count ? std::min(*count, fsv.size() - pos) : fsv.size() - pos;

        // Can determine substring at this point

        // Use iterators to locate start and end positions in filtered view
        auto it = fsv.begin();
        std::advance(it, static_cast<std::ptrdiff_t>(pos));
        const auto* start_ptr = (it == fsv.end()) ? fsv.data() + fsv.length_ : &(*it);

        // Advance iterator to find end boundary
        std::advance(it, static_cast<std::ptrdiff_t>(substring_len));
        const auto* end_ptr = (it == fsv.end()) ? fsv.data() + fsv.length_ : &(*it);

        // Compute raw range in the original string
        const auto new_length = static_cast<size_t>(end_ptr - start_ptr);
        return filtered_string_view{start_ptr, new_length, fsv.predicate()};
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
    auto filtered_string_view::iter::operator->() const -> pointer{};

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
        // return immediately if current pointer points to start of fsv
        if (curr_pointer_ == begin_)
            return *this;

        // Loop until a char satisifies predicate and is not the first char
        while (curr_pointer_ != begin_) {
            --curr_pointer_;
            if ((*predicate_)(*curr_pointer_)) {
                return *this;
            }
        }

        // Return begin_ if reached here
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