**Group Information**
* Asim
* M Lekhya Reddy
* V Thania Joshi

**Methodology**
* **Preprocessing:** The `cran.all` file is parsed line-by-line to extract the title and abstract fields[cite: 1, 3]. To ensure robust tokenization and prevent parsing failures when irregular whitespaces are involved, `std::stringstream` is utilized for all text extraction. Tokens are normalized by stripping non-alphanumeric characters and converting to lowercase[cite: 1]. Stop words are filtered in $O(1)$ time using an `std::unordered_set` loaded from `stopwords.txt`[cite: 1, 2]. Finally, valid tokens are reduced to their morphological roots using the standard C Porter Stemmer algorithm[cite: 1]. The output is cleanly formatted with `.I` and `.S` tags in `Asim_Lekhya_Thania_processed.all`[cite: 1].
* **Indexing:** The inverted index is constructed using a `std::map<std::string, std::set<int>>`. This data structure natively enforces the assignment requirements: the map keys (tokens) automatically sort in lexicographical order, while the set values (document IDs) automatically sort in ascending numerical order without duplicates[cite: 1]. The first line of `Asim_Lekhya_Thania_cran.index` correctly logs the total vocabulary size and maximum document ID[cite: 1].
* **Boolean Search:** Queries are tokenized, normalized, and stemmed using the identical pipeline applied to the corpus[cite: 1]. Standard library algorithms (`std::set_intersection` for AND, `std::set_union` for OR) execute the boolean logic in linear time by iterating through the pre-sorted postings lists[cite: 1]. Results are appended to `Asim_Lekhya_Thania_search_results.txt`[cite: 1].

**Program Listing & File Structure**
* `main.cpp`: Orchestrates the pipeline and runs test queries[cite: 1].
* `preprocessing.h` & `preprocessing.cpp`: Handles tokenization, normalization, stop word removal, and stemming[cite: 1].
* `indexing.h` & `indexing.cpp`: Generates the inverted index and postings lists[cite: 1].
* `search.h` & `search.cpp`: Evaluates AND/OR queries against the index[cite: 1].
* `porter.h` & `porter.c`: External C-based Porter Stemmer implementation[cite: 1].
* `Makefile`: Automates compilation and execution.

**Compilation and Execution**
* Place all source files, `cran.all`, and `stopwords.txt` in the same directory[cite: 1, 2, 3].
* Compile the project by running `make` in the terminal.
* Execute the pipeline by running `make run`.
* Clean compiled objects and generated files by running `make clean`.