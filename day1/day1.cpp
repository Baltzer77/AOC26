#include<iostream>
#include<unordered_map>
#include<vector>
#include<algorithm>

int main() {
	std::unordered_map<int, int> idFreq;
	std::string line;
	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;

		int val = std::stoi(line);
		idFreq[val] = idFreq[val] + 1;
	}

	std::vector<std::pair<int,int>> values(idFreq.begin(), idFreq.end());

	// task 1
	//std::sort(values.begin(), values.end(), [](std::pair<int,int>& a, std::pair<int,int>& b){
		//return a.second > b.second;
	//});

	// task 2
	std::sort(values.begin(), values.end(), [](std::pair<int,int>& a, std::pair<int,int>& b){
		return a.second < b.second;
	});

	if(values.size() < 3) return -1;
	

	long long res = values[0].first
					* values[1].first
					* values[2].first;

	std::cout << res << std::endl;
	
	return 0;
}
