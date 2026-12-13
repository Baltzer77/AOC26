#include<iostream>
#include<vector>
#include<string>
#include<array>
#include<unordered_map>
#include<map>
#include<sstream>
#include<unordered_set>
#include<deque>
#include<queue>
#include<algorithm>
#include<math.h>
#include<bit>
#include<cstdint>

using grid_t = std::vector<std::string>; 
using edge_t = std::vector<std::array<int,4>>;
using dist_t = std::vector<int>;

enum Direction : int {
	NORTH = 0, 
	EAST,
	SOUTH,
	WEST,

	LAST
};

constexpr int dirs[]{
	-1, 0, 1, 0, -1
};

inline Direction opposite(Direction dir) {
	if (dir == NORTH) return SOUTH;
	if (dir == SOUTH) return NORTH;
	if (dir == WEST) return EAST;
	return WEST;
}

void printGrid(const grid_t& grid) {
	for(const auto& l : grid) {
		std::cout << l << std::endl;
	}
}

edge_t generateEdges(const grid_t& grid) {
	int n = grid.size();
	int m = grid[0].size();

	std::vector<std::array<int, 4>> edges(n * m);

	for(int y = 1; y < n -1; y++) {
		for(int x = 1; x < m - 1; x++) {
			int pos = y * m + x;

			for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
				int newY = y + dirs[dir];
				int newX = x + dirs[dir + 1];

				if(grid[newY][newX] == '#') {
					newY = y;
					newX = x;
				}				

				edges[pos][dir] = newY * m + newX;
			}
		}
	}

	return edges;
}

struct BFSNode {
	int pos;
	int length;
};

int walkGrid(grid_t grid) {
	int n = grid.size();
	int m = grid[0].size();

	std::deque<BFSNode> q;
	for(int y = 1; y < n; y++) {
		for(int x = 1; x < m; x++) {
			if(grid[y][x] != '@') continue;

			q.push_back(BFSNode{
				.pos = y * m + x,
				.length = 0,
			});
		}
	}

	auto edges = generateEdges(grid);

	int sum = 0;
	while(q.size() > 0) {
		auto[pos, length] = q.front(); q.pop_front();

		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			int newPos = edges[pos][dir];
			
			int newY = newPos / m;
			int newX = newPos % m;

			if(grid[newY][newX] == 'S') {
				sum += length + 1;
				grid[newY][newX] = 'X';
				break;
			}

			if(grid[newY][newX] != '.') continue;

			grid[newY][newX] = 'X';

			q.push_back(BFSNode{
				.pos = newPos,
				.length = length + 1
			});
		}
	}

	return sum;
}

void part1(std::vector<grid_t>& grids) {
	long long prod = 1;

	for(auto& grid : grids) {
		prod *= walkGrid(grid);
		printGrid(grid);
	}

	std::cout << "Part 1: " << prod << std::endl;
}

struct BroadcastNode{
	std::uint64_t positions;
	int length;
	int priority;
};

std::vector<int> findDistances(grid_t grid, edge_t& edges) {
	int n = grid.size();
	int m = grid[0].size();

	std::vector<int> res(n * m, 1000000000);

	std::deque<BFSNode> q;
	for(int y = 1; y < n; y++) {
		for(int x = 1; x < m; x++) {
			if(grid[y][x] != 'S') continue;

			int pos = y * m + x;
			q.push_back(BFSNode{
				.pos = pos,
				.length = 0,
			});

			res[pos] = 0;
		}
	}

	while(q.size() > 0 ) {
		auto[pos, length] = q.front(); q.pop_front();

		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			int newPos = edges[pos][dir];
			
			int newY = newPos / m;
			int newX = newPos % m;

			if(grid[newY][newX] == 'S') {
				grid[newY][newX] = 'X';
				continue;
			}

			if(grid[newY][newX] != '.' && grid[newY][newX] != '@') continue;

			grid[newY][newX] = 'X';
			res[newPos] = length + 1;
			q.push_back(BFSNode{
				.pos = newPos,
				.length = length + 1
			});
		}
	}

	return res;
}

struct NodeComparator
{
	bool operator()(const BroadcastNode& l, const BroadcastNode& r) const { 
		return l.priority > r.priority;
	}
};

void buildLocalTables(
	const grid_t& grid,
	const edge_t& edges,
	const std::vector<int>& startPositions,
	const std::vector<int>& goalPositions,
	const std::vector<int>& distances,
	std::vector<std::vector<std::array<int, 4>>>& localEdges,
	std::vector<std::vector<std::uint8_t>>& isGoal,
	std::vector<std::vector<int>>& distToGoal
) {
	int m = static_cast<int>(grid[0].size());
	int numRobots = static_cast<int>(startPositions.size());

	localEdges.resize(numRobots);
	isGoal.resize(numRobots);
	distToGoal.resize(numRobots);

	for (int r = 0; r < numRobots; r++) {
		int startY = startPositions[r] / m, startX = startPositions[r] % m;
		int goalY = goalPositions[r] / m,  goalX = goalPositions[r] % m;

		int w = goalX - startX + 1;
		int h = goalY - startY + 1;
		int size = w * h;

		localEdges[r] = std::vector<std::array<int,4>>(size, std::array<int,4>{});
		isGoal[r] = std::vector<uint8_t>(size, 0);
		distToGoal[r]= std::vector<int>(size, 1'000'000'000);

		int goalLocal = (goalY - startY) * w + (goalX - startX);
		isGoal[r][goalLocal] = 1;

		std::vector<std::vector<int>> rev(size);
		for (int localY = 0; localY < h; localY++) {
			for (int localX = 0; localX < w; localX++) {
				int pos = localY * w + localX;
				int globalPos = (startY + localY) * m + (startX + localX);

				for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
					int globalNext = edges[globalPos][dir];
					int next = ((globalNext / m) - startY) * w + ((globalNext % m) - startX);
					localEdges[r][pos][dir] = next;
				}
				distToGoal[r][pos] = distances[globalPos];
			}
		}
	}
}


int allWalkGrid(grid_t& grid) {
	int n = grid.size();
	int m = grid[0].size();

	auto edges = generateEdges(grid);
	auto distances = findDistances(grid, edges);

	std::vector<int> startPositions;
	std::vector<int> goals;
	for(int y = 1; y < n; y++) {
		for(int x = 1; x < m; x++) {
			if(grid[y][x] == '@') {
				startPositions.push_back(y * m + x);
			} else if (grid[y][x] == 'S') {
				goals.push_back(y * m + x);
			}
		}
	}

	const int bitCount = 64 / startPositions.size();
	
	std::uint64_t start = 0;
	const std::uint64_t mask  = (1ULL << bitCount)  -1;
	
	std::unordered_map<std::uint64_t, int> bestLen;
	bestLen.reserve(1000000);
	bestLen[0] = 0;

	std::priority_queue<BroadcastNode, std::vector<BroadcastNode>, NodeComparator> q;
	q.emplace(
		0,
		0,
		0
	);
	std::vector<std::vector<std::array<int, 4>>> localEdges;
	std::vector<std::vector<std::uint8_t>> isGoal;
	std::vector<std::vector<int>> distToGoal;

	buildLocalTables(
		grid,
		edges,
		startPositions,
		goals,
		distances,
		localEdges,
		isGoal,
		distToGoal
	);

	int bestDistance = 1'000'000'000;

	while (!q.empty()) {
		auto [positions, length, priority] = q.top(); q.pop();
		if(priority >= bestDistance) break; 

		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			bool done = true;
			int maxDistance = 0;

			std::uint64_t newPosition = 0;

			for (int r = 0; r < startPositions.size(); r++) {
				int localPos = (positions >> (r * bitCount)) & mask;
				int newPos = localEdges[r][localPos][dir];

				if(!isGoal[r][newPos]) {
					done = false;
				}

				maxDistance = std::max(maxDistance, distToGoal[r][newPos]);
				newPosition |= static_cast<std::uint64_t>(newPos) << (r * bitCount);
			}

			if(done) {
				bestDistance = std::min(bestDistance, length + 1);
				break;  
			}

			
			auto it = bestLen.find(newPosition);
			if(it == bestLen.end() || it->second > length + 1) {
				bestLen[newPosition] = length + 1;
				q.emplace(
					newPosition,
					length + 1,
					maxDistance + length + 1		
				);
			}
		}
	}

	return bestDistance;
}

void part2(std::vector<grid_t>& grids) {
	long long prod = 1;

	for(auto& grid : grids) {
		int res = allWalkGrid(grid);
		prod *= res;
		std::cout << res << std::endl;
		printGrid(grid);
	}

	std::cout << "Part 2: " << prod << std::endl;
}

int main() {
	std::vector<grid_t> grids;

	std::string line;
	grid_t curGrid;
	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") {
			grids.push_back(std::move(curGrid));
			curGrid = grid_t();
			continue;
		}

		curGrid.push_back(line);
	}
	grids.push_back(curGrid);

	part1(grids);
	part2(grids);

	return 0;
}
