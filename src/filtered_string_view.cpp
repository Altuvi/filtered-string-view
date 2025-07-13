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

} // namespace fsv