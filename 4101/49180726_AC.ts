let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let n: number = lines.length;

// console.log(n);

let res: string = "";

for (let i = 0; i < n - 2; i++) {
    let numbers = lines[i].split(' ');

    // console.log(numbers);

    res += Number(numbers[0]) > Number(numbers[1]) ? "Yes" : "No";
    res += "\n";
}

console.log(res);