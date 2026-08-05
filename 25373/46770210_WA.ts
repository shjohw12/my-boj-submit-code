let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let n: bigint = BigInt(lines[0]);
console.log(Number((n + BigInt(27)) / BigInt(7)));
