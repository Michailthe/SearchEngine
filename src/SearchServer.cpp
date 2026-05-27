#include "SearchServer.h"
#include <sstream>
#include <algorithm>
#include <cctype>

std::string SearchServer::ToLower(const std::string& word) {
    std::string result = word;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::vector<std::string> SearchServer::SplitIntoWords(const std::string& text) {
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

std::map<size_t, size_t> SearchServer::CalculateAbsoluteRelevance(const std::vector<std::string>& query_words) {
    std::map<size_t, size_t> absolute_relevance;

    for (const auto& word : query_words) {
        auto word_count = index.GetWordCount(word);
        for (const auto& [doc_id, count] : word_count) {
            absolute_relevance[doc_id] += count;
        }
    }

    return absolute_relevance;
}

std::vector<RelativeIndex> SearchServer::CalculateRelativeRelevance(const std::map<size_t, size_t>& absolute_relevance) {
    std::vector<RelativeIndex> relative_relevance;

    if (absolute_relevance.empty()) {
        return relative_relevance;
    }

    size_t max_absolute = 0;
    for (const auto& [_, rel] : absolute_relevance) {
        if (rel > max_absolute) max_absolute = rel;
    }

    for (const auto& [doc_id, relevance] : absolute_relevance) {
        relative_relevance.push_back({doc_id, static_cast<float>(relevance) / max_absolute});
    }

    std::sort(relative_relevance.begin(), relative_relevance.end(),
              [](const RelativeIndex& a, const RelativeIndex& b) {
                  if (a.rank != b.rank) return a.rank > b.rank;
                  return a.doc_id < b.doc_id;
              });

    if (relative_relevance.size() > max_responses) {
        relative_relevance.resize(max_responses);
    }

    return relative_relevance;
}

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input) {
    std::vector<std::vector<RelativeIndex>> results;

    for (const auto& query : queries_input) {
        auto query_words = SplitIntoWords(query);
        if (query_words.empty()) {
            results.push_back({});
            continue;
        }

        auto absolute_relevance = CalculateAbsoluteRelevance(query_words);
        auto relative_relevance = CalculateRelativeRelevance(absolute_relevance);
        results.push_back(relative_relevance);
    }

    return results;
}
