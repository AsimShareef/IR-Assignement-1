#ifndef PREPROCESSING_H
#define PREPROCESSING_H

#include <string>
#include <vector>
#include <unordered_set>

void load_stopwords(const std::string& filename, std::unordered_set<std::string>& stopwords);
std::vector<std::string> tokenize(const std::string& document_text);
std::vector<std::string> normalize(const std::vector<std::string>& tokens);
std::vector<std::string> remove_stop_words(const std::vector<std::string>& tokens, const std::unordered_set<std::string>& stopwords);
std::vector<std::string> stem_tokens(const std::vector<std::string>& tokens);
void preprocess_program(const std::string& input_file, const std::string& output_file, const std::string& stopwords_file);

#endif