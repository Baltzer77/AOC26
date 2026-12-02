#include<iostream>
#include<unordered_map>
#include<vector>
#include<algorithm>


long long moveRobot(const std::vector<char>& orders) {
	constexpr std::string_view waypoints = "roygbv";

	long long count = 0;
	char position = 'r';
	for(int i = 0; i < orders.size(); i++) {
		char newPos = orders[i];
		int position_index = waypoints.find(position);
		int end_index = waypoints.find(newPos); 
		
		if (end_index > position_index) {
			count += end_index -position_index;
		} else if(end_index < position_index) {
			count += waypoints.size() - position_index + end_index;
		} else {
			count += waypoints.size();
		}
		position = newPos;
	}

	return count;
}


int main() {
	std::string line;
	std::getline(std::cin, line);

	std::vector<char> orders(line.begin(), line.end());

	// part 1
	std::cout << moveRobot(orders) << std::endl;

	constexpr std::string_view sorting_order = "rvbgyo";
	std::sort(orders.begin(), orders.end(), [&](char a, char b) {
		return sorting_order.find(a) < sorting_order.find(b);
	});

	//part2
	std::cout << moveRobot(orders) << std::endl;

	
	return 0;
}
