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

// acc' = acc + X => acc = acc' - X
// acc' = X - acc => acc = X - acc'

int64_t reverseApply(const Instruction& i, int64_t val) {
	if (i.op == Op::PLUS) {
		return val - i.val;
	} else {
		return i.val - val;
	}
}

// DOESN'T WORK NEED TO SOMEHOW COMPACT THE LISTS FOR EACH LOOP
// PROBABLY USING INTERVALS IN SOME SENSE IT SEEMS MUST OF VALID NUMBERS
// ARE CONTIGUOUS
void part2(const std::vector<Instruction>& ins) {
	std::vector<int64_t> current_vals{2026};
	std::vector<int64_t> next_vals;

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

			if(i.cond->less && val >= i.cond->val) { 
				next_vals.push_back(val);
			} else if (!i.cond->less && val <= i.cond->val) {
				next_vals.push_back(val);
			}

			// Otherwise find value that creates val and check if it passes condition
			auto candidate = reverseApply(i, val);
			if(checkCond(i.cond, candidate)) {
				next_vals.push_back(candidate);
			}
		}

		std::swap(current_vals, next_vals);
		next_vals.clear();
	}

	for(auto val : current_vals) {
		std::cout << val << ", ";
	}
	std::cout << "\nPart 2: " << current_vals.size() << std::endl;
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
