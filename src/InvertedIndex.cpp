#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <map>
#include <thread>


#include "../include/InvertedIndex.h"

std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) {
    auto it = freq_dictionary.find(word);
    if (it != freq_dictionary.end()) {
        std::vector<Entry> result = it->second;
        std::sort(result.begin(), result.end(), [](const Entry& a, const Entry& b) {
            return a.doc_id < b.doc_id;
        });
        return result;
    }
    return {};
}


void InvertedIndex::UpdateDocumentBase(std::vector<std::string> input_docs) {
    docs = input_docs;
    size_t total_docs = docs.size();
    int num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) {num_threads = 1;}
    std::vector<std::thread> workers;
    size_t cuts = (total_docs + num_threads - 1) / num_threads;
    for (int t=0; t<num_threads; t++) {
        size_t start = t*cuts;
        size_t end = std::min(start + cuts, total_docs);
        if (start >= total_docs) {break;}

        workers.emplace_back([this, start, end]() {
            for (size_t i=start; i<end; i++) {
                std::stringstream ss(docs[i]);
                std::string word;
                while (ss >> word) {
                    std::lock_guard<std::mutex> lock(this->_mtx);
                    auto it_map = freq_dictionary.find(word);
                    if (it_map != freq_dictionary.end()) {
                        auto& entries = it_map->second;
                        auto it_entry = std::find_if(entries.begin(), entries.end(), [i](const Entry& e) {
                            return e.doc_id == i;
                        });
                        if (it_entry != entries.end()) {
                            it_entry->count++;
                        } else {
                            entries.push_back({i, 1});
                        }
                    } else {
                        freq_dictionary[word] = {{i, 1}};
                    }
                }
            }
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }
}
