#include<iostream>
#include<vector>
#include<string>
#include<array>
#include<unordered_map>
#include<map>
#include<sstream>
#include<unordered_set>
#include<deque>
#include<algorithm>
#include<math.h>


using p_t = std::pair<int,int>;
using grid_t = std::vector<std::string>; 

int n, m;
int totalAmount = 0;

enum Direction : size_t {
	NORTH = 0, 
	EAST,
	SOUTH,
	WEST,

	LAST
};

const std::map<Direction, std::array<char,3>> lookupNodes {
	{NORTH, {'F', '7', '|'}},
	{EAST, {'J', '7', '-'}},
	{SOUTH, {'L', 'J', '|'}},
	{WEST, {'F', 'L', '-'}},
};

const std::map<char, std::array<Direction,2>> lookupDirections {
	{'F', {SOUTH, EAST}},
	{'J', {WEST, NORTH}},
	{'L', {NORTH, EAST}},
	{'7', {WEST, SOUTH}},
	{'|', {NORTH, SOUTH}},
	{'-', {WEST, EAST}},
};

const std::unordered_map<char, long long> values{
	{'.', 0},
	{'#', 0},
	{'|', 2},
	{'-', 3},
	{'F', 5},
	{'7', 7},
	{'L', 11},
	{'J', 13},
};

constexpr int dirs[]{
	-1, 0, 1, 0, -1
};

enum Edge {
	Bad = 0,
	Dot,
	Good,
};

inline Direction opposite(Direction dir) {
	if (dir == NORTH) return SOUTH;
	if (dir == SOUTH) return NORTH;
	if (dir == WEST) return EAST;
	return WEST;
}

Edge pointsInto(grid_t& grid, int i, int j, Direction dir) {
	int newY = i + dirs[dir];
	int newX = j + dirs[dir + 1];

	char trace = grid[newY][newX];

	if(trace == '.') return Dot;

	const auto& candidates = lookupNodes.at(dir);
	for(int i = 0; i < 3; i++) {
		if(candidates[i] == trace) return Good;
	}

	return Bad;
}

void printGrid(grid_t& grid) {
	for(const auto& l : grid) {
		std::cout << l << std::endl;
	}
}

long long findSum(grid_t& grid) {
	long long sum = 0;

	for(int i = 1; i < n - 1; i++) {
		for(int j = 1; j < m -1; j++) { 
			sum += values.at(grid[i][j]) * (1 + (i - 1) + ((j - 1)  * 1000));
		}
	}

	return sum;
}

bool deduced(grid_t& grid, int i, int j) {
	if(grid[i][j] != '.') return false;

	auto top = pointsInto(grid, i, j, NORTH);
	auto right = pointsInto(grid, i, j, EAST);
	auto bot = pointsInto(grid, i, j, SOUTH);
	auto left = pointsInto(grid, i, j, WEST);

	int validEdges = (top == Good? 1: 0 ) +(right == Good ? 1: 0 )+(bot == Good ? 1: 0 )+(left == Good ? 1: 0 );
	int dotEdges = (top != Bad? 1: 0 ) +(right != Bad ? 1: 0 )+(bot != Bad ? 1: 0 )+(left != Bad ? 1: 0 );

	if(validEdges == 2 ) {
		if(top == Good && bot == Good) {
			grid[i][j] = '|';				
		} 
		if(top == Good && right == Good) {
			grid[i][j] = 'L';				
		} 
		if(top == Good && left == Good) {
			grid[i][j] = 'J';				
		} 
		if(left == Good && right == Good) {
			grid[i][j] = '-';				
		} 
		if(left == Good && bot == Good) {
			grid[i][j] = '7';				
		} 
		if(right == Good && bot == Good) {
			grid[i][j] = 'F';				
		} 
		return true;
	} else if (dotEdges == 2) {
		if(top != Bad && bot != Bad) {
			grid[i][j] = '|';				
		} 
		if(top != Bad && right != Bad) {
			grid[i][j] = 'L';				
		} 
		if(top != Bad && left != Bad) {
			grid[i][j] = 'J';				
		} 
		if(left != Bad && right != Bad) {
			grid[i][j] = '-';				
		} 
		if(left != Bad && bot != Bad) {
			grid[i][j] = '7';				
		} 
		if(right != Bad && bot != Bad) {
			grid[i][j] = 'F';				
		} 
		return true;
	}

	return false;
}

void fillOut(grid_t& grid) {
	long long sum = findSum(grid);

	long long last_sum;
	do {
		last_sum = sum;
		for(int i = 1; i < n -1; i++) {
			for(int j = 1; j < m -1; j++) { 
				if(deduced(grid, i, j)) {
					sum += values.at(grid[i][j]) * (1 + (i - 1) + ((j - 1) * 1000));
				}
			}
		}

	} while (last_sum < sum);

	std::cout << sum << std::endl;
	printGrid(grid);
}

int findBrokens(grid_t& grid) {
	int count = 0;
	if(count!= 0) return count;

	for(int i = 1; i < n - 1; i++) {
		for(int j = 1; j < m - 1; j++) {  
			if(grid[i][j] == '#') count++;
		}
	}

	return count;
}

// 0 if we have no cycle 1 if correct cycle -1 if cycle is too small
int checkCycle(grid_t& grid, int i, int j, char c) {
	auto dir0 = lookupDirections.at(c)[0];
	auto dir1 = lookupDirections.at(c)[1];

	std::pair<int, int> cur = {i + dirs[dir0], j + dirs[dir0 + 1]};
	std::pair<int, int> target = {i + dirs[dir1], j + dirs[dir1 + 1]};

	if (grid[cur.first][cur.second] == '.' || grid[target.first][target.second] == '.') {
		return 0;
	}

	std::pair<int, int> prev = {i, j};
	int len = 1;
	while (cur != target) {
		auto [cur_i, cur_j] = cur;
		char trace = grid[cur_i][cur_j];
		if (trace == '.') return 0; // hit an open end, not a cycle

		for (Direction d : lookupDirections.at(trace)) {
			std::pair<int, int> nxt = {cur_i + dirs[d], cur_j + dirs[d + 1]};
			if (nxt != prev) {
				prev = cur;
				cur = nxt;
				len++;
				break;
			}
		}
	}

	return (len + 1 == totalAmount) ? 1 : -1;
}

bool solve(grid_t& grid, int i, int j) {
	if(j >= m - 1) {i++; j = 1;}
	if(i >= n - 1) {
		return false;
	}

	if(grid[i][j] != '.') return solve(grid, i, j +1);

	auto top = pointsInto(grid, i, j, NORTH);
	auto right = pointsInto(grid, i, j, EAST);
	auto bot = pointsInto(grid, i, j, SOUTH);
	auto left = pointsInto(grid, i, j, WEST);

	// further optimization is possible if we iteratively deduce the pipes that are needed like in part1
	auto start_solver = [&](char c) {
		grid[i][j] = c;				
		int status = checkCycle(grid, i, j, c);
		if(status == 1) return true;
		if(status == 0 && solve(grid, i, j + 1)) return true;
		return false;
	};

	if(top != Bad && bot != Bad && left != Good && right != Good) {
		if(start_solver('|')) return true;
	} 
	if(top != Bad && right != Bad && left != Good && bot != Good) {
		if(start_solver('L')) return true;
	} 
	if(top != Bad && left != Bad && right != Good && bot != Good) {
		if(start_solver('J')) return true;
	} 
	if(left != Bad && right != Bad && top != Good && bot != Good) {
		if(start_solver('-')) return true;
	} 
	if(left != Bad && bot != Bad && right != Good && top != Good) {
		if(start_solver('7')) return true;
	} 
	if(right != Bad && bot != Bad&& top != Good && left != Good) {
		if(start_solver('F')) return true;
	} 

	grid[i][j] = '.';
	return false;
}

void part2(grid_t& grid) {
	solve(grid, 1, 1);

	printGrid(grid);
	std::cout << "Part 2: " << findSum(grid) << std::endl;
}

int main() {
	grid_t grid;
	grid.push_back("to be removed");

	std::string line;
	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;
		m = line.size() + 2;
		grid.push_back("#" + line + "#");
	}

	grid[0] = std::string(m, '#');
	grid.push_back(std::string(m, '#'));

	n = grid.size();
	totalAmount = (n-2) * (m-2) - findBrokens(grid);

	fillOut(grid);

	part2(grid);


	return 0;
}
