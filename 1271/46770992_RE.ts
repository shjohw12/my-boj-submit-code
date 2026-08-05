let fs = require('fs');
// let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
let lines = fs.readFileSync('./input.txt').toString().split('\n');

let [n, m] = lines[0].split(' ').map((x) => BigInt(x));

console.log((n / m).toString());
console.log((n % m).toString());
