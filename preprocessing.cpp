#include "preprocessing.h"
#include "porter.h"
#include <fstream>
#include <sstream>
#include <cctype>
#include <algorithm>

using namespace std;

void load_stopwords(const string& filename, unordered_set<string>& stopwords) {
    ifstream file(filename);
    string word;
    while (file >> word) stopwords.insert(word); 
}

// i. Tokenization[cite: 1]
vector<string> tokenize(const string& document_text) {
    vector<string> tokens;
    stringstream ss(document_text); // Safely handles arbitrary whitespaces
    string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

// iv. Normalization[cite: 1]
vector<string> normalize(const vector<string>& tokens) {
    vector<string> normalized;
    for (string t : tokens) {
        string clean = "";
        for (char c : t) {
            if (isalnum(c)) clean += tolower(c);
        }
        if (!clean.empty()) normalized.push_back(clean);
    }
    return normalized;
}

// iii. Stop word removal[cite: 1]
vector<string> remove_stop_words(const vector<string>& tokens, const unordered_set<string>& stopwords) {
    vector<string> filtered;
    for (const string& t : tokens) {
        if (stopwords.find(t) == stopwords.end()) {
            filtered.push_back(t);
        }
    }
    return filtered;
}

// ii. Stemming[cite: 1]
vector<string> stem_tokens(const vector<string>& tokens) {
    vector<string> stemmed;
    for (const string& t : tokens) {
        vector<char> buffer(t.begin(), t.end());
        int new_end = stem(buffer.data(), 0, buffer.size() - 1);
        stemmed.push_back(string(buffer.data(), new_end + 1));
    }
    return stemmed;
}

// Master Preprocessing Integration[cite: 1]
void preprocess_program(const string& input_file, const string& output_file, const string& stopwords_file) {
    unordered_set<string> stopwords;
    load_stopwords(stopwords_file, stopwords);

    ifstream infile(input_file);
    ofstream outfile(output_file);
    
    string line, token;
    int current_doc_id = 0;
    bool in_target_field = false;
    string document_buffer = "";

    auto process_and_write_buffer = [&]() {
        if (document_buffer.empty()) return;
        vector<string> tokens = tokenize(document_buffer);
        tokens = normalize(tokens);
        tokens = remove_stop_words(tokens, stopwords);
        tokens = stem_tokens(tokens);
        
        if (!tokens.empty()) outfile << ".S ";
        for (const string& t : tokens) outfile << t << " ";
        if (!tokens.empty()) outfile << "\n";
        document_buffer.clear();
    };

    while (getline(infile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        ss >> token;

        if (token == ".I") {
            process_and_write_buffer();
            ss >> current_doc_id;
            outfile << ".I " << current_doc_id << "\n";
            in_target_field = false;
        } else if (token == ".T" || token == ".W") {
            in_target_field = true;
        } else if (token == ".A" || token == ".B") {
            in_target_field = false;
        } else if (in_target_field) {
            document_buffer += line + " ";
        }
    }
    process_and_write_buffer(); // Process final document

    infile.close();
    outfile.close();
}