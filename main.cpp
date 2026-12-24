#include "quiet_boulder.hh"

extern "C" int swift_crescent();
extern "C" void silver_prism();
extern "C" void vivid_maple();

static void run_ops() {
    compute_pearson_correlation();
    test_circle_contains_circle();
    is_even();
    append_luhn_check_digit();
    hamming_distance_binary_strings();
    sum_proper_divisors();
    simulate_washing_machine_cycle();
    longest_common_prefix_list();
    compute_population_variance();
    floor_ceil_sorted_lookup();
    encode_leb128_unsigned();
    raise_matrix_to_power();
    detect_carmichael_number();
    test_point_inside_triangle();
    reshape_matrix_dimensions();
    pancake_prefix_max_index();
}

int main() {
    run_ops();
    silver_prism();
    vivid_maple();
    return swift_crescent();
}
