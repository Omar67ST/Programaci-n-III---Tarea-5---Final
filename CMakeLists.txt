cmake_minimum_required(VERSION 4.2)
project(streaming)

set(CMAKE_CXX_STANDARD 20)

# Habilitar soporte de hilos (std::async / std::thread)
find_package(Threads REQUIRED)

add_executable(streaming
        main.cpp
        Plataforma.cpp
        Plataforma.h
        models/Movie.h
        models/Movie.cpp
        utils/CSVReader.h
        utils/CSVReader.cpp
        utils/Tokenizar.h
        utils/Tokenizar.cpp
        utils/DataCleaner.h
        utils/DataCleaner.cpp
        structures/SuffixNode.h
        structures/SuffixNode.cpp
        structures/SuffixTrie.h
        structures/SuffixTrie.cpp
        systems/SearchEngine.h
        systems/SearchEngine.cpp
        systems/RankingSystem.h
        systems/RankingSystem.cpp
        systems/RecommendationSystem.h
        systems/RecommendationSystem.cpp
        patterns/IRankingStrategy.h
        patterns/RankingFactory.h
        patterns/Observer.h
)

target_link_libraries(streaming Threads::Threads)
