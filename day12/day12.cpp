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
#include<optional>
#include<limits>

using grid_t = std::vector<std::string>;
using p_t  = std::pair<int,int>;

enum Direction : int {
	NORTH = 0, 
	EAST,
	SOUTH,
	WEST,

	LAST
};

constexpr int64_t INF = std::numeric_limits<int64_t>::max();

constexpr int dirs[]{
	-1, 0, 1, 0, -1
};

inline Direction opposite(Direction dir) {
	if (dir == NORTH) return SOUTH;
	if (dir == SOUTH) return NORTH;
	if (dir == WEST) return EAST;
	return WEST;
}

inline bool inBounds(const int y, const int x, const int n, const int m) {
	return y >= 0 && x >= 0 && y < n && x < m;
}

struct Room {
	grid_t recursive;
	grid_t mundane;
};
using room_map_t = std::unordered_map<char, Room>;

using dist_matrix_t = std::array<std::array<int64_t, LAST>,LAST>;
using dist_map_t = std::unordered_map<char, std::vector<dist_matrix_t>>;

struct BFSNode {
	int y;
	int x;
	int length;
};

p_t findMiddleFromDir(Direction dir, int n, int m) {
	if (dir == NORTH) return {0, m / 2};
	if (dir == EAST) return {n / 2, m - 1};
	if (dir == WEST) return {n / 2, 0};
	return {n -1, m / 2}; // South
}

int64_t mundaneBFS(grid_t mundane, p_t start, p_t end) {

	int n = mundane.size();
	int m = mundane[0].size();

	std::vector<BFSNode> q;
	q.reserve(m * n);
	q.emplace_back(start.first, start.second, 1);
	
	int head = 0;

	while(head < q.size()) {
		auto [y, x, length] = q[head++];

		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			int newY = y + dirs[dir];
			int newX = x + dirs[dir + 1];

			if(newY == end.first && newX == end.second) return length + 1; // we return the number of nodes the not the edges in the path

			if(!inBounds(newY, newX, n, m) || mundane[newY][newX] != '.') continue;

			mundane[newY][newX] = 'X'; 

			q.emplace_back(
				newY,
				newX,
				length + 1
			);
		}
	}

	return -1; // impossible
}


struct DjikstraNode {
	uint32_t pos;
	Direction from;
	int64_t length;
};


struct NodeComparator
{
	bool operator()(const DjikstraNode& l, const DjikstraNode& r) const { 
		return l.length > r.length;
	}
};


int64_t recursiveDjikstra(grid_t recursive, dist_map_t& distMap, int depth, Direction from, Direction to) {
	int n = recursive.size();
	int m = recursive[0].size();

	auto [startY, startX] = findMiddleFromDir(from, n, m);
	auto [endY, endX] = findMiddleFromDir(to, n, m);

	// move end one off screen
	endY = endY + dirs[to];
	endX = endX + dirs[to + 1];

	std::priority_queue<DjikstraNode, std::vector<DjikstraNode>, NodeComparator>q;
	std::unordered_map<uint32_t, int64_t> lengthMap;

	uint32_t pos = (startY * m + startX) ;
	lengthMap[(pos << 3) | opposite(from)] = 0;
	q.emplace(
		pos,
		from,
		0
	);

	int64_t best = INF;

	while(!q.empty()) {
		auto [pos, from, length] = q.top(); q.pop();

		if(length >= best) return best; // impossible to have another entry in queue be better

		int y = pos / m;
		int x = pos % m;
		
		char subRoom = recursive[y][x];
		
		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			if (dir == from) continue; // if we try to move back ignore


			int64_t stepCost = distMap[subRoom][depth - 1][from][dir];
			if(stepCost == -1) continue;

			int newY = y + dirs[dir];
			int newX = x + dirs[dir + 1];

			int64_t newLength = length + stepCost;

			if(newY == endY && newX == endX)
			{
				best = std::min(best, newLength);
				continue;
			}

			if(!inBounds(newY, newX, n, m)) continue;

			uint32_t newPosition = newY * m + newX ;
			uint32_t hash = (newPosition << 3) | dir;

			auto it = lengthMap.find(hash);
			if(it == lengthMap.end() || it->second > newLength) {
				lengthMap[hash] = newLength;
				q.emplace(
					newPosition,
					opposite(dir),
					newLength		
				);
			}
		}
	}

	return best == INF ? -1 : best;
}

void findDistance(room_map_t& rooms, dist_map_t& distMap, int depth) {
	if(depth == 0) {
		for(const auto& [id, room] : rooms) {
			dist_matrix_t distMatrix;
			int n = room.mundane.size();
			int m = room.mundane[0].size();
			
			for (Direction dir1 = NORTH; dir1 != LAST; dir1 = static_cast<Direction>(dir1 + 1)) {
				for (Direction dir2 = static_cast<Direction>(dir1 + 1); dir2 != LAST; dir2 = static_cast<Direction>(dir2 + 1)) {
					auto start = findMiddleFromDir(dir1, n, m);
					auto end = findMiddleFromDir(dir2, n, m);

					auto res = mundaneBFS(room.mundane, start, end);

					distMatrix[dir1][dir2] = res;
					distMatrix[dir2][dir1] = res;
				}
				distMatrix[dir1][dir1] = -1;
			}

			distMap[id].push_back(std::move(distMatrix));
		}

		return;
	}

	// use djikstra 
	for(const auto& [id, room] : rooms) {
		dist_matrix_t distMatrix;
		int n = room.mundane.size();
		int m = room.mundane[0].size();

		for (Direction dir1 = NORTH; dir1 != LAST; dir1 = static_cast<Direction>(dir1 + 1)) {
			for (Direction dir2 = NORTH; dir2 != LAST; dir2 = static_cast<Direction>(dir2 + 1)) {
				if (dir1 == dir2) {
					distMatrix[dir1][dir1] = -1;
					continue;
				}

				auto res = recursiveDjikstra(room.recursive, distMap, depth, dir1, dir2);

				distMatrix[dir1][dir2] = res;
			}
		}

		distMap[id].push_back(std::move(distMatrix));
	}
}

struct FinalNode {
	char room;
	int depth;
	Direction from;
	uint32_t pos; 
	int64_t length;
};

struct FinalNodeComparator
{
	bool operator()(const FinalNode& l, const FinalNode& r) const { 
		return l.length > r.length;
	}
};

inline uint64_t packFinalNode(const FinalNode& node) {
	uint64_t h = node.room; 
	h = (h << 8) | node.depth; 
	h = (h << 8) | node.from; 
	h = (h << 16) | node.pos; 

	return h;
}

int64_t solveFinalLayer(room_map_t& rooms, dist_map_t& distMap, char root, int targetDepth = 9) {
	std::priority_queue<FinalNode, std::vector<FinalNode>, FinalNodeComparator> q;
	std::unordered_map<uint64_t, int64_t> lengthMap;

	int n = rooms[root].recursive.size();
	int m = rooms[root].recursive[0].size();

	auto pushState = [&](char room, int depth, Direction from, uint32_t pos, int64_t length) {
		FinalNode node {
			room,
			depth,
			from,
			pos,
			length
		};

		auto h = packFinalNode(node);
		auto it = lengthMap.find(h);
		if(it == lengthMap.end() || it->second > length) {
			lengthMap[h] = length;
			q.push(node);
		}
	};

	// push left most column in every room at depth 1, make them move up until they reach depth = targetDepth
	// then we move to last column in target room
	for(const auto& [id, room] : rooms) {
		for(int y  = 0; y < n; y++) {
			pushState(id, 1, WEST, y * m, 0);
		}
	}

	std::vector<std::array<int64_t, LAST>> lastColumn(n);
	for (auto& row : lastColumn) {
		row.fill(INF);
	}

	while(!q.empty()) {
		auto node = q.top(); q.pop();
		auto [room, depth, from, pos, length] = node;

		if(length > lengthMap[packFinalNode(node)]) continue;

		int y = pos / m;
		int x = pos % m;

		if(room == root && depth == targetDepth && x == m-1) {
			lastColumn[y][from] = std::min(lastColumn[y][from], length);
		}

		char subRoom = rooms[room].recursive[y][x];

		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			if(dir == from) continue;

			int64_t stepCost = distMap[subRoom][depth - 1][from][dir];
			if(stepCost == -1) continue;

			int newY = y + dirs[dir];
			int newX = x + dirs[dir + 1];

			uint32_t newPos = newY * m + newX;
			int64_t newLen = length + stepCost;

			if(inBounds(newY, newX, n, m)) {
				pushState(room, depth, opposite(dir), newPos, newLen);
				continue;
			}

			// moved out through portal
			if(findMiddleFromDir(dir, n, m) != p_t{y, x}) continue;

			if(depth >= targetDepth) continue;

			// need to find all possible nodes in higher depths to add.
			for (const auto& [parentID, parent] : rooms) {
				for (int py = 0; py < n; ++py) {
					if (parent.recursive[py][0] != room) continue;

					int parentY = py + dirs[dir];
					int parentX = 0 + dirs[dir + 1];

					if (inBounds(parentY, parentX, n, m)) {
						uint32_t parentPos = parentY * m + parentX;
						pushState(parentID, depth + 1, opposite(dir), parentPos, newLen);
					}
				}
			}
		}
	}

	// now make the right-most column move down in layers again
	lengthMap.clear();
	q = std::priority_queue<FinalNode, std::vector<FinalNode>, FinalNodeComparator>();

	for (int y = 0; y < n; y++) {
		for (Direction from = NORTH; from != LAST; from = static_cast<Direction>(from + 1)) {
			if (lastColumn[y][from] < INF) {
				pushState(root, targetDepth, from, y * m + (m - 1), lastColumn[y][from]);
			}
		}
	}

	int64_t bestTile = INF;
	while(!q.empty()) {
		auto node = q.top(); q.pop();
		auto [room, depth, from, pos, length] = node;

		if(length > lengthMap[packFinalNode(node)]) continue;
		if(length >= bestTile) break;

		int y = pos / m;
		int x = pos % m;

		char subRoom = rooms[room].recursive[y][x];

		if(x == m - 1 && from != EAST) {
			if(depth == 1) {
				int64_t exitCost = distMap.at(subRoom)[0][from][EAST];
                if (exitCost != -1) {
                    bestTile = std::min(bestTile, length + exitCost);
                }
			} else {
				auto [midY, midX] = findMiddleFromDir(from, n, m);
				uint32_t midPos = midY * m + midX;
				pushState(subRoom, depth - 1, from, midPos, length);
			}
		}

		for (Direction dir = NORTH; dir != LAST; dir = static_cast<Direction>(dir + 1)) {
			if(dir == from) continue;

			int64_t stepCost = distMap[subRoom][depth - 1][from][dir];
			if(stepCost == -1) continue;

			int newY = y + dirs[dir];
			int newX = x + dirs[dir + 1];

			uint32_t newPos = newY * m + newX;
			int64_t newLen = length + stepCost;

			if(inBounds(newY, newX, n, m)) {
				pushState(room, depth, opposite(dir), newPos, newLen);
			}
		}
	}

	return bestTile - 1;
}

void solve(room_map_t& rooms) {
    dist_map_t distMap;
    for (int i = 0; i < 9; ++i) {
        findDistance(rooms, distMap, i);
    }
    std::cout << "Result: " << solveFinalLayer(rooms, distMap, 'T') << '\n';
}

int main() {
	std::unordered_map<char, Room> rooms;
	std::string line;

	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") continue;

		auto charPos = line.find_first_of('"');
		char id = line[charPos + 1];

		getline(std::cin, line); // skip empty line

		grid_t recursive;
		while(std::getline(std::cin, line)) {
			if(line.empty() || line == "") break;

			recursive.push_back(std::move(line));
		}

		grid_t mundane;
		mundane.reserve(recursive.size());
		while(std::getline(std::cin, line)) {
			if(line.empty() || line == "") break;

			mundane.push_back(std::move(line));
		}

		rooms[id] = {
			std::move(recursive),
			std::move(mundane)
		};
	}

	solve(rooms);

	return 0;
}
