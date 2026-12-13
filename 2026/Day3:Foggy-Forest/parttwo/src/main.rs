use std::fs;

fn main() {
    let input = fs::read_to_string("input.txt").expect("failed to read input.txt");
    let map: Vec<&[u8]> = input
        .lines()
        .filter(|l| !l.is_empty())
        .map(|l| l.as_bytes())
        .collect();
    println!("{}", count_squares_all(&map));
}

fn count_squares_all(map: &[&[u8]]) -> u32 {
    let n = map.len() as isize;
    let m = map[0].len() as isize;
    let mut count = 0;

    let is_tree = |r: isize, c: isize| {
        r >= 0 && r < n && c >= 0 && c < m && map[r as usize][c as usize] == b'#'
    };

    for i in 0..n {
        for j in 0..m {
            if !is_tree(i, j) {
                continue;
            }
            for dr in 0..n {
                for dc in 1..m {
                    if is_tree(i + dr, j + dc)
                        && is_tree(i + dr + dc, j + dc - dr)
                        && is_tree(i + dc, j - dr)
                    {
                        count += 1;
                    }
                }
            }
        }
    }

    count
}
