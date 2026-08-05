const fs = require('fs');
const filePath = process.platform == 'linux' ? '/dev/stdin' : 'input.txt';

const lines = fs.readFileSync(filePath).toString().split('\n');

const s = lines[0];
let idx = Number(lines[1]);
--idx;

console.log(s[idx]);