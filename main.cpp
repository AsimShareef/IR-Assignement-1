#include <iostream>
#include <fstream>
#include "preprocessing.h"
#include "indexing.h"
#include "search.h"

using namespace std;

int main() {
    string group = "team77"; 
    string raw_file = "cran.all.1400";
    string processed_file = group + "_processed.all";
    string index_file = group + "_cran.index";
    string search_results = group + "_search_results.txt";

    cout << "1. Starting Preprocessing..." << endl;
    preprocess_program(raw_file, processed_file, "stopwords.txt");

    cout << "2. Building Inverted Index..." << endl;
    create_index(processed_file, index_file);

    cout << "3. Executing Boolean Searches..." << endl;
    // Clear previous results
    ofstream clear_file(search_results);
    clear_file.close();

    boolean_search("aerodynamic AND experimental", index_file, search_results);
    boolean_search("boundary OR layer", index_file, search_results);
    boolean_search("slipstream AND flow", index_file, search_results);

    cout << "Pipeline complete. Output written to: " << search_results << endl;
    return 0;
}