#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdint>
#include <omp.h>

// FLINT headers
#include <gmp.h>
#include <flint/flint.h>
#include <flint/nmod_poly.h>

using namespace std;

struct Rule {
    uint64_t a, b, c;
};

const Rule Rules[12] = {
    {1,0,1}, {1,0,2}, {1,1,1}, {1,1,2},
    {1,2,1}, {1,2,2}, {2,0,1}, {2,0,2},
    {2,1,1}, {2,1,2}, {2,2,1}, {2,2,2}
    
};

const uint64_t MOD = 3;

// Standalone Irreducibility Check using Ben-Or's Algorithm
bool is_irreducible_custom(const nmod_poly_t poly, slong deg) {
    if (deg <= 1) return true;

    nmod_poly_t x_pow, base, gcd_res, x_poly;
    nmod_poly_init(x_pow, MOD);
    nmod_poly_init(base, MOD);
    nmod_poly_init(gcd_res, MOD);
    nmod_poly_init(x_poly, MOD);

    nmod_poly_set_coeff_ui(base, 1, 1);   // x
    nmod_poly_set_coeff_ui(x_poly, 1, 1); // x

    bool is_irred = true;
    uint64_t q_i = 1;

    for (slong i = 1; i <= deg / 2; ++i) {
        q_i *= 3; // 3^i

        // x_pow = x^(3^i) mod poly
        nmod_poly_powmod_ui_binexp(x_pow, base, q_i, poly);

        // (x^(3^i) - x) mod poly
        nmod_poly_sub(x_pow, x_pow, x_poly);

        // gcd(x^(3^i) - x, poly)
        nmod_poly_gcd(gcd_res, x_pow, poly);

        // If degree of GCD > 0, it has a factor of degree <= deg/2
        if (nmod_poly_degree(gcd_res) > 0) {
            is_irred = false;
            break;
        }
    }

    nmod_poly_clear(x_pow);
    nmod_poly_clear(base);
    nmod_poly_clear(gcd_res);
    nmod_poly_clear(x_poly);

    return is_irred;
}

// Helper to check if a polynomial is primitive over GF(3)
bool check_primitive_flint(const nmod_poly_t poly, slong n) {
    // 1. Must be irreducible
    if (!is_irreducible_custom(poly, n)) return false;

    // 2. Period of degree n over GF(3) is 3^n - 1
    uint64_t period = 1;
    for (slong i = 0; i < n; ++i) period *= 3;
    period -= 1;

    // Prime factors of period
    vector<uint64_t> prime_factors;
    uint64_t temp = period;
    for (uint64_t d = 2; d * d <= temp; ++d) {
        if (temp % d == 0) {
            prime_factors.push_back(d);
            while (temp % d == 0) temp /= d;
        }
    }
    if (temp > 1) prime_factors.push_back(temp);

    // Test x^period == 1 mod poly
    nmod_poly_t rem, base;
    nmod_poly_init(rem, MOD);
    nmod_poly_init(base, MOD);

    nmod_poly_set_coeff_ui(base, 1, 1); // base = x

    // rem = x^period mod poly
    nmod_poly_powmod_ui_binexp(rem, base, period, poly);

    // Must equal 1
    if (nmod_poly_degree(rem) != 0 || nmod_poly_get_coeff_ui(rem, 0) != 1) {
        nmod_poly_clear(rem); 
        nmod_poly_clear(base);
        return false;
    }

    // Check x^(period/p) != 1 mod poly for all prime factors p
    for (uint64_t p : prime_factors) {
        nmod_poly_powmod_ui_binexp(rem, base, period / p, poly);
        if (nmod_poly_degree(rem) == 0 && nmod_poly_get_coeff_ui(rem, 0) == 1) {
            nmod_poly_clear(rem); 
            nmod_poly_clear(base);
            return false;
        }
    }

    nmod_poly_clear(rem); 
    nmod_poly_clear(base);
    return true;
}

int main() {
    int n = 9; // Grid size

    long long total_candidates = 1;
    for (int i = 0; i < n; ++i) total_candidates *= 12;

    cout << "Checking n = " << n << " cells using FLINT + OpenMP...\n";

    long long primitive_count = 0;
    long long total_checked = 0;

    // Stores index-based primitive rule vectors
    vector<vector<int>> primitive_rule_vectors;

    auto start_time = chrono::high_resolution_clock::now();

    #pragma omp parallel reduction(+:primitive_count, total_checked)
    {
        nmod_poly_t p_prev, p_curr, p_next, term1, term2, x_minus_b;
        nmod_poly_init(p_prev, MOD);
        nmod_poly_init(p_curr, MOD);
        nmod_poly_init(p_next, MOD);
        nmod_poly_init(term1, MOD);
        nmod_poly_init(term2, MOD);
        nmod_poly_init(x_minus_b, MOD);

        #pragma omp for schedule(dynamic, 1000)
        for (long long idx = 0; idx < total_candidates; ++idx) {
            // Decode index to rule vector
            vector<int> arr_idx(n);
            long long temp = idx;
            for (int i = n - 1; i >= 0; --i) {
                arr_idx[i] = temp % 12;
                temp /= 12;
            }

            // Skip uniform rule vectors
            bool is_uniform = true;
            for (int i = 1; i < n; ++i) {
                if (arr_idx[i] != arr_idx[0]) {
                    is_uniform = false;
                    break;
                }
            }
            if (is_uniform) continue;

            total_checked++;

            // Compute Characteristic Polynomial via Tridiagonal Recurrence
            // P_0 = 1
            nmod_poly_zero(p_prev);
            nmod_poly_set_coeff_ui(p_prev, 0, 1);

            // P_1 = x - b_0
            nmod_poly_zero(p_curr);
            nmod_poly_set_coeff_ui(p_curr, 1, 1);
            nmod_poly_set_coeff_ui(p_curr, 0, (3 - Rules[arr_idx[0]].b) % 3);

            for (int i = 1; i < n; ++i) {
                uint64_t a_i = Rules[arr_idx[i]].a;
                uint64_t b_i = Rules[arr_idx[i]].b;
                uint64_t c_prev = Rules[arr_idx[i - 1]].c;

                // (x - b_i) * p_curr
                nmod_poly_zero(x_minus_b);
                nmod_poly_set_coeff_ui(x_minus_b, 1, 1);
                nmod_poly_set_coeff_ui(x_minus_b, 0, (3 - b_i) % 3);
                nmod_poly_mul(term1, x_minus_b, p_curr);

                // (a_i * c_prev) * p_prev
                uint64_t coeff = (a_i * c_prev) % MOD;
                nmod_poly_scalar_mul_nmod(term2, p_prev, coeff);

                // p_next = term1 - term2
                nmod_poly_sub(p_next, term1, term2);

                nmod_poly_set(p_prev, p_curr);
                nmod_poly_set(p_curr, p_next);
            }

            // Test if p_curr is primitive
            if (check_primitive_flint(p_curr, n)) {
                primitive_count++;

                #pragma omp critical
                {
                    primitive_rule_vectors.push_back(arr_idx);
                }
            }
        }

        nmod_poly_clear(p_prev);
        nmod_poly_clear(p_curr);
        nmod_poly_clear(p_next);
        nmod_poly_clear(term1);
        nmod_poly_clear(term2);
        nmod_poly_clear(x_minus_b);
    }

    auto end_time = chrono::high_resolution_clock::now();
    double duration = chrono::duration<double>(end_time - start_time).count();

    // Export rule vectors with explicit (a, b, c) tuples
    ofstream outfile("primitive_rules9.txt");
    if (outfile.is_open()) {
        outfile << "Primitive Rule Vectors\n";
        outfile << "============================================================\n\n";

        for (const auto& vec : primitive_rule_vectors) {
            outfile << "[";
            for (size_t i = 0; i < vec.size(); ++i) {
                Rule r = Rules[vec[i]];
                outfile << "(" << r.a << ", " << r.b << ", " << r.c << ")";
                if (i + 1 < vec.size()) {
                    outfile << ", ";
                }
            }
            outfile << "]\n";
        }
        outfile.close();
        cout << "Successfully saved primitive rule vectors in tuple format to 'primitive_rules.txt'\n";
    } else {
        cerr << "Error: Unable to open file for writing!\n";
    }

    cout << "Total Checked    : " << total_checked << endl;
    cout << "Primitive Found  : " << primitive_count << endl;
    cout << "Execution Time   : " << duration << " seconds" << endl;

    return 0;
}