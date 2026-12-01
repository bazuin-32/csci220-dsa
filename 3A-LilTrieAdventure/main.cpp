#include <fstream>

#include "random220.h"
#include "trie.h"
#include "mnode_trie.h"

#include "liltrie.h"

// n is number of nodes in the trie
std::size_t Lnode_footprint(std::size_t n) {
	static constexpr std::size_t Lnode_size = BOOLBYTES + (LETTERS * PTRBYTES);
	return n * Lnode_size;
}

// H is histogram, c is number of children a node has
std::size_t Mnode_footprint(std::vector<std::size_t> H) {
	
	std::size_t footprint = 0;
	for (std::size_t c = 0; c < H.size(); c++) {
		const std::size_t Mnode_size = INTBYTES + ((c + 1) * PTRBYTES);
		footprint += H[c] * Mnode_size;
	}
	
	return footprint;
}

// n is number of nodes in the trie
std::size_t Fnode_footprint(std::size_t n) {
	return (INTBYTES * n) + (2 * INTBYTES) + PTRBYTES;
}

int main()
{
	std::cout << "If you are reading this, you've successfully built run-main in the LilTrieAdventure!" << std::endl;
	
	// populate dictionary
	std::vector<std::string> dict;
	std::ifstream file("dictionary.txt");
	std::string word;
	while (file >> word) {
		dict.push_back(word);
	}
	
	// write word count and time trials for each implementation
	std::ofstream out("trie_times.csv");
	out << "word_count,3P_time,O_time\n";

	for (int i = 0; i < 100; i++) {
		trie trie3P;
		mnode_trie trieO;
		auto secs = time_trials(trie3P, trieO, dict);
		std::size_t W = trie3P.size();
		out << W << ',' << secs.first.count() << ',' << secs.second.count() << '\n';
	}

	return 0;
}

