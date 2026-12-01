#include <fstream>

#include "random220.h"
#include "trie.h"

#include "liltrie.h"

int main()
{
	std::cout << "If you are reading this, you've successfully built main-test.cpp in the LilTrieAdventure!" << std::endl;
	trie t;
#if defined(TEST_NODE_FUNCTIONS) || 1
	// std::vector<std::string> v = {"intergossip", "homovanillin", "restiaceous", "misguidingly", "travelled" };
	// populate vector from dictionary
	std::vector<std::string> v;
	std::ifstream file("wordlists/words32.txt");
	std::string word;
	while (file >> word) {
		v.push_back(word);
	}

	test_node_functions<trie>( t, v, true );
	// 

	// std::vector<std::size_t> histo(LETTERS + 1);
	
	// test_child_histogram(t, v, histo);
#endif
	return 0;
}

