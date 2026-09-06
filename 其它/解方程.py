import sympy as sp
import sys
import re
from sympy.parsing.sympy_parser import (
    parse_expr,
    implicit_multiplication_application,
    standard_transformations,
    convert_xor,
)

# 包含隐式乘法和 ^ 转 ** 的转换规则
transformations = standard_transformations + (
    implicit_multiplication_application,
    convert_xor,
)

def parse_equation(eq_str):
    if '=' in eq_str:
        left, right = eq_str.split('=', 1)
        expr_str = f"({left.strip()}) - ({right.strip()})"
    else:
        expr_str = eq_str.strip()
    try:
        expr = parse_expr(expr_str, transformations=transformations)
    except Exception as e:
        raise ValueError(f"无法解析表达式: {eq_str}, 错误: {e}")
    return expr

def get_unknowns(expressions):
    unknowns = set()
    for expr in expressions:
        unknowns.update(expr.free_symbols)
    return list(unknowns)

def main():
    equations = []
    i = 1
    while True:
        inp = input(f"输入方程 {i} (直接回车结束输入): ")
        if not inp.strip():
            break
        try:
            eq_expr = parse_equation(inp)
            equations.append(eq_expr)
            i += 1
        except ValueError as e:
            print(f"错误: {e}")
            continue

    if not equations:
        print("未输入任何方程。")
        return

    unknowns = get_unknowns(equations)
    unknowns.sort(key=lambda x: str(x))
    solution = sp.solve(equations, unknowns, dict=True)

    if solution:
        print(f"有{len(solution)}个解:")
        for j, sol in enumerate(solution, 1):
            print(f"解{j}:")
            for key, val in sol.items():
                print(f"  {key}={val}")
    else:
        print("无解或无法求出显式解。")


if __name__ == "__main__":
    while True:
	    main()
	    input()
	    sys.stdout.write('\033[H\033[J')
	    sys.stdout.flush()
