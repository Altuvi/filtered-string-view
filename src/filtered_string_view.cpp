#include "./filtered_string_view.h"

// Implement here
namespace fsv {

    // Define static default_predicate (using lambda function)
    filter filtered_string_view::default_predicate = [](const char&) { return true; };
} // namespace fsv