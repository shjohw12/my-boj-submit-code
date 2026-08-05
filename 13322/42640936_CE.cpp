let fs = require('fs');
// let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
let lines = fs.readFileSync('./input.txt').toString().split('\n');

let n = lines[0].length;

let ans = '';

for (let i = 0; i < n; i++) {
    ans += i + '\n';
}

console.log(ans);
