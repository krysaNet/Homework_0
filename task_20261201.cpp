#include <iostream>
#include <sstream>
#include <string>
import my_hash_map;
using namespace std;

void print_count_words(const string& text) {
	HashMap<string, unsigned int> word_counts;

	stringstream ss(text);
	string word;

	while (ss >> word) {
		auto count = word_counts.find(word);

		if (count) {
			++(*count);
		}
		else {
			word_counts.emplace(word, 1);
		}
	}

	word_counts.for_each([](const auto& pair) {
		cout << pair.first << ": " << pair.second << '\n';
	});
}

int main() { // test
	string s;
	getline(cin, s);
	print_count_words(s);
	return 0;
}