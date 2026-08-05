const fs = require('fs');
const filePath = process.platform == 'linux' ? '/dev/stdin' : 'input.txt';

const lines = fs.readFileSync(filePath).toString().split('\n');

const ls = ['r', 'o', 'y', 'g', 'b', 'i', 'v'];
const us = ['R', 'O', 'Y', 'G', 'B', 'I', 'V'];

const s: string[] = lines[1].split('');

const l = ls.every(v => s.includes(v));
const u = us.every(v => s.includes(v));

console.log(l && u ? "YeS" : (
	l ? "yes" : (
		u ? "YES" : "NO!"
	)
));