#include <iostream>
#include <vector>
#include <string>
#include "include/ConverterJSON.h"

int main() {
    std::cout << "Search Engine starting..." << std::endl;

    try {
        ConverterJSON converter("/home/vvs/Documents/Skillbox/skillbox_search_engine/config.json", "/home/vvs/Documents/Skillbox/skillbox_search_engine/requests.json", "/home/vvs/Documents/Skillbox/skillbox_search_engine/answers.json");

        std::cout << "Reading text documents..." << std::endl;
        auto documents = converter.GetTextDocuments();
        std::cout << "Successfully loaded " << documents.size() << " documents." << std::endl;

        int limit = converter.GetResponsesLimit();
        std::cout << "Max responses limit: " << limit << std::endl;

        auto requests = converter.GetRequests();
        std::cout << "Loaded " << requests.size() << " search requests." << std::endl;

        for (const auto& req : requests) {
            std::cout << " - Query: " << req << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "CRITICAL ERROR: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "Initialization successful!" << std::endl;
    return 0;
}
