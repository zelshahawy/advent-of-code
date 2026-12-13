use std::fs;

fn main() {
    let input = fs::read_to_string("input.txt").expect("failed to read input.txt");
    let map: Vec<&[u8]> = input
        .lines()
        .filter(|l| !l.is_empty())
        .map(|l| l.as_bytes())
        .collect();
    println!("{}", count_squares(&map));
}

fn count_squares(map: &[&[u8]]) -> u32 {
    let n = map.len();
    let m = map[0].len();
    let mut count = 0;

    for i in 0..n {
        for j in 0..m {
            if map[i][j] != b'#' {
                continue;
            }
            let max_size = (n - 1 - i).min(m - 1 - j);
            for s in 1..=max_size {
                if map[i][j + s] == b'#' && map[i + s][j] == b'#' && map[i + s][j + s] == b'#' {
                    count += 1;
                }
            }
        }
    }
    count
}
