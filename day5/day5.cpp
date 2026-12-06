#include<iostream>
#include<vector>
#include<string>
#include<unordered_map>

enum class OperationCode {
	Num = 0,
	Mul,
	Div,
	Substitute,
	Oct,
	Backspace
};

struct Operation {
	OperationCode code;

	std::string a; 
	std::string b;
};


Operation parseOp(const std::string& op) {
	std::cout << "Parsing op: " << op << std::endl; 
	auto arrowPos = op.find("->");
	
	if(arrowPos != std::string::npos) {
		auto a= op.substr(0, arrowPos);
		auto b= op.substr(arrowPos + 2, op.size() - arrowPos - 2);

		return Operation {
			.code = OperationCode::Substitute,
			.a = a,
			.b = b
		};
	} 

	auto starPos = op.find("*");
	if(starPos != std::string::npos) {
		auto a = op.substr(starPos + 1, op.size() - starPos - 1);

		return Operation {
			.code = OperationCode::Mul,
			.a = a
		};
	}

	auto slashPos = op.find("/");
	if(slashPos != std::string::npos) {
		auto a = op.substr(slashPos + 1, op.size() - slashPos - 1);

		return Operation {
			.code = OperationCode::Div,
			.a = a
		};
	}

	auto octPos = op.find("oct");
	if(octPos != std::string::npos) {
		return Operation {
			.code = OperationCode::Oct
		};
	}

	auto bkspPos = op.find("bksp");
	if(bkspPos != std::string::npos) {
		return Operation {
			.code = OperationCode::Backspace
		};
	}


	return Operation {
		.code = OperationCode::Num,
		.a = op
	};
}

std::string opToString(const Operation& op) {
	std::string res;
	switch (op.code) {
	case OperationCode::Num:
		return "Num: " + op.a;
	case OperationCode::Backspace:
		return "BackSpace";
	case OperationCode::Div:
		return "Div: " + op.a;
	case OperationCode::Mul:
		return "Mul: " + op.a;
	case OperationCode::Oct:
		return "Oct";
	case OperationCode::Substitute:
		return op.a + "->" + op.b;
	}

}

std::string applyOp(const std::string& val, const Operation& op) {
	switch (op.code)
	{
	case OperationCode::Num:
		if(val == "0") {
			return op.a;
		}
		return val + op.a;
	case OperationCode::Backspace:
		if(val.size() == 1) return "0";
		return val.substr(0, val.size() - 1);
	case OperationCode::Div: {
		long long val_as_num = std::stoi(val);
		long a = std::stoi(op.a);
		return std::to_string(val_as_num / a);
	}
	case OperationCode::Mul: {
		long long val_as_num = std::stoi(val);
		long a = std::stoi(op.a);
		return std::to_string(val_as_num * a);
	}
	case OperationCode::Substitute:
	{
		std::string res;
		auto prevPos = 0;
		auto pos = val.find(op.a);
		while(pos != std::string::npos) {
			res += val.substr(prevPos, pos - prevPos);
			res += op.b;

			prevPos = pos + op.b.size();
			pos = val.find(op.a, prevPos);		
		}
		res += val.substr(prevPos);

		return res;
	}
	case OperationCode::Oct:
	{
		if(val == "0") return "0";
		std::string res;
		long long val_as_num = std::stoi(val);

		while(val_as_num > 0) {
			res.insert(0, std::to_string(val_as_num % 8));		
			val_as_num /= 8;
		}

		return res;
	}
	default:
		break;
	}

	return val;
}

void solve(
	const std::vector<Operation>& ops,
	std::unordered_map<std::string, int>& seen,
	const std::string& val,
	int depth
) {
	if(seen.find(val) != seen.end()) {
		if(seen[val] <= depth) {
			return;
		}
	}

	//if(depth > 3) {
		//return;
	//}

	seen.insert_or_assign(val, depth);

	for(const auto& op : ops) {
		//std::cout << "Op: " << opToString(op) << std::endl;
		//std::cout << "Before: " << val << std::endl;
		auto res = applyOp(val, op);
		if(res.size() > 4) continue;

		solve(ops, seen, res, depth + 1);
	}
}


long long part1(const std::vector<Operation>& ops) {
	std::unordered_map<std::string,int> seen;
	std::string start = "0";
	solve(ops, seen, start, 0);


	long long sum = 0;
	for(const auto& p : seen) {
		sum += std::stoi(p.first);
	}

	return sum;
}

int main() {
	std::string line;
	std::getline(std::cin, line);

	auto pos = line.find_first_of('[');
	std::vector<Operation> ops;

	while(pos != std::string::npos) {
		auto end = line.find_first_of(']', pos);

		if(end == std::string::npos) {
			break;
		}

		ops.push_back(
			parseOp(line.substr(pos + 1, end - pos - 1))
		);

		pos = line.find_first_of('[', end);
	}


	std::cout << part1(ops) << std::endl;

	

	
	return 0;
}
