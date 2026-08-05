let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let TC = parseInt(lines[0]);

let ans = '';

for (let tc = 1; tc <= TC; tc++) {
    let nums = lines[tc].toString().split(' ');
    ans += parseInt(nums[0]) + parseInt(nums[1]) + '\n';
}

console.log(ans);