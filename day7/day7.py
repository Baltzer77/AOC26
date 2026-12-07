import sympy

ats = []
betweens = []
froms = []

variables = set()

while True:
    in_str = input().strip()

    if in_str == "??":
        break

    a, rhs = in_str.split(" is ", 1)
    variables.add(a)

    if rhs.startswith("at "):
        x, y = map(int, rhs[3:].split(","))
        ats.append((a, x, y))

    elif rhs.startswith("between "):
        b, c = rhs[8:].split(" and ")
        variables.update([b, c])
        betweens.append((a, b, c))

    elif " from " in rhs:
        coords, b = rhs.split(" from ")
        x, y = map(int, coords.split(","))

        variables.add(b)
        froms.append((a, b, x, y))

variables = list(variables)

symbols = {
    v: sympy.Symbol(v, integer=True)
    for v in variables
}

equations_x = []
equations_y = []

for a, b, c in betweens:
    equations_x.append(
        sympy.Eq(symbols[b] + symbols[c], 2 * symbols[a])
    )
    equations_y.append(
        sympy.Eq(symbols[b] + symbols[c], 2 * symbols[a])
    )

for a, x, y in ats:
    equations_x.append(sympy.Eq(symbols[a], x))
    equations_y.append(sympy.Eq(symbols[a], y))

for a, b, x, y in froms:
    equations_x.append(
        sympy.Eq(symbols[a], symbols[b] + x)
    )
    equations_y.append(
        sympy.Eq(symbols[a], symbols[b] + y)
    )

sol_x = sympy.linsolve(
    [eq.lhs - eq.rhs for eq in equations_x],
    [symbols[v] for v in variables]
)

sol_y = sympy.linsolve(
    [eq.lhs - eq.rhs for eq in equations_y],
    [symbols[v] for v in variables]
)


sol_x = next(iter(sol_x), None)
sol_y = next(iter(sol_y), None)

if sol_x is None:
    print("No solution for X")
else:
    for i, var in enumerate(variables):
        print(f"{var}: {sol_x[i]}, {sol_y[i]}")
