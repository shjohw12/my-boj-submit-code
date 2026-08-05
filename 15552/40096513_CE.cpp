const fs = require('fs');
const input = fs.readFileSync("/dev/stdin").toString().split('\n');
// const input = fs.readFileSync("./input.txt").toString().split('\n');

let TC = parseInt(input[0]);

let ans = '';

for (let i = 1; i <= TC; i++) {
    let a = input[i].split(' ');
    ans += Number(a[0]) + Number(a[1]) + '\n';
}

console.log(ans);