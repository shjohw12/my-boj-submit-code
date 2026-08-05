let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let n: bigint = lines[0];

let res: bigint = BigInt(0);

for (let le: bigint = BigInt(1), ri: bigint = BigInt(1000000000); le <= ri;) {
    let mid: bigint = (le + ri) / BigInt(2);

    if (mid * (mid + BigInt(1)) / BigInt(2) > n) {
        ri = mid - BigInt(1);
    }
    else {
        res = mid;
        le = mid + BigInt(1);
    }
}

console.log(Number(res));