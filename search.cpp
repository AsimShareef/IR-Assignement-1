#include "search.h"
#include "preprocessing.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

// Parses the pre-built index file into memory[cite: 1]
map<string, vector<int>> load_index(const string& index_file) {
    map<string, vector<int>> inverted_index;
    ifstream infile(index_file);
    string line, token;
    
    getline(infile, line); // Skip the header row (vocab_size, max_doc_id)

    while (getline(infile, line)) {
        stringstream ss(line);
        string term, postings_str;
        ss >> term >> postings_str;
        
        stringstream ps(postings_str);
        string doc_id;
        while (getline(ps, doc_id, ',')) {
            inverted_index[term].push_back(stoi(doc_id));
        }
    }
    return inverted_index;
}

// Boolean Search[cite: 1]
void boolean_search(const string& query, const string& index_file, const string& output_file) {
    map<string, vector<int>> inverted_index = load_index(index_file);
    ofstream results_file(output_file, ios::app); // Append mode for multiple queries

    vector<string> query_tokens = tokenize(query);
    if (query_tokens.size() < 3) return;

    string w1 = query_tokens[0];
    string op = query_tokens[1];
    string w2 = query_tokens[2];

    // Stem and normalize query terms[cite: 1]
    w1 = stem_tokens(normalize({w1}))[0];
    w2 = stem_tokens(normalize({w2}))[0];

    vector<int> results;
    vector<int> empty_list;
    const vector<int>& list1 = inverted_index.count(w1) ? inverted_index[w1] : empty_list;
    const vector<int>& list2 = inverted_index.count(w2) ? inverted_index[w2] : empty_list;

    // $O(N+M)$ Two-pointer algorithm for optimal efficiency[cite: 1]
    if (op == "AND") {
        set_intersection(list1.begin(), list1.end(),
                         list2.begin(), list2.end(),
                         back_inserter(results));
    } else if (op == "OR") {
        set_union(list1.begin(), list1.end(),
                  list2.begin(), list2.end(),
                  back_inserter(results));
    }

    results_file << "Query: " << query << "\nMatched DocIDs: ";
    for (int id : results) results_file << id << " ";
    results_file << "\n\n";
    results_file.close();
}