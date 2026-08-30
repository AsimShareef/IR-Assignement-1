**Group Information**
* Shaik Asim Shareef
* Dasari Pardha Saradhi
* Yernagula Lavanya Vani
* M Lekhya Reddy
* Varanasi Thania Joshi

**Methodology**
* **Preprocessing:** The `cran.all.1400` file is parsed line-by-line to extract the title and abstract fields. To ensure robust tokenization and prevent parsing failures when irregular whitespaces are involved, `std::stringstream` is utilized for all text extraction. Tokens are normalized by stripping non-alphanumeric characters and converting to lowercase. Stop words are filtered in $O(1)$ time using an `std::unordered_set` loaded from `stopwords.txt`. Finally, valid tokens are reduced to their morphological roots using the standard C Porter Stemmer algorithm. The output is cleanly formatted with `.I` and `.S` tags in `team77_processed.all`.
* **Indexing:** The inverted index is constructed using a `std::map<std::string, std::set<int>>`. This data structure natively enforces the assignment requirements: the map keys (tokens) automatically sort in lexicographical order, while the set values (document IDs) automatically sort in ascending numerical order without duplicates. The first line of `team77_cran.index` correctly logs the total vocabulary size and maximum document ID.
* **Boolean Search:** Queries are tokenized, normalized, and stemmed using the identical pipeline applied to the corpus. Standard library algorithms (`std::set_intersection` for AND, `std::set_union` for OR) execute the boolean logic in linear time by iterating through the pre-sorted postings lists. Results are appended to `team77_search_results.txt`.

**Program Listing & File Structure**
* `main.cpp`: Orchestrates the pipeline and runs test queries.
* `preprocessing.h` & `preprocessing.cpp`: Handles tokenization, normalization, stop word removal, and stemming.
* `indexing.h` & `indexing.cpp`: Generates the inverted index and postings lists.
* `search.h` & `search.cpp`: Evaluates AND/OR queries against the index.
* `porter.h` & `porter.c`: External C-based Porter Stemmer implementation.
* `Makefile`: Automates compilation and execution.

**Compilation and Execution**
* Place all source files, `cran.all.1400`, and `stopwords.txt` in the same directory.
* Compile the project by running `make` in the terminal.
* Execute the pipeline by running `make run`.
* Clean compiled objects and generated files by running `make clean`.
