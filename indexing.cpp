#include "indexing.h"
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

// Indexing[cite: 1]
void create_index(const string& processed_file, const string& index_file) {
    ifstream infile(processed_file);
    ofstream idxfile(index_file);
    
    map<string, set<int>> inverted_index;
    string line, token;
    int current_doc_id = 0;
    int max_doc_id = 0;

    while (getline(infile, line)) {
        stringstream ss(line);
        ss >> token;
        if (token == ".I") {
            ss >> current_doc_id;
            max_doc_id = max(max_doc_id, current_doc_id);
        } else if (token == ".S") {
            while (ss >> token) {
                inverted_index[token].insert(current_doc_id);
            }
        }
    }
    infile.close();

    // Write index in lexicographical order with comma-separated postings[cite: 1]
    idxfile << inverted_index.size() << ", " << max_doc_id << "\n";
    for (const auto& pair : inverted_index) {
        idxfile << pair.first << " ";
        auto it = pair.second.begin();
        while (it != pair.second.end()) {
            idxfile << *it;
            if (next(it) != pair.second.end()) idxfile << ",";
            ++it;
        }
        idxfile << "\n";
    }
    idxfile.close();
}