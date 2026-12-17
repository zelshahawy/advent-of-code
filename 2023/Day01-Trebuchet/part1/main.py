def calibration_value(line: str) -> int:
    digits = [c for c in line if c.isdigit()]
    return int(digits[0] + digits[-1]) if digits else 0


def main():
    with open("input.txt") as file:
        print(sum(calibration_value(line) for line in file))


if __name__ == "__main__":
    main()
