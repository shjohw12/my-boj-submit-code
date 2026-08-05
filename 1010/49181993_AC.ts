let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');


const co: number[][] = new Array(40).fill(0).map(() => new Array(40).fill(0));
co[0][0] = 1;

for (let i = 1; i <= 30; i++) {
    co[i][0] = 1;
    for (let j = 1; j <= i; j++) {
        co[i][j] = co[i - 1][j] + co[i - 1][j - 1];
    }
}


let T: number = Number(lines[0]);

let res: string = "";

for (let i = 1; i <= T; i++) {
    let numbers = lines[i].split(' ');

    let n: number = Number(numbers[0]);
    let m: number = Number(numbers[1]);

    res += String(co[m][n]) + "\n";
}

console.log(res);