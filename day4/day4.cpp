#include<iostream>
#include<vector>

int processLine(const std::string& input) {
	for(int n = 1; n <= input.size(); n++) {
		std::string pattern(n, '?');

		int i = 0;
		int j = 0;

		while(i < input.size()) {
			//std::cout << pattern;
			//std::cout << " n: " << n << ": i: " << i << " j: " << j << std::endl; 
			if(input[i] != pattern[j] && input[i] != '?') {
				if(pattern[j] == '?') {
					pattern[j] = input[i];
				} else {
					break;
				}
			}

			j = (j + 1) % n;
			i++;
		}

		if (i == input.size()) {
			return n;
		}
	}

	return -1;
}

int main() {
	std::vector<std::string> input;
	std::string line;

	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;

		input.push_back(line);
	}

	// part 1
	int sum = 0;
	for(const auto& line : input) {
		sum += processLine(line);
	}

	std::cout << "Part 1: " << sum << std::endl; 

	// part2
	std::string all;
	for(const auto& line : input) {
		all += line;
	}


	std::cout << "Part 2: " << processLine(all) << std::endl; 
	

	
	return 0;
}
