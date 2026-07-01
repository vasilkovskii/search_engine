# Skillbox Search Engine

A high-performance, local keyword-based search engine implemented in C++. This project is designed to perform efficient text searches using an inverted index and provides ranked results based on term frequency.

## 🚀 Features

- **Inverted Indexing**: Fast document retrieval using an inverted index structure.
- **Multi-threaded Ready**: Designed with thread-safe principles for efficient indexing.
- **Relevance Scoring**: Documents are ranked using a frequency-based scoring algorithm.
- **JSON Integration**: Seamless input/output handling via JSON format (using `nlohmann/json`).
- **Configurable**: Supports response limits and custom data paths via configuration files.
- **Robust Testing**: Comprehensive unit testing suite powered by Google Test (GTest).

## 🛠️ Technical Details

### Scoring Algorithm
The ranking of documents is determined by the sum of frequencies of the query terms within each document, normalized by the maximum score found among all matched documents:

$$\text{rank} = \frac{\sum_{w \in \text{query}} \text{freq}(w, \text{doc})}{\max_{\text{all found docs}} (\sum_{w \in \text{query}} \text{freq}(w, \text{doc}))}$$

### Search Logic
The engine implements **OR logic**: a document is included in the results if it contains **at least one** word from the search query. Results are sorted by descending rank, with document IDs used as a tie-breaker for deterministic ordering.

## 📋 Requirements

- **C++ Standard**: C++17 or higher.
- **Build System**: CMake 3.10+.
- **Libraries**: `nlohmann/json` (included via FetchContent/submodule).
- **Testing**: Google Test (GTest) framework.

## 🏗️ Build and Installation

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd skillbox_search_engine
   ```

2. **Configure and Build**:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

## 🚀 Usage

### Running the Search Application
To run the search engine, provide the paths to your configuration, requests, and answers JSON files:

```bash
./search_app <config_path> <requests_path> <answers_path>
```

**Example:**
```bash
./search_app config.json requests.json answers.json
```

### Running Tests
To execute the unit test suite:

```bash
./run_tests
```

## 📂 Project Structure

```text
.
├── CMakeLists.txt          # Main build configuration
├── include/                # Header files (.h)
│   ├── ConverterJSON.h     # JSON parsing logic
│   ├── InvertedIndex.h     # Indexing and storage
│   └── SearchServer.h      # Search and ranking logic
├── src/                    # Implementation files (.cpp)
│   ├── ConverterJSON.cpp
│   ├── InvertedIndex.cpp
│   ├── SearchServer.cpp
│   └── main.cpp            # Entry point
├── tests/                  # Unit tests
│   ├── InvertedIndex_test.cpp
│   └── SearchServer_test.cpp
└── nlohmann_json/          # JSON library dependency
```

## 📜 License
This project is developed as part of a course final project.
