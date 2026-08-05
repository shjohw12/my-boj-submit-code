let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');


let [a, b] = lines[0].split(' ').map((x: string) => Number(x));
a = b - a;

console.log(String(a) + " " + String(b)); 