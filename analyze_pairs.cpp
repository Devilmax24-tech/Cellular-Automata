#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

// Representation of a Rule (a, b, c)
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

// Parse a vector line formatted as: [(1, 0, 1), (1, 0, 1), (1, 1, 1), (2, 0, 1)]
vector<Rule> parse_rule_vector_line(const string& line) {
    vector<Rule> vec;
    size_t pos = 0;

    while ((pos = line.find('(', pos)) != string::npos) {
        size_t close_pos = line.find(')', pos);
        if (close_pos == string::npos) break;

        string tuple_str = line.substr(pos + 1, close_pos - pos - 1);
        stringstream ss(tuple_str);
        string sa, sb, sc;

        if (getline(ss, sa, ',') && getline(ss, sb, ',') && getline(ss, sc, ',')) {
            Rule r;
            r.a = stoi(sa);
            r.b = stoi(sb);
            r.c = stoi(sc);
            vec.push_back(r);
        }
        pos = close_pos + 1;
    }
    return vec;
}

int main() {
    string input_filename = "primitive_rules13.txt";
    string output_filename = "two_rule_primitive_vectors13.txt";

    ifstream infile(input_filename);
    if (!infile.is_open()) {
        cerr << "Error: Could not open input file '" << input_filename << "'!\n";
        cerr << "Please make sure 'primitive_rules13.txt' exists in the current directory.\n";
        return 1;
    }

    cout << "Reading primitive rule vectors from '" << input_filename << "'...\n";

    vector<vector<Rule>> primitive_vectors;
    string line;

    while (getline(infile, line)) {
        // Skip header lines and empty lines
        if (line.empty() || line[0] == '#' || line[0] == '=' || line.rfind("Primitive", 0) == 0) {
            continue;
        }

        vector<Rule> rule_vec = parse_rule_vector_line(line);
        if (!rule_vec.empty()) {
            primitive_vectors.push_back(rule_vec);
        }
    }
    infile.close();

    cout << "Total Primitive Rule Vectors Loaded: " << primitive_vectors.size() << endl;

    // Group vectors composed of EXACTLY TWO DISTINCT RULES
    map<RulePair, vector<vector<Rule>>> pair_groups;

    for (const auto& vec : primitive_vectors) {
        set<Rule> unique_rules(vec.begin(), vec.end());

        if (unique_rules.size() == 2) {
            auto it = unique_rules.begin();
            Rule r1 = *it;
            it++;
            Rule r2 = *it;

            RulePair pair_key = (r1 < r2) ? make_pair(r1, r2) : make_pair(r2, r1);
            pair_groups[pair_key].push_back(vec);
        }
    }

    // Sort pairs by frequency (highest count first)
    vector<pair<RulePair, vector<vector<Rule>>>> sorted_pairs(pair_groups.begin(), pair_groups.end());
    sort(sorted_pairs.begin(), sorted_pairs.end(), [](const auto& a, const auto& b) {
        return a.second.size() > b.second.size();
    });

    // Write output to text file and display on screen
    ofstream outfile(output_filename);
    if (!outfile.is_open()) {
        cerr << "Error: Could not open output file '" << output_filename << "' for writing!\n";
        return 1;
    }

    outfile << "Primitive Rule Vectors Generated Using Exactly Two Rules\n";
    outfile << "============================================================\n\n";

    cout << "\n============================================================\n";
    cout << "Pairs Generated Using Exactly Two Rules\n";
    cout << "============================================================\n";

    // Track frequency distribution: <Frequency, Count of Pairs with this Frequency>
    map<size_t, int> frequency_distribution;
    size_t total_two_rule_vectors = 0;

    for (const auto& item : sorted_pairs) {
        Rule r1 = item.first.first;
        Rule r2 = item.first.second;
        const auto& vectors = item.second;

        size_t freq = vectors.size();
        frequency_distribution[freq]++;
        total_two_rule_vectors += freq;

        cout << "\nPair : [(" << r1.a << ", " << r1.b << ", " << r1.c << "), (" 
             << r2.a << ", " << r2.b << ", " << r2.c << ")]\n";
        cout << "Frequency : " << freq << "\n";
        cout << "------------------------------------------------------------\n";

        outfile << "Pair : [(" << r1.a << ", " << r1.b << ", " << r1.c << "), (" 
                << r2.a << ", " << r2.b << ", " << r2.c << ")]\n";
        outfile << "Frequency : " << freq << "\n";

        for (size_t i = 0; i < vectors.size(); ++i) {
            string vec_str = "[";
            for (size_t j = 0; j < vectors[i].size(); ++j) {
                vec_str += "(" + to_string(vectors[i][j].a) + ", " +
                           to_string(vectors[i][j].b) + ", " +
                           to_string(vectors[i][j].c) + ")";
                if (j + 1 < vectors[i].size()) vec_str += ", ";
            }
            vec_str += "]";

            cout << i + 1 << ". " << vec_str << "\n";
            outfile << vec_str << "\n";
        }
        outfile << "\n";
    }

    // ==========================================================
    // FREQUENCY SUMMARY STATS
    // ==========================================================
    stringstream summary;
    summary << "\n============================================================\n";
    summary << "FREQUENCY DISTRIBUTION SUMMARY\n";
    summary << "============================================================\n";
    summary << "Total Unique 2-Rule Pairs Found : " << sorted_pairs.size() << "\n";
    summary << "Total 2-Rule Primitive Vectors  : " << total_two_rule_vectors << "\n\n";
    summary << "Breakdown by Frequency:\n";
    summary << "------------------------------------------------------------\n";

    for (const auto& entry : frequency_distribution) {
        summary << "Pairs with Frequency = " << entry.first 
                << " : " << entry.second << " pair(s)\n";
    }
    summary << "============================================================\n";

    // Print to console and append to output file
    cout << summary.str();
    outfile << summary.str();

    outfile.close();
    cout << "\nResults successfully saved to '" << output_filename << "'\n";

    return 0;
}