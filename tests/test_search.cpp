#include "InvertedIndex.h"
#include "SearchServer.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <cmath>

// Функция для сравнения результатов поиска
bool CompareResults(const std::vector<RelativeIndex>& expected, 
                   const std::vector<RelativeIndex>& actual) {
    if (expected.size() != actual.size()) {
        return false;
    }
    
    for (size_t i = 0; i < expected.size(); ++i) {
        if (expected[i].doc_id != actual[i].doc_id) {
            return false;
        }
        if (std::abs(expected[i].rank - actual[i].rank) > 0.001f) {
            return false;
        }
    }
    
    return true;
}

// ========== ТЕСТ 1 ==========
void TestInvertedIndexBasic() {
    std::cout << "Running TestInvertedIndexBasic..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "london is the capital of great britain",
        "paris is the capital of france",
        "berlin is the capital of germany",
        "rome is the capital of italy",
        "madrid is the capital of spain"
    };
    
    idx.UpdateDocumentBase(docs);
    
    assert(idx.GetDocumentCount() == 5);
    
    auto word_count = idx.GetWordCount("capital");
    assert(word_count.size() == 5);
    
    word_count = idx.GetWordCount("london");
    assert(word_count.size() == 1);
    assert(word_count[0].first == 0);
    assert(word_count[0].second == 1);
    
    word_count = idx.GetWordCount("moscow");
    assert(word_count.empty());
    
    std::cout << "TestInvertedIndexBasic PASSED" << std::endl;
}

// ========== ТЕСТ 2 ==========
void TestInvertedIndexWordFrequency() {
    std::cout << "Running TestInvertedIndexWordFrequency..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "milk milk milk milk water water",
        "milk water water",
        "milk milk water water water water water",
        "americano cappuccino"
    };
    
    idx.UpdateDocumentBase(docs);
    
    auto word_count = idx.GetWordCount("milk");
    assert(word_count.size() == 3);
    assert(word_count[0].first == 0);
    assert(word_count[0].second == 4);
    assert(word_count[1].first == 1);
    assert(word_count[1].second == 1);
    assert(word_count[2].first == 2);
    assert(word_count[2].second == 2);
    
    word_count = idx.GetWordCount("water");
    assert(word_count.size() == 3);
    
    std::cout << "TestInvertedIndexWordFrequency PASSED" << std::endl;
}

// ========== ТЕСТ 3 ==========
void TestSearchServerSimple() {
    std::cout << "Running TestSearchServerSimple..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "milk milk milk milk water water",
        "milk water water",
        "milk milk water water water water water",
        "americano cappuccino"
    };
    
    idx.UpdateDocumentBase(docs);
    
    SearchServer srv(idx);
    srv.SetMaxResponses(5);
    
    std::vector<std::string> queries = {"milk water", "sugar"};
    
    auto result = srv.search(queries);
    
    assert(result[0].size() == 3);
    assert(result[0][0].rank == 1.0f);
    assert(result[1].empty());
    
    std::cout << "TestSearchServerSimple PASSED" << std::endl;
}

// ========== ТЕСТ 4 ==========
void TestSearchServerRelevance() {
    std::cout << "Running TestSearchServerRelevance..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "london is the capital of great britain",
        "the weather in london is rainy",
        "london bridge is falling down",
        "paris is beautiful"
    };
    
    idx.UpdateDocumentBase(docs);
    
    SearchServer srv(idx);
    srv.SetMaxResponses(5);
    
    std::vector<std::string> queries = {"london"};
    
    auto result = srv.search(queries);
    
    assert(result[0].size() == 3);
    for (const auto& rel : result[0]) {
        assert(rel.rank == 1.0f);
    }
    
    std::cout << "TestSearchServerRelevance PASSED" << std::endl;
}

// ========== ТЕСТ 5 ==========
void TestSearchServerMaxResponses() {
    std::cout << "Running TestSearchServerMaxResponses..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "one two three",
        "one two",
        "one three",
        "one",
        "two three",
        "three"
    };
    
    idx.UpdateDocumentBase(docs);
    
    SearchServer srv(idx);
    srv.SetMaxResponses(3);
    
    std::vector<std::string> queries = {"one two three"};
    
    auto result = srv.search(queries);
    
    assert(result[0].size() <= 3);
    
    std::cout << "TestSearchServerMaxResponses PASSED" << std::endl;
}

// ========== ТЕСТ 6 ==========
void TestSearchServerMultipleQueries() {
    std::cout << "Running TestSearchServerMultipleQueries..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "cats and dogs are friends",
        "cats like to sleep",
        "dogs like to play",
        "birds can fly"
    };
    
    idx.UpdateDocumentBase(docs);
    
    SearchServer srv(idx);
    srv.SetMaxResponses(5);
    
    std::vector<std::string> queries = {
        "cats",
        "dogs", 
        "birds",
        "cats dogs",
        "fish"
    };
    
    auto result = srv.search(queries);
    
    assert(result[0].size() == 2);
    assert(result[1].size() == 2);
    assert(result[2].size() == 1);
    assert(result[3].size() == 3);
    assert(result[4].empty());
    
    std::cout << "TestSearchServerMultipleQueries PASSED" << std::endl;
}

// ========== ТЕСТ 7 ==========
void TestCaseInsensitive() {
    std::cout << "Running TestCaseInsensitive..." << std::endl;
    
    InvertedIndex idx;
    std::vector<std::string> docs = {
        "London is the capital",
        "MOSCOW is the capital",
        "Paris IS THE CAPITAL"
    };
    
    idx.UpdateDocumentBase(docs);
    
    auto word_count_lower = idx.GetWordCount("london");
    auto word_count_upper = idx.GetWordCount("LONDON");
    auto word_count_mixed = idx.GetWordCount("LoNdOn");
    
    assert(word_count_lower.size() == 1);
    assert(word_count_upper.size() == 1);
    assert(word_count_mixed.size() == 1);
    
    std::cout << "TestCaseInsensitive PASSED" << std::endl;
}

// ========== MAIN ==========
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Running SearchEngine Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    try {
        TestInvertedIndexBasic();
        TestInvertedIndexWordFrequency();
        TestSearchServerSimple();
        TestSearchServerRelevance();
        TestSearchServerMaxResponses();
        TestSearchServerMultipleQueries();
        TestCaseInsensitive();
        
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "All tests PASSED successfully!" << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}
