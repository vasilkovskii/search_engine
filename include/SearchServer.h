#pragma once

#include <vector>
#include <string>
#include "InvertedIndex.h"
#include "ConverterJSON.h"

struct RelativeIndex {
    size_t doc_id;
    float rank;
    bool operator==(const RelativeIndex& other) const {
        return (doc_id == other.doc_id && rank == other.rank);
    }
};

class SearchServer {
public:
    /**
     * Конструктор принимает ссылки на индекс и конвертер.
     */
    SearchServer(InvertedIndex& idx, ConverterJSON& conv) : _index(idx), _converter(conv) {}

    /**
     * Метод обработки поисковых запросов.
     * @param queries_input список строк-запросов.
     * @return список списков результатов поиска.
     */
    std::vector<std::vector<RelativeIndex>> search(const std::vector<std::string>& queries_input);

private:
    InvertedIndex& _index;
    ConverterJSON& _converter;
};
