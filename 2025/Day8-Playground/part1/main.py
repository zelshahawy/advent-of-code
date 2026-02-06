from union_find import UnionFind
from collections import Counter

K: int = 1000


def find_distance(point1: tuple[int, int, int], point2: tuple[int, int, int]) -> float:
    x1, y1, z1 = point1
    x2, y2, z2 = point2

    dx, dy, dz = x1 - x2, y1 - y2, z1 - z2
    return dx * dx + dy * dy + dz * dz


def get_points(file_name: str) -> list[tuple[int, int, int]]:
    points: list[tuple[int, int, int]] = []
    with open(file_name, "r") as f:
        for line in f:
            x, y, z = map(int, line.split(","))
            points.append((x, y, z))
    return points


def main():
    points = get_points("inputs.txt")
    pairs_with_dist: list[tuple[float, int, int]] = []
    n = len(points)
    for i in range(n):
        for j in range(i + 1, n):
            pairs_with_dist.append((find_distance(points[i], points[j]), i, j))
    pairs_with_dist.sort(key=lambda t: t[0])

    union_find = UnionFind(n)
    for _, i, j in pairs_with_dist[:K]:
        _ = union_find.union(i, j)

    roots = [union_find.find(i) for i in range(n)]
    counts = Counter(roots)
    largest3 = sorted(counts.values(), reverse=True)[:3]

    result: int = largest3[0] * largest3[1] * largest3[2]
    print(result)


if __name__ == "__main__":
    main()
