#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
#include<sstream>
#include<unordered_set>
#include<deque>
#include<algorithm>


using graph_t = std::unordered_map<int, std::unordered_set<int>>;
using grid_t = std::vector<std::vector<int>>;

int findCorner(const graph_t& grid) {
	for(const auto& p : grid) {
		if(p.second.size() == 2) {
			return p.first;
		}
	}

	return -1;
}

int getWidth(const graph_t& grid) {
	int count = 0; 
	for(const auto& p: grid) {
		count += p.second.size() == 3 ? 1 : 0;
	}

	return count / 4 + 2;
}

void printGrid(const std::vector<std::vector<int>>& grid) {
	for(int i = 0; i < grid.size(); i++) {
		for(int j = 0; j < grid[i].size(); j++) {
			std::cout << grid[i][j] << " : ";
		}
		std::cout << std::endl;
	}
}

void printSet(const std::unordered_set<int>& set) {
	std::cout << "{";
	for(const auto& val : set) {
		std::cout << val << ", ";
	}
	std::cout << "}";
}

std::vector<int> intersect(const std::unordered_set<int>& A, const std::unordered_set<int>& B) {
	std::vector<int> res;
	for(const auto& a : A) {
		if(B.contains(a))  res.push_back(a);
	}

	return res;
}

grid_t createGrid(const graph_t& grid) {
	int n = getWidth(grid);
	int pos = findCorner(grid);

	grid_t res(n, std::vector<int>(n, -1));

	res[0][0] = pos;
	std::vector<int> nextFromCorner(grid.at(pos).begin(), grid.at(pos).end());
	res[1][0] = nextFromCorner[0];
	res[0][1] = nextFromCorner[1];

	for(int i = 2; i < n; i++) {
		for(const auto& candidate : grid.at(res[0][i-1])) {
			if (grid.at(candidate).size() <= 3  && res[0][i - 2] != candidate) {
				res[0][i] = candidate;
				break;
			}
		}

		for(const auto& candidate : grid.at(res[i-1][0])) {
			if (grid.at(candidate).size() <= 3  && res[i-2][0] != candidate) {
				res[i][0] = candidate;
				break;
			}
		}
	} 

	// create each diagonal from the previous 
	for(int i = 1; i < n* 2; i++) {
		for(int y = 1; y < std::min(n, i); y++) {
			for(int x = 1; x < std::min(n, i); x++) {
				if (y + x != i) continue;
				const auto& A = grid.at(res[y -1][x]);
				const auto& B = grid.at(res[y][x-1]);
				
				auto C = intersect(A, B);

				for(const auto& candidate : C) {
					if(res[y -1][x - 1] != candidate) {
						res[y][x] = candidate;
						break;
					}
				}
			}
		}
	}


	return res;
}

int part1(const graph_t& grid) {
	auto g = createGrid(grid);

	int n = g.size();
	int mid = n/2;

	return g[mid][mid];
}

std::pair<int,int> findCoordinates(const grid_t& grid, int val) {
	for(int i = 0; i < grid.size(); i++) {
		for(int j = 0; j < grid.size(); j++) {
			if(grid[i][j] == val) {
				return {i, j};
			} 
		}
	}
}


int part2(const graph_t& grid) {
	auto g = createGrid(grid);

	auto coord1 = findCoordinates(g, 1);
	auto coord2 = findCoordinates(g, 2);
	auto coord3 = findCoordinates(g, 3);

	constexpr std::pair<int,int> expected1{47,30};
	constexpr std::pair<int,int> expected2{29,59};
	constexpr std::pair<int,int> expected3{56,35};

	// after inspecting it would appear that x and y have swapped roles

	auto coord2026 = findCoordinates(g, 2026);

	std::cout << "Coord1: " << coord1.first << "," << coord1.second << std::endl; 
	std::cout << "Expected1: " << expected1.first << "," << expected1.second << std::endl; 
	std::cout << "Coord2: " << coord2.first << "," << coord2.second << std::endl; 
	std::cout << "Expected2: " << expected2.first << "," << expected2.second << std::endl; 
	std::cout << "Coord3: " << coord3.first << "," << coord3.second << std::endl; 
	std::cout << "Expected3: " << expected3.first << "," << expected3.second << std::endl; 
	std::cout << "Coord2026: " << coord2026.first << "," << coord2026.second << std::endl; 

	return 0;
}



int main() {
	std::string line;
	graph_t graph;

	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;
		std::stringstream stream{line};
		
		int left;
		stream >> left;
		while(stream) {
			char garbage;
			int val;
			stream >> garbage;
			stream >> val;

			graph[left].insert(val);
			graph[val].insert(left);
		}
	}

	std::cout << "Part 1: " << part1(graph) << std::endl;
	std::cout << "Part 2: " << part2(graph) << std::endl;

	
	
	return 0;
}
