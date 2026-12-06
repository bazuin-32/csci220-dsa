/*
 * mnode_trie.h
 *
 * Declaration of the mnode_trie class.
 * 
 * Author: <your name here>
 */

#ifndef _MNODE_TRIE_H
#define _MNODE_TRIE_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead put them at the beginning of class or function definitions
 * (as demonstrated below).
 */

class mnode_trie {
public:
    void insert(const std::string &s);
    bool contains(const std::string &s);
    bool is_prefix(const std::string &s);
    void extend(const std::string &prefix, std::vector<std::string> &result);
    void finalize();

private:
    struct node {
        bool is_terminal = false; 
        node* children[26] = {nullptr};
        
        // bit 0-25 indicate edges present for 'a'-'z'
        // bit 31 indicates `is_terminal`
        std::uint32_t mask = 0;

        ~node() {
            // deallocate any children
            for (int i = 0; i < 26; ++i) {
                delete children[i];
            }
        }
        
        void finalize();
        bool contains(const std::string& s) const;
    };
    
    node root;
    
    std::vector<std::string> _get_words(node* root, const std::string& current = "");
};

#endif
