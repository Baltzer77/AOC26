#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
#include<sstream>
#include<unordered_set>
#include<deque>
#include<algorithm>
#include<math.h>

// straight forward implementation
std::string part1(const std::string& seed, long long start, long long length) {
	int i = 0;
	std::string res(seed);
	res.reserve(start* 2 + length);

	while(res.size() < start + length) {
		for (int j = 2 * i; j >= i; j--) {
			res += res[j];
		}
		i++;
	}
	
	return res.substr(start - 1, length);
}

inline long long triSum(long long i) {
	return (i * (i +1)) / 2;
}

// Idea was that we only need to compute where the position came from
// To do this we can simply traverse the different iterations backwards.
// In theory we can probably do this for the entire string, but it seemed harder 
// becaues of places where it splits.
char getChar(const std::string& seed, long long pos) {
	if(pos < seed.size()) {
		return seed[pos];
	}

	// IDK I got segmentation fault if the -2 wasn't there
	// inverse triangle sum  (Taken from google)
	long long i = (-1 + std::sqrt(1+ 8*pos)) / 2 - 2;

    while (pos >= seed.size() + triSum(i + 1)) {
        i++;
    }

	const long long size_before = seed.size() + triSum(i);
	const long long offset = pos - size_before;

	// each iteration we read i, i +1, ... 2* i
	// since they get pasted in reverse order we need:
	return getChar(seed, 2*i - offset);
}

std::string part2(const std::string& seed, long long start, long long length) {
	std::string res;
	res.reserve(length); 
	for(long long i = 0; i < length; i++) {
		res += getChar(seed, start - 1 + i);
	}

	return res;
}


int main() {
	constexpr std::string_view seedStr = "Seed: ";
	constexpr std::string_view startStr = "Password start: ";
	constexpr std::string_view lengthStr = "Password length: ";

	std::string line;
	std::getline(std::cin, line);
	auto seed = line.substr(seedStr.size());
	
	std::getline(std::cin, line);
	auto start = std::stoi(line.substr(startStr.size()));

	std::getline(std::cin, line);
	auto length = std::stoi(line.substr(lengthStr.size()));

	//std::cout << "Seed: " << seed << "\nStart: " << start << "\nLength: " << length << std::endl; 

	std::cout << "Part1: " << part1(seed, start, length) << std::endl;
	std::cout << "Part2: " << part2(seed, start + 100000000000000, length) << std::endl;
	return 0;
}
