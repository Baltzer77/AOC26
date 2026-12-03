#include<iostream>
#include<unordered_map>
#include<vector>
#include<algorithm>


long long part1(const std::vector<std::string>& graph) {
	long long count = 0;
	const int n = graph[0].size();
	const int m = graph.size();

	for(int i = 0; i < m; i++) { 
		for(int j = 0; j < n; j++) {
			if(graph[i][j] != '#') continue;

			for(int k = j + 1; k < n; k++) {
				if(graph[i][k] != '#') continue;

				int dist = k - j;
				if(i + dist >= m) continue;

				if(graph[i + dist][j] == '#' &&graph[i + dist][k] == '#' ) {
					count++;
				}
			}
		}
	}

	return count;
}

long long part2(const std::vector<std::string>& graph) {
	long long count = 0;
	const int n = graph[0].size();
	const int m = graph.size();

	for(int i = 0; i < m; i++) { 
		for(int j = 0; j < n; j++) {
			if(graph[i][j] != '#') continue;

			for(int r = i; r < m; r++) {
				for(int k = j + 1; k < n; k++) {
					if(graph[r][k] != '#') continue;

					int dx = k - j;
					int dy = r - i;
					if(j - dy < 0 || r + dx >= m) continue;

					if(graph[i + dx][j -dy] == '#' &&graph[r + dx][k - dy] == '#' ) {
						count++;
					}
				}
			}
		}
	}

	return count;
}

int main() {
	std::vector<std::string> graph;
	std::string line;
	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;

		graph.push_back(line);
	}


	std::cout << part1(graph) << std::endl; 
	std::cout << part2(graph) << std::endl; 

	
	return 0;
}
