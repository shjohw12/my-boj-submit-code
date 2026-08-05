let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let n: number = Number(lines[0]);

if (n <= 1) {
    console.log(1);
}
else if (n <= 3) {
    console.log(2);
}
else if (n <= 6) {
    console.log(3);
}
else if (n <= 10) {
    console.log(4);
}
else if (n <= 15) {
    console.log(5);
}
else if (n <= 21) {
    console.log(6);
}
else {
    console.log(Math.floor((n + 27) / 7));
}
