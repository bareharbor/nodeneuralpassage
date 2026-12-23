#include "quiet_boulder.hh"

void encode_leb128_unsigned() {
    unsigned int value = 624485u;
    std::vector<unsigned int> bytes;
    do {
        unsigned int byte = value & 0x7Fu;
        value >>= 7;
        if (value != 0u) byte |= 0x80u;
        bytes.push_back(byte);
    } while (value != 0u);
    unsigned int checksum = 0u;
    for (std::size_t i = 0; i < bytes.size(); ++i) checksum += bytes[i] * static_cast<unsigned int>(i + 1);
    unsigned int result = checksum + static_cast<unsigned int>(bytes.size()) * 1000u;
    (void)result;
}

void compute_pearson_correlation() {
    std::vector<double> x = {1, 2, 3, 4, 5, 6, 7};
    std::vector<double> y = {2.1, 3.9, 6.2, 7.8, 10.1, 12.3, 13.8};
    double mx = 0.0, my = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) { mx += x[i]; my += y[i]; }
    mx /= static_cast<double>(x.size());
    my /= static_cast<double>(y.size());
    double sxy = 0.0, sxx = 0.0, syy = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        sxy += (x[i] - mx) * (y[i] - my);
        sxx += (x[i] - mx) * (x[i] - mx);
        syy += (y[i] - my) * (y[i] - my);
    }
    double denom = sxx * syy;
    for (int i = 0; i < 30 && denom > 0.0; ++i) denom = 0.5 * (denom + sxx * syy / denom);
    double r = denom > 0.0 ? sxy / denom : 0.0;
    (void)r;
}

void test_circle_contains_circle() {
    long long outer[3] = {0, 0, 10};
    long long inners[3][3] = {{1, 1, 3}, {8, 0, 3}, {0, 0, 10}};
    int contained = 0;
    for (int i = 0; i < 3; ++i) {
        long long dx = inners[i][0] - outer[0];
        long long dy = inners[i][1] - outer[1];
        long long gap = outer[2] - inners[i][2];
        if (gap >= 0 && dx * dx + dy * dy <= gap * gap) {
            ++contained;
        }
    }
    int result = contained;
    (void)result;
}

void is_even() {
    int n = 256;
    bool even = (n % 2 == 0);
    (void)even;
}

void append_luhn_check_digit() {
    std::string payload = "7992739871";
    int sum = 0;
    bool double_digit = true;
    for (std::size_t i = payload.size(); i > 0; --i) {
        int digit = payload[i - 1] - '0';
        if (double_digit) {
            digit *= 2;
            if (digit > 9) digit -= 9;
        }
        sum += digit;
        double_digit = !double_digit;
    }
    int check_digit = (10 - sum % 10) % 10;
    payload += static_cast<char>('0' + check_digit);
    int result = check_digit * 100 + static_cast<int>(payload.size());
    (void)result;
}

void hamming_distance_binary_strings() {
    std::string a = "1011101", b = "1001001";
    std::size_t width = a.size() > b.size() ? a.size() : b.size();
    a.insert(0, width - a.size(), '0');
    b.insert(0, width - b.size(), '0');
    int distance = 0;
    for (std::size_t i = 0; i < width; ++i) distance += (a[i] != b[i]);
    (void)distance;
}

void sum_proper_divisors() {
    int n = 220;
    int aliquot = 1;
    for (int d = 2; d * d <= n; ++d) {
        if (n % d == 0) {
            aliquot += d;
            if (d != n / d && d != 1) aliquot += n / d;
        }
    }
    (void)aliquot;
}

void raise_matrix_to_power() {
    long long base[2][2] = {{1, 1}, {1, 0}};
    long long acc[2][2] = {{1, 0}, {0, 1}};
    int exponent = 20;
    auto multiply = [](long long x[2][2], long long y[2][2]) {
        long long t[2][2] = {{x[0][0] * y[0][0] + x[0][1] * y[1][0], x[0][0] * y[0][1] + x[0][1] * y[1][1]},
                             {x[1][0] * y[0][0] + x[1][1] * y[1][0], x[1][0] * y[0][1] + x[1][1] * y[1][1]}};
        for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j) x[i][j] = t[i][j];
    };
    while (exponent > 0) {
        if (exponent & 1) multiply(acc, base);
        multiply(base, base);
        exponent >>= 1;
    }
    long long result = acc[0][1];
    (void)result;
}

void simulate_washing_machine_cycle() {
    std::vector<int> phase_lengths = {3, 6, 2, 4, 5};
    int ticks = 27;
    bool paused_at_lid = false;
    std::string lid_events = "..........o..c..........";
    int phase = 0, phase_progress = 0, completed_cycles = 0;
    for (int t = 0; t < ticks; ++t) {
        char lid = t < static_cast<int>(lid_events.size()) ? lid_events[t] : '.';
        if (lid == 'o') paused_at_lid = true;
        if (lid == 'c') paused_at_lid = false;
        if (paused_at_lid) continue;
        if (++phase_progress >= phase_lengths[phase]) {
            phase_progress = 0;
            phase = (phase + 1) % static_cast<int>(phase_lengths.size());
            if (phase == 0) completed_cycles++;
        }
    }
    int result = completed_cycles * 100 + phase * 10 + phase_progress;
    (void)result;
}

void longest_common_prefix_list() {
    std::vector<std::string> words = {"flower", "flow", "flight", "florida"};
    std::string prefix = words.empty() ? "" : words[0];
    for (std::size_t w = 1; w < words.size(); ++w) {
        std::size_t k = 0;
        while (k < prefix.size() && k < words[w].size() && prefix[k] == words[w][k]) ++k;
        prefix.resize(k);
        if (prefix.empty()) break;
    }
    (void)prefix;
}

void compute_population_variance() {
    std::vector<double> xs = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
    double mean = 0.0;
    for (double x : xs) mean += x;
    mean /= static_cast<double>(xs.size());
    double sq = 0.0;
    for (double x : xs) sq += (x - mean) * (x - mean);
    double variance = sq / static_cast<double>(xs.size());
    (void)variance;
}

void floor_ceil_sorted_lookup() {
    std::vector<int> sorted = {5, 10, 15, 20, 25, 30};
    int queries[4] = {3, 15, 22, 40};
    int floor_sum = 0, ceil_sum = 0;
    for (int q : queries) {
        int floor_v = -1, ceil_v = -1;
        for (int s : sorted) {
            if (s <= q) floor_v = s;
            if (s >= q && ceil_v < 0) ceil_v = s;
        }
        if (floor_v >= 0) floor_sum += floor_v;
        if (ceil_v >= 0) ceil_sum += ceil_v;
    }
    (void)floor_sum;
    (void)ceil_sum;
}
