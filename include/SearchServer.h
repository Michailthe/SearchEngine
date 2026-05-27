#pragma once

#include "InvertedIndex.h"
#include <string>
#include <vector>
#include <map>

struct RelativeIndex {
    size_t doc_id;
    float rank;

    bool operator==(const RelativeIndex& other) const {
        return (doc_id == other.doc_id && rank == other.rank);
    }
};

class SearchServer {
public:
    SearchServer(InvertedIndex& idx) : index(idx) {}

    std::vector<std::vector<RelativeIndex>> search(const std::vector<std::string>& queries_input);

    void SetMaxResponses(size_t max) { max_responses = max; }

private:
    InvertedIndex& index;
    size_t max_responses = 5;

    std::map<size_t, size_t> CalculateAbsoluteRelevance(const std::vector<std::string>& query_words);
    std::vector<RelativeIndex> CalculateRelativeRelevance(const std::map<size_t, size_t>& absolute_relevance);
    std::vector<std::string> SplitIntoWords(const std::string& text);
    std::string ToLower(const std::string& word);
};
