#pragma once

#include <string>
#include <vector>
#include <map>

class InvertedIndex {
public:
    InvertedIndex() = default;

    void UpdateDocumentBase(const std::vector<std::string>& input_docs);

    std::vector<std::pair<size_t, size_t>> GetWordCount(const std::string& word);

    size_t GetDocumentCount() const { return docs.size(); }

private:
    std::vector<std::string> docs;
    std::map<std::string, std::vector<std::pair<size_t, size_t>>> freq_dictionary;

    std::vector<std::string> SplitIntoWords(const std::string& text);
    std::string ToLower(const std::string& word);
};
