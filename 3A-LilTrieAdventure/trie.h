/*
 * trie.h
 *
 * Declaration of the trie class.
 * 
 * Author: <your name here>
 */

#ifndef _TRIE_H
#define _TRIE_H

#include <cstddef>
#include <string>
#include <vector>

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead put them at the beginning of class or function definitions
 * (as demonstrated below).
 */

class trie {
public:
    void insert(const std::string &s);
    bool contains(const std::string &s);
    bool is_prefix(const std::string &s);
    void extend(const std::string &prefix, std::vector<std::string> &result);
    void finalize() {};
    std::size_t size() const;
    void children_histogram(std::vector<std::size_t>& histo) const;

private:
    struct node {
        bool is_terminal = false;
        node* children[26] = {nullptr};

        ~node() {
            // deallocate any children
            for (int i = 0; i < 26; ++i) {
                delete children[i];
            }
        }
        
        void finalize() {};
        std::size_t size() const;
        std::size_t node_children() const; // returns the number of non-null children
        void children_histogram(std::vector<std::size_t>& histo) const;
    };
    
    node root;
    
    std::vector<std::string> _get_words(node* root, const std::string& current = "");
};

#endif
