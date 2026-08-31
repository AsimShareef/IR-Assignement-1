# PA1: Information Retrieval Engine

**Group Information**
* Shaik Asim Shareef
* Varanasi Thania Joshi
* Yernagula Lavanya Vani
* M Lekhya Reddy
* Dasari Pardha Saradhi

**Methodology**
* **Preprocessing:** The `cran.all.1400` file is parsed line-by-line to extract the title and abstract fields. Tokenization is handled via `std::stringstream` to safely bypass irregular whitespaces. 
* **Normalization Strategy:** The normalization function treats all non-alphanumeric characters (like hyphens or punctuation) as word boundaries. Instead of silently stripping punctuation (which merges words like "steady-state" into "steadystate"), it splits hyphenated terms into separate, valid tokens ("steady" and "state"). All characters are converted to lowercase.
* **Stop Word Removal:** Stop words are filtered in $O(1)$ time using an `std::unordered_set` loaded from `stopwords.txt`.
* **Stemming:** Valid tokens are reduced to their morphological roots using the standard C Porter Stemmer algorithm. The output is cleanly formatted with `.I` and `.S` tags in `team77_processed.all`.
* **Indexing:** The inverted index is constructed using a `std::map<std::string, std::set<int>>`. This natively enforces lexicographical sorting for terms and ascending numerical sorting for document IDs without duplicates. The first line of `team77_cran.index` logs the total vocabulary size and maximum document ID.
* **Efficient Boolean Search:** Queries are tokenized, normalized, and stemmed using the exact preprocessing pipeline. The search algorithm achieves optimal $O(N+M)$ time complexity by leveraging the pre-sorted nature of the postings lists. It uses two-pointer standard library algorithms (`std::set_intersection` for AND queries, `std::set_union` for OR queries) to traverse the lists linearly, avoiding nested loops. Results are appended to `team77_search_results.txt`.

**Program Listing & File Structure**
* `main.cpp`: Orchestrates the pipeline and runs the interactive search interface.
* `preprocessing.h` & `preprocessing.cpp`: Handles tokenization, normalization, stop word removal, and stemming.
* `indexing.h` & `indexing.cpp`: Generates the inverted index and postings lists.
* `search.h` & `search.cpp`: Evaluates AND/OR queries against the index.
* `porter.h` & `porter.c`: External C-based Porter Stemmer implementation.
* `Makefile`: Automates compilation and execution.

**Compilation and Testing Instructions**
1. Place all source files, `cran.all.1400`, and `stopwords.txt` in the same directory.
2. Compile the project by running `make` in the terminal.
3. Execute the pipeline by running `make run`.
4. **Manual Input:** The program runs an interactive terminal loop. When prompted, type a Boolean query exactly in the format `word1 AND word2` or `word1 OR word2` and press Enter. The `std::getline` function safely captures the entire input string, preventing the failures that occur when whitespaces are improperly parsed. Type `exit` to terminate the program.
5. Clean compiled objects and generated files by running `make clean`.
