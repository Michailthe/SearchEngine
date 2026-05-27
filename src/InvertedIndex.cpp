#include "InvertedIndex.h"
#include <sstream>
#include <algorithm>
#include <cctype>

std::string InvertedIndex::ToLower(const std::string& word) {
    std::string result = word;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::vector<std::string> InvertedIndex::SplitIntoWords(const std::string& text) {
    std::vector<std::string> words;
    std::string current_word;

    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch)) || std::isdigit(static_cast<unsigned char>(ch))) {
            current_word += ch;
        } else if (!current_word.empty()) {
            words.push_back(ToLower(current_word));
            current_word.clear();
        }
    }

    if (!current_word.empty()) {
        words.push_back(ToLower(current_word));
    }

    return words;
}

void InvertedIndex::UpdateDocumentBase(const std::vector<std::string>& input_docs) {
    docs = input_docs;
    freq_dictionary.clear();

    for (size_t doc_id = 0; doc_id < docs.size(); ++doc_id) {
        auto words = SplitIntoWords(docs[doc_id]);
        std::map<std::string, size_t> word_count;

        for (const auto& word : words) {
            word_count[word]++;
        }

        for (const auto& [word, count] : word_count) {
            freq_dictionary[word].push_back({doc_id, count});
        }
    }
}

std::vector<std::pair<size_t, size_t>> InvertedIndex::GetWordCount(const std::string& word) {
    std::string lower_word = ToLower(word);
    if (freq_dictionary.find(lower_word) != freq_dictionary.end()) {
        return freq_dictionary[lower_word];
    }
    return {};
}
