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
            other.predicate_ = filtered_string_view::default_predicate;
        }
        return *this;
    }

    // 2.5.3. Subscript
    auto filtered_string_view::operator[](size_t n) -> const char& {
        std::size_t filtered_index = 0; // Store index of filtered string

        for (std::size_t i = 0; i < length_; ++i) {
            if (predicate_(pointer_[i])) {
                if (filtered_index == n) {
                    return pointer_[i];
                }
                ++filtered_index; // Only increment if predicate is satisfied
            }
        }

        // Can't be reached here unless accessing an invalid index (undefined behaviour)
        return pointer_[length_];
    }

    // 2.5.4. String Type Conversion
    filtered_string_view::operator std::string() const {
        auto result = std::string{}; // Initialise string

        for (std::size_t i = 0; i < length_; ++i) {
            if (predicate_(pointer_[i])) {
                result.push_back(pointer_[i]);
            }
        }

        return result;
    }

} // namespace fsv