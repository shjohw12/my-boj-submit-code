let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let ans = "S";

const arr = lines[0].split(' ');

for (let elem of arr) {
    if (elem == "9") {
        ans = "F";
        break;
    }
}

console.log(ans);
