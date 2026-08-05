use std::fmt::Write;
use std::io::{stdin, read_to_string};

fn main() {
	let input = read_to_string(stdin().lock()).unwrap();
	let mut output = String::new();

	let mut lines = input.split_ascii_whitespace();
	let a = lines.next().unwrap().parse::<i32>().unwrap();
	let b = lines.next().unwrap().parse::<i32>().unwrap();

	writeln!(output, "{}", a * b).unwrap();
	print!("{}", output);
}