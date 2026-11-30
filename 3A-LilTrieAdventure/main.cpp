#include <fstream>

#include "random220.h"
#include "trie.h"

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
	
	// write data points here
	std::ofstream lnode_file("lnode.csv");
	std::ofstream mnode_file("mnode.csv");
	std::ofstream fnode_file("fnode.csv");
	
	lnode_file << "words,footprint\n";
	mnode_file << "words,footprint\n";
	fnode_file << "words,footprint\n";

	for (std::size_t i = 0; i < 100; i++) {
		trie t;
		std::vector<std::size_t> H(LETTERS + 1);
		collect_child_histogram(t, dict, H);
		
		std::size_t w = t.size(); // number of words in the trie
		std::size_t n = nodecount(H); // number of nodes in the trie

		// for a given number of words in a trie, compute the footprint of storing them with each node type
		// store these data points into csvs
		lnode_file << w << ',' << Lnode_footprint(n) << '\n';
		mnode_file << w << ',' << Mnode_footprint(H) << '\n';
		fnode_file << w << ',' << Fnode_footprint(n) << '\n';
		
		// std::printf(
		// 	"(%zu, %zu) (%zu, %zu), (%zu, %zu)\n",
		// 	w, Lnode_footprint(n),
		// 	w, Mnode_footprint(H),
		// 	w, Fnode_footprint(n)
		// );
	}

	return 0;
}

