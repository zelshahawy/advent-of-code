import math

Token = int | str


def read_grid(path: str) -> list[str]:
    with open(path, "r") as f:
        lines = [line.rstrip("\n") for line in f]
    width = max(len(line) for line in lines)
    return [line.ljust(width) for line in lines]


def is_blank_column(grid: list[str], c: int) -> bool:
    return all(row[c] == " " for row in grid)


def split_problems(grid: list[str]) -> list[tuple[int, int]]:
    width = len(grid[0])
    problems: list[tuple[int, int]] = []
    c = 0
    while c < width:
        if is_blank_column(grid, c):
            c += 1
            continue
        start = c
        while c < width and not is_blank_column(grid, c):
            c += 1
        problems.append((start, c))
    return problems


def column_number(grid: list[str], col: int) -> int:
    digits = [grid[r][col] for r in range(len(grid) - 1) if grid[r][col].isdigit()]
    return int("".join(digits))


def eval_problem(grid: list[str], start: int, end: int) -> int:
    op_row = grid[-1]
    ops = {op_row[c] for c in range(start, end) if op_row[c] in {"+", "*"}}
    if len(ops) != 1:
        raise ValueError("Expected exactly one operator per problem")
    op = next(iter(ops))
    nums = [column_number(grid, c) for c in range(end - 1, start - 1, -1)]
    return sum(nums) if op == "+" else math.prod(nums)


def main() -> None:
    grid = read_grid("input.txt")
    total = sum(eval_problem(grid, s, e) for s, e in split_problems(grid))
    print(total)


if __name__ == "__main__":
    main()
