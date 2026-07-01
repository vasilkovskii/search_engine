#include "../include/ConverterJSON.h"
#include "../include/InvertedIndex.h"
#include "../include/SearchServer.h"
#include <vector>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <config_path> <requests_path> <answers_path>" << std::endl;
        return 1;
    }

    std::string configPath = argv[1];
    std::string requestsPath = argv[2];
    std::string answersPath = argv[3];

    try {

        ConverterJSON converter(configPath, requestsPath, answersPath);

        std::vector<std::string> documents = converter.GetTextDocuments();
        InvertedIndex index;
        index.UpdateDocumentBase(documents);

        SearchServer server(index, converter);
        std::vector<std::string> queries = converter.GetRequests();
        std::vector<std::vector<RelativeIndex>> all_results = server.search(queries);

        std::vector<std::vector<std::pair<int, float>>> final_answers;
        for (const auto& query_result : all_results) {
            std::vector<std::pair<int, float>> formatted_result;
            for (const auto& item : query_result) {
                formatted_result.push_back({static_cast<int>(item.doc_id), item.rank});
            }
            final_answers.push_back(formatted_result);
        }

        converter.putAnswers(final_answers);

        std::cout << "Search completed successfully. Answers saved to: " << answersPath << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
