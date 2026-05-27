#include "InvertedIndex.h"
#include "SearchServer.h"
#include "ConverterJSON.h"
#include <iostream>

int main() {
    ConverterJSON converter;

    std::cout << "========================================" << std::endl;
    std::cout << converter.GetApplicationName() << " v" << converter.GetApplicationVersion() << std::endl;
    std::cout << "========================================" << std::endl;

    std::cout << "\nLoading documents..." << std::endl;
    auto documents = converter.GetTextDocuments();
    if (documents.empty() || (documents.size() == 1 && documents[0].empty())) {
        std::cerr << "Error: No documents found!" << std::endl;
        return 1;
    }
    std::cout << "Loaded " << documents.size() << " document(s)." << std::endl;

    std::cout << "\nBuilding inverted index..." << std::endl;
    InvertedIndex index;
    index.UpdateDocumentBase(documents);
    std::cout << "Index built successfully." << std::endl;

    SearchServer server(index);
    server.SetMaxResponses(converter.GetResponsesLimit());

    std::cout << "\nLoading requests..." << std::endl;
    auto requests = converter.GetRequests();
    if (requests.empty()) {
        std::cerr << "Warning: No requests found!" << std::endl;
        return 1;
    }
    std::cout << "Loaded " << requests.size() << " request(s)." << std::endl;

    std::cout << "\nProcessing..." << std::endl;
    auto results = server.search(requests);

    std::cout << "\nResults:" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    for (size_t i = 0; i < requests.size(); ++i) {
        std::cout << "Request " << (i + 1) << ": \"" << requests[i] << "\"" << std::endl;
        if (results[i].empty()) {
            std::cout << "  No results." << std::endl;
        } else {
            for (size_t j = 0; j < results[i].size(); ++j) {
                std::cout << "  " << (j + 1) << ". Doc " << results[i][j].doc_id
                         << " (rank " << results[i][j].rank << ")" << std::endl;
            }
        }
    }

    converter.putAnswers(results);
    std::cout << "\nDone!" << std::endl;
    return 0;
}
