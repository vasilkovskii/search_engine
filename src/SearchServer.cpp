#include "../include/SearchServer.h"
#include <sstream>
#include <algorithm>
#include <map>

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input) {
    std::vector<std::vector<RelativeIndex>> all_results;

    int limit = _converter.GetResponsesLimit();

    for (const auto& query : queries_input) {

        std::vector<std::string> query_words;
        std::stringstream ss(query);
        std::string w;
        while (ss >> w) {
            query_words.push_back(w);
        }

        std::vector<RelativeIndex> query_result;

        if (!query_words.empty()) {
            std::map<size_t, float> doc_scores;

            for (const auto& word : query_words) {
                auto entries = _index.GetWordCount(word);
                for (const auto& entry : entries) {
                    doc_scores[entry.doc_id] += static_cast<float>(entry.count);
                }
            }

            float max_relevance = 0.0f;
            for (auto const& [doc_id, score] : doc_scores) {
                if (score > max_relevance) {
                    max_relevance = score;
                }
            }

            for (auto const& [doc_id, total_sum] : doc_scores) {
                float rank = (max_relevance > 0.0f) ? (total_sum / max_relevance) : 0.0f;
                query_result.push_back({doc_id, rank});
            }

            std::sort(query_result.begin(), query_result.end(), [](const RelativeIndex& a, const RelativeIndex& b) {
                if (std::abs(a.rank - b.rank) > 1e-6f) {
                    return a.rank > b.rank;
                }
                return a.doc_id < b.doc_id;
            });

            if (query_result.size() > static_cast<size_t>(limit)) {
                query_result.resize(limit);
            }
        }
        all_results.push_back(query_result);
    }

    return all_results;
}

