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

enum class Op {
	PLUS,
	MINUS
};

struct Conditional {
	bool less;
	
	int64_t val;
};

struct Instruction {
	std::optional<Conditional> cond;

	int64_t val;
	Op op;
};


// always assume form acc = 
Instruction parseLine(const std::string& line) {
	constexpr std::string_view start_str = "acc = ";
	constexpr std::string_view acc_str = "acc + ";
	constexpr std::string_view if_str = "if acc "; 

	auto l = line.substr(start_str.size());

	int64_t val;
	Op op;

	std::stringstream ss{l}; 
	if(l.starts_with(acc_str)) {
		ss.ignore(acc_str.size()) >> val;
		op = Op::PLUS;
	} else {
		ss >> val;
		op = Op::MINUS;
	}

	std::optional<Conditional> cond; 
	auto pos = l.find(if_str);
	if(pos != std::string::npos) {
		Conditional c;
		auto comp_pos = l.find('<' , pos + if_str.size());
		if(comp_pos != std::string::npos) {
			c.less = true;
		} else {
			c.less = false;
			comp_pos = l.find('>' , pos + if_str.size());
		}

		c.val = std::stoll(l.substr(comp_pos + 1));

		cond = c;
	}

	return Instruction {
		.cond = cond,
		.val = val,
		.op = op
	};
} 

bool checkCond(const std::optional<Conditional>& cond, int64_t acc) {
	if(!cond) return true;

	if(cond->less) {
		return acc < cond->val;
	} else {
		return acc > cond->val;
	}
}

void part1(const std::vector<Instruction>& ins) {
	int64_t acc = 2026;

	for(const auto& i : ins) {
		if (!checkCond(i.cond, acc)) {
			continue;
		}

		if(i.op == Op::PLUS) {
			acc = acc + i.val;
		} else {
			acc = i.val - acc;
		}
	}

	std::cout << "Part 1: " << acc << std::endl;
}

struct Interval {
	int64_t low;
	int64_t high;
};
// acc' = acc + X => acc = acc' - X
// acc' = X - acc => acc = X - acc'

Interval reverseApply(const Instruction& i, Interval val) {
	if (i.op == Op::PLUS) {
		return {val.low - i.val, val.high - i.val};
	} else {
		return {i.val - val.high, i.val - val.low}; 
	}
}

void printIntervals(const std::vector<Interval>& intervals) {
	for(auto [low, high] : intervals) {
		std::cout << "[" << low <<  ", " <<  high << "], ";
	}
	std::cout << std::endl;
}

void part2(const std::vector<Instruction>& ins) {
	std::vector<Interval> current_vals{{2026, 2026}};
	std::vector<Interval> next_vals;

	for (int idx = ins.size() - 1; idx>= 0; idx--) {
		auto& i = ins[idx];

		for(auto val : current_vals) {
			if(!i.cond) { // if no condition each val maps to previous val
				next_vals.push_back(
					reverseApply(i, val)
				);
				continue;
			}

			// if cond we need to check if val breaks cond then add val.
			if(i.cond->less && val.high >= i.cond->val) { 
				auto low = i.cond->val > val.low ? i.cond->val : val.low;
				next_vals.emplace_back(low, val.high);
			} else if (!i.cond->less && val.low <= i.cond->val) {
				auto high = i.cond->val < val.high ? i.cond->val : val.high;
				next_vals.emplace_back(val.low, high);
			}

			// Otherwise find value that creates val and check if it passes condition
			auto candidate = reverseApply(i, val);
			if(i.cond->less) {
				if(candidate.high < i.cond->val) {
					next_vals.push_back(candidate);
				} else if(candidate.low < i.cond->val) {
					next_vals.emplace_back(candidate.low, i.cond->val - 1);
				}
			} else {
				if(candidate.low > i.cond->val) {
					next_vals.push_back(candidate);
				} else if(candidate.high > i.cond->val) {
					next_vals.emplace_back(i.cond->val + 1, candidate.high);
				}
			}
		}

		std::swap(current_vals, next_vals);
		next_vals.clear();

		std::sort(current_vals.begin(), current_vals.end(), [](const Interval& a, const Interval& b) {
			return a.low < b.low;
		});

		// merge
		int64_t cur_highest = current_vals[0].high;
		int64_t cur_lowest = current_vals[0].low;
		std::vector<Interval> res;

		for(int i = 1; i < current_vals.size(); i++) {
			if (current_vals[i].low > cur_highest + 1) {
				res.emplace_back(cur_lowest, cur_highest);
				cur_lowest = current_vals[i].low;
				cur_highest = current_vals[i].high;
			} else {
				cur_highest = std::max(cur_highest, current_vals[i].high);
			}
		}

		res.emplace_back(cur_lowest, cur_highest);
		current_vals = std::move(res);
	}

	int64_t count = 0; 
	for(auto [low, high] : current_vals) {
		count += high - low + 1; 
	}
	std::cout << "Part 2: " << count << std::endl;
}

int main() {
	std::vector<Instruction> ins;
	std::string line;

	while(std::getline(std::cin, line)) {
		if(line.empty() || line == "") break;

		ins.push_back(
			parseLine(line)
		);
	}

	part1(ins);
	part2(ins);

	return 0;
}
