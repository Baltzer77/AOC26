#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>
#include<sstream>
#include<unordered_set>
#include<deque>
#include<algorithm>
#include<optional>

using p_t = std::pair<int,int>;
using alias_t = std::unordered_map<std::string, std::unordered_set<std::string>>;
using seen_t = std::unordered_set<std::string>;

enum class RuleType {
	AT =0,
	FROM,
	BETWEEN,
	ALIAS,
	AFTER // know center and other point can deduce last point in between relation
};

struct Rule {
	RuleType type;
	p_t value{0,0};
	std::string a = "";
	std::string b = "";

	bool operator==(const Rule& other) {
		return type == other.type && value == other.value
		 && ((a == other.a && b == other.b)
			|| (type == RuleType::BETWEEN && a == other.b && b == other.a));
	} 
};

using graph_t = std::unordered_map<std::string, std::vector<Rule>>;

// of form "is ..."
Rule parseLine(const std::string& line) {
	auto atPos = line.find("at");
	if(atPos != std::string::npos) {
		std::stringstream ss{line.substr(atPos + 2)};
		int x, y; 
		char g;
		ss >> x >> g >> y;

		return Rule {
			.type = RuleType::AT, 
			.value = {x, y}
		};
	}

	constexpr std::string_view between = "between";
	auto betweenPos = line.find(between);
	if(betweenPos != std::string::npos) {
		auto andPos = line.find(" and ");  	

		auto pos = betweenPos + between.size() + 1;
		std::string a = line.substr(pos, andPos - pos);
		pos = andPos + 5;
		std::string b = line.substr(pos); 

		return Rule {
			.type = RuleType::BETWEEN,
			.a = a,
			.b = b 
		};
	}

	auto fromPos = line.find(" from ");

	std::stringstream ss{line.substr(2, fromPos - 2)};
	int x, y; 
	char g;
	ss >> x >> g >> y;

	return Rule {
		.type = RuleType::FROM,
		.value = {x, y},
		.a = line.substr(fromPos + 6),
	};
}

void printSet(const std::unordered_set<std::string>& set) {
	std::cout << "{";
	for(const auto& val : set) {
		std::cout << val << ", ";
	}
	std::cout << "}";
}

void printRule(const Rule& rule) {
	switch (rule.type)
	{
	case RuleType::ALIAS:
		std::cout << "ALIAS: " << rule.a << std::endl;
		break;
	case RuleType::AT:
		std::cout << "AT: " << rule.value.first << ", " << rule.value.second << std::endl;
		break;
	case RuleType::BETWEEN:
		std::cout << "BETWEEN: " << rule.a << ", " << rule.b << std::endl;
		break;
	case RuleType::FROM:
		std::cout << "FROM: " << rule.a << " with offset: " << rule.value.first << ", " << rule.value.second << std::endl;
		break;
	case RuleType::AFTER:
		std::cout << "AFTER: " << rule.a << "->" << rule.b << std::endl;
		break;
	
	default:
		break;
	}
}

void printGraph(const graph_t& graph) {
	for(const auto& elem : graph) {
		std::cout << elem.first << ": ";
		for(const auto& r : elem.second) {
			printRule(r);
		}
	}
}

std::vector<Rule> makeAt(p_t val) {
	return std::vector<Rule> {
		Rule {
			.type = RuleType::AT,
			.value = val
		}
	};
}

using o_t = std::optional<p_t>;



o_t solve(graph_t& graph, const std::string& query, seen_t& seen) {
	//printSet(seen);
	//std::cout << "Query " << query << std::endl;
	const auto& rules = graph[query];

	o_t res; 

	const auto start_solve = [&](const std::string& newQuery) -> o_t {
		auto it = seen.find(newQuery);
		if (it == seen.end()) {
			seen.insert(newQuery);
			auto temp = solve(graph, newQuery, seen);
			seen.erase(newQuery);
			return temp;
		} else {
			return std::nullopt;
		}
	};

	for(const auto& rule : rules) {
		//std::cout << "\t";
		//printRule(rule);

		if(res)
		{
			break;
		}

		switch (rule.type)
		{
		case RuleType::ALIAS:
			res = start_solve(rule.a);
			continue;
		case RuleType::AT:
			return rule.value;
			continue;
		case RuleType::FROM:
		{
			auto origin = start_solve(rule.a);
			if(!origin) continue; 

			res = std::make_pair(origin->first + rule.value.first, origin->second + rule.value.second);
			continue;
		}
		case RuleType::BETWEEN:
		{
			auto a_pos = start_solve(rule.a);
			if(!a_pos) continue;

			auto b_pos = start_solve(rule.b);
			if(!b_pos) continue;

			res= std::make_pair((a_pos->first + b_pos->first) / 2, (a_pos->second + b_pos->second) / 2);
			continue;
		}
		case RuleType::AFTER: 
		{
			auto a_pos = start_solve(rule.a);
			if(!a_pos) continue;

			auto b_pos = start_solve(rule.b);

			if(!b_pos || !a_pos) continue;

			p_t diff = {b_pos->first - a_pos->first, b_pos->second - a_pos->second};
			res = std::make_pair(b_pos->first + diff.first, b_pos->second + diff.second);
		}
		default:
			break;
		}
	}

	return res;
}

void part1(graph_t& graph) {
	seen_t seen{};
	auto res = solve(graph, "SHOVEL", seen);

	if(!res) {
		std::cout << "Failed to find any res" << std::endl;
		return;
	}

	std::cout << "Part 1: " << res->first << "," << res->second << std::endl;
}
void part2(graph_t& graph) {
	seen_t seen;
	auto res = solve(graph, "X", seen);

	printSet(seen);

	if(!res) {
		std::cout << "Failed to find any res" << std::endl;
		return;
	}


	std::cout << "Part 2: " << res->first << "," << res->second << std::endl;
}

void findAliases(graph_t& graph, const std::string& queryString, Rule& queryRule) {
	for(const auto& elem : graph) {
		for(const auto& rule : elem.second) {
			if(rule == queryRule && elem.first != queryString) {
				graph[elem.first].push_back(Rule {
					.type = RuleType::ALIAS,
					.a = queryString
				});
				graph[queryString].push_back(Rule {
					.type = RuleType::ALIAS,
					.a = elem.first
				});
			}
		}
	}
} 

int main() {
	std::string line;
	graph_t graph;

	alias_t betweenAliases;

	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;
		auto pos = line.find_first_of(' ');

		auto left = line.substr(0, pos);
		auto rule =parseLine(line.substr(pos + 1)); 

		if(rule.type == RuleType::BETWEEN) {
			//betweenAliases[left + "-" + rule.a].insert(rule.b);
			//betweenAliases[left + "-" + rule.b].insert(rule.a);

			auto tempRule1 = Rule {
				.type = RuleType::AFTER,
				.a = rule.b,
				.b = left
			};
			auto tempRule2 = Rule {
				.type = RuleType::AFTER,
				.a = rule.a,
				.b = left
			};

			graph[rule.a].push_back(tempRule1);
			graph[rule.b].push_back(tempRule2);

			findAliases(graph, rule.a, tempRule1);
			findAliases(graph, rule.b, tempRule2);
		} else if (rule.type == RuleType::FROM) {
			auto tempRule = Rule {
				.type = RuleType::FROM,
				.value = {-rule.value.first, -rule.value.second},
				.a = left,
			};

			graph[rule.a].push_back(tempRule);
			findAliases(graph, rule.a, tempRule);
		}

		findAliases(graph, left, rule);
		graph[left].push_back(rule);
	}

	for(const auto& [_, set] : betweenAliases) {
		if(set.size() <= 1) continue;

		for(const auto& a : set) {
			for(const auto& b : set) {
				if(a == b) continue;

				graph[a].push_back(Rule {
					.type= RuleType::ALIAS,
					.a = b
				});
				graph[b].push_back(Rule {
					.type= RuleType::ALIAS,
					.a = a
				});
			}
		}
	}

	printGraph(graph);


	seen_t seen;

	seen_t solved;
	size_t lastCount = 0;

	std::vector<std::string> keys;
	keys.reserve(graph.size());
	for (const auto& [key, _] : graph) {
		keys.push_back(key);
	}
	

	for (int i = 0; i < 10; i ++) 
	do {
		lastCount = solved.size();

		for (const auto& key : keys) {
			//if (solved.contains(key)) continue;
			auto res = solve(graph, key, seen);
			if (res) {
				solved.insert(key);
				graph.insert_or_assign(key, makeAt(*res));
			}
		}

	} while(lastCount != solved.size());

	std::cout << solved.size() << " vs. " << graph.size() << std::endl; 
	part1(graph);
	part2(graph);

	//printGraph(graph);

	
	return 0;
}
