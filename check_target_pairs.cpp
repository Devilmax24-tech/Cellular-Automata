#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <set>
#include <map>
#include <algorithm>

using namespace std;

// Rule representation (a, b, c)
struct Rule {
    int a, b, c;

    bool operator<(const Rule& other) const {
        if (a != other.a) return a < other.a;
        if (b != other.b) return b < other.b;
        return c < other.c;
    }

    bool operator==(const Rule& other) const {
        return a == other.a && b == other.b && c == other.c;
    }
};

using RulePair = pair<Rule, Rule>;

// Helper to normalize pair order so (R1, R2) == (R2, R1)
RulePair make_sorted_pair(Rule r1, Rule r2) {
    return (r1 < r2) ? make_pair(r1, r2) : make_pair(r2, r1);
}

// Format Rule as string
string rule_to_string(const Rule& r) {
    return "(" + to_string(r.a) + ", " + to_string(r.b) + ", " + to_string(r.c) + ")";
}

// Format Pair as string
string pair_to_string(const RulePair& p) {
    return "[" + rule_to_string(p.first) + ", " + rule_to_string(p.second) + "]";
}

int main() {
    string input_filename = "two_rule_primitive_vectors13.txt";
    string output_filename = "target_pairs_result13.txt";

    ifstream infile(input_filename);
    if (!infile.is_open()) {
        cerr << "Error: Could not open '" << input_filename << "'!\n";
        cerr << "Make sure your analyze_pairs program ran successfully first.\n";
        return 1;
    }

    // Define the 4 target pairs to check
    vector<RulePair> target_pairs = {
        make_sorted_pair({1, 2, 2}, {2, 0, 1}),
        make_sorted_pair({1, 0, 2}, {2, 2, 1}),
        make_sorted_pair({1, 1, 2}, {2, 0, 1}),
        make_sorted_pair({1, 0, 2}, {2, 1, 1})
        // make_sorted_pair({1, 0, 2}, {2, 1, 1}),
        // make_sorted_pair({2, 0, 2}, {2, 2, 2})
    };

    // Store found vectors for target pairs: <Pair, List of Vector Strings>
    map<RulePair, vector<string>> target_results;
    for (const auto& tp : target_pairs) {
        target_results[tp] = vector<string>();
    }

    string line;
    RulePair current_pair;
    bool parsing_target_pair = false;

    // Read through two_rule_primitive_vectors.txt
    while (getline(infile, line)) {
        if (line.empty() || line.rfind("Primitive", 0) == 0 || line[0] == '=') {
            continue;
        }

        // Detect Pair header line: e.g., Pair : [(1, 2, 2), (2, 0, 1)]
        if (line.rfind("Pair :", 0) == 0) {
            parsing_target_pair = false;

            // Extract rules from header line
            size_t pos1 = line.find('(');
            size_t pos2 = line.find(')', pos1);
            size_t pos3 = line.find('(', pos2);
            size_t pos4 = line.find(')', pos3);

            if (pos1 != string::npos && pos2 != string::npos && 
                pos3 != string::npos && pos4 != string::npos) {

                string r1_str = line.substr(pos1 + 1, pos2 - pos1 - 1);
                string r2_str = line.substr(pos3 + 1, pos4 - pos3 - 1);

                stringstream ss1(r1_str), ss2(r2_str);
                string sa, sb, sc;

                Rule r1, r2;
                getline(ss1, sa, ','); getline(ss1, sb, ','); getline(ss1, sc, ',');
                r1 = {stoi(sa), stoi(sb), stoi(sc)};

                getline(ss2, sa, ','); getline(ss2, sb, ','); getline(ss2, sc, ',');
                r2 = {stoi(sa), stoi(sb), stoi(sc)};

                RulePair parsed_pair = make_sorted_pair(r1, r2);

                // Check if this parsed pair matches any of our 4 target pairs
                for (const auto& tp : target_pairs) {
                    if (parsed_pair == tp) {
                        current_pair = parsed_pair;
                        parsing_target_pair = true;
                        break;
                    }
                }
            }
            continue;
        }

        // If we are currently inside one of the target pair sections, save its vectors
        if (parsing_target_pair && line[0] == '[') {
            target_results[current_pair].push_back(line);
        }
    }
    infile.close();

    // Output and save results
    ofstream outfile(output_filename);
    
    stringstream ss_out;
    ss_out << "============================================================\n";
    ss_out << "TARGET 2-RULE PAIRS CHECK FOR n = 7\n";
    ss_out << "============================================================\n\n";

    for (size_t i = 0; i < target_pairs.size(); ++i) {
        RulePair tp = target_pairs[i];
        const auto& vectors = target_results[tp];

        ss_out << "Target Pair " << (i + 1) << " : " << pair_to_string(tp) << "\n";
        ss_out << "Frequency     : " << vectors.size() << "\n";
        ss_out << "Status        : " << (vectors.empty() ? "NO primitive vectors generated" : "GENERATED primitive vectors") << "\n";
        ss_out << "------------------------------------------------------------\n";

        if (!vectors.empty()) {
            for (size_t j = 0; j < vectors.size(); ++j) {
                ss_out << "  " << (j + 1) << ". " << vectors[j] << "\n";
            }
        } else {
            ss_out << "  (No vectors found for this pair in two_rule_primitive_vectors.txt)\n";
        }
        ss_out << "\n";
    }

    ss_out << "============================================================\n";

    // Print to Console
    cout << ss_out.str();

    // Write to File
    if (outfile.is_open()) {
        outfile << ss_out.str();
        outfile.close();
        cout << "Results successfully saved to '" << output_filename << "'\n";
    }

    return 0;
}
