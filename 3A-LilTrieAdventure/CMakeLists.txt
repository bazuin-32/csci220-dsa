# CMakeLists.txt for the hashtable project
cmake_minimum_required(VERSION 3.20)

# Ensure we can use gdb
set(CMAKE_BUILD_TYPE Debug)

project(project3a-liltrieadventure)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

# Retrieve the wordlist used by the tests and copy to build directory
file(
  DOWNLOAD https://raw.githubusercontent.com/brokensandals/wordlists/refs/heads/master/lists/enable1.txt ./dictionary.txt 
  EXPECTED_HASH MD5=33f2b09e2d9dfb732fa16b5f05a5a8d1
)
file(COPY dictionary.txt DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

add_compile_options(-pedantic -Wall -Wextra -Werror=vla)

add_executable(run-test mnode_trie.h mnode_trie.cpp trie.h trie.cpp liltrie.h liltrie.cpp bitwiseops.h random220.h 
		main-test.cpp random220.cpp)

add_executable(run-main mnode_trie.h mnode_trie.cpp trie.h trie.cpp liltrie.h liltrie.cpp bitwiseops.h random220.h 
		main.cpp random220.cpp)

