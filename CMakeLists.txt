cmake_minimum_required(VERSION 3.14)
project(MangaManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com
)
FetchContent_MakeAvailable(json)

add_executable(programme main.cpp Manga.cpp Bibliotheque.cpp)
target_link_libraries(programme PRIVATE nlohmann_json::nlohmann_json)