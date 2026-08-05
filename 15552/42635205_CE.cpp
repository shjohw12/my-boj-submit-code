let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split(' ');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let TC = parseInt(lines[0]);

for (let tc = 1; tc <= TC; tc++) {
    let nums = lines[tc].toString().split(' ');
    console.log(parseInt(nums[0]) + parseInt(nums[1]));
}

