WORDS = ["one", "two", "three", "four", "five", "six", "seven", "eight", "nine"]
TOKENS: dict[str, int] = {w: i for i, w in enumerate(WORDS, start=1)} | {
    str(i): i for i in range(1, 10)
}


def digits_in(line: str) -> list[int]:
    """Scan every index so overlapping words like 'eightwo' yield both 8 and 2."""
    found: list[int] = []
    for i in range(len(line)):
        for token, value in TOKENS.items():
            if line.startswith(token, i):
                found.append(value)
                break
    return found


def calibration_value(line: str) -> int:
    digits = digits_in(line)
    return digits[0] * 10 + digits[-1] if digits else 0


def main():
    with open("input.txt") as file:
        print(sum(calibration_value(line) for line in file))


if __name__ == "__main__":
    main()
